#include <algorithm>
#include <cursiv/references/NameProvider.hpp>
#include <cursiv/references/References.hpp>
#include <cursiv/services/SharedCoreServices.hpp>
#include <cursiv/syntax-tree/CstUtils.hpp>
#include <cursiv/text/Position.hpp>
#include <cursiv/workspace/Documents.hpp>
#include <span>
#include <tuple>
#include <xsmp/DeploymentSemantics.hpp>
#include <xsmp/XsmpDefinitionProvider.hpp>
#include <xsmp/ast.hpp>

namespace xsmp {

namespace {

using Node = cursiv::AstNode;

const TemplateParameter* parameter(const Assembly* assembly,
                                   std::string_view name) {
  if (assembly)
    for (auto* p : assembly->parameters)
      if (p->name == name) return p;
  return nullptr;
}

// The template parameter `name` seen from `node`, null if none: a task's
// assembly, then the assemblies around a configuration, then the assembly,
// schedule or link base the file declares.
const TemplateParameter* findParameter(const Node* node,
                                       std::string_view name) {
  if (auto* task = cursiv::containerOfType<Task>(node))
    if (auto* found = parameter(task->context.get<Assembly>(), name))
      return found;
  if (auto* configuration =
          cursiv::containerOfType<ComponentConfiguration>(node)) {
    const auto* referencePath = cursiv::containerOfType<Path>(node);
    const auto inDeclarationPath =
        referencePath && referencePath->parent == configuration;
    // The path that declares a configuration is read from the one around it.
    if (inDeclarationPath) {
      if (auto* found = parameter(configuration->context.get<Assembly>(), name))
        return found;
      configuration = cursiv::containerOfType<ComponentConfiguration>(
          configuration->parent);
    }
    for (auto* current = configuration; current;
         current =
             cursiv::containerOfType<ComponentConfiguration>(current->parent)) {
      if (auto* found = parameter(current->context.get<Assembly>(), name))
        return found;
      if (auto* target = pathTarget(current->name)) {
        if (auto* instance = cursiv::containerOfType<AssemblyInstance>(target))
          if (auto* found = parameter(instance->assembly.get(), name))
            return found;
        if (auto* found =
                parameter(cursiv::containerOfType<Assembly>(target), name))
          return found;
      }
    }
  }
  if (auto* assembly = cursiv::containerOfType<Assembly>(node))
    return parameter(assembly, name);
  if (auto* schedule = cursiv::containerOfType<Schedule>(node)) {
    for (auto* p : schedule->parameters)
      if (p->name == name) return p;
    return nullptr;
  }
  if (auto* links = cursiv::containerOfType<LinkBase>(node))
    return parameter(links->assembly.get(), name);
  return nullptr;
}

bool isIdentifier(std::string_view text) {
  const auto word = [](char c) {
    return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z')
           || (c >= 'a' && c <= 'z') || c == '_';
  };
  return !text.empty() && !(text.front() >= '0' && text.front() <= '9')
         && std::ranges::all_of(text, word);
}

// Calls `visit(name, begin, end)` for the `{name}` placeholders of a token, one
// by one, with the place of the name, braces excluded, in the document. Stops
// when it answers true, and answers the same.
template <class Visit>
bool visitPlaceholders(std::string_view text, cursiv::TextOffset token,
                       Visit visit) {
  for (auto opening = text.find('{'); opening != text.npos;
       opening = text.find('{', opening + 1)) {
    const auto closing = text.find('}', opening);
    if (closing == text.npos) break;
    const auto name = text.substr(opening + 1, closing - opening - 1);
    if (isIdentifier(name)
        && visit(name, token + static_cast<cursiv::TextOffset>(opening + 1),
                 token + static_cast<cursiv::TextOffset>(closing)))
      return true;
  }
  return false;
}

// What `node` is typed by: itself for a type, the type a member holds, the
// enumeration of a literal. Null for anything else.
const Type* typeOf(const Node* node) {
  if (const auto* type = cursiv::ast_cast<Type>(node)) return type;
  if (const auto* n = cursiv::ast_cast<Field>(node)) return n->type.get();
  if (const auto* n = cursiv::ast_cast<Constant>(node)) return n->type.get();
  if (const auto* n = cursiv::ast_cast<Property>(node)) return n->type.get();
  if (const auto* n = cursiv::ast_cast<Association>(node)) return n->type.get();
  if (const auto* n = cursiv::ast_cast<Parameter>(node)) return n->type.get();
  if (const auto* n = cursiv::ast_cast<ReturnParameter>(node))
    return n->type.get();
  if (const auto* n = cursiv::ast_cast<Container>(node)) return n->type.get();
  if (const auto* n = cursiv::ast_cast<Reference>(node))
    return n->interface_.get();
  if (const auto* n = cursiv::ast_cast<EventSink>(node)) return n->type.get();
  if (const auto* n = cursiv::ast_cast<EventSource>(node)) return n->type.get();
  if (cursiv::ast_cast<EnumerationLiteral>(node))
    return cursiv::ast_cast<Enumeration>(node->parent);
  return nullptr;
}

// `targetLink` from `begin`..`end` in `source`.
std::optional<cursiv::lsp::LocationLink> linkFrom(
    const cursiv::Document& source, cursiv::TextOffset begin,
    cursiv::TextOffset end, const Node& target,
    const cursiv::CancellationToken& token) {
  auto link = targetLink(target, token);
  if (link)
    link->originSelectionRange =
        source.textDocument().rangeAt(begin, end, token);
  return link;
}

}  // namespace

std::optional<cursiv::lsp::LocationLink> targetLink(
    const cursiv::AstNode& target, const cursiv::CancellationToken& token) {
  const auto* home = target.getDocument();
  if (!home || !home->language || target.cstNodeId == cursiv::kNoNode)
    return std::nullopt;
  const auto name =
      home->language->nameProvider->getNameNode(target, home, token);
  if (!name) return std::nullopt;
  const auto& node = home->parseResult.cst()[target.cstNodeId];
  cursiv::lsp::LocationLink link;
  link.targetUri = home->uri;
  link.targetRange = home->textDocument().rangeAt(node.begin, node.end, token);
  link.targetSelectionRange =
      home->textDocument().rangeAt(name.begin(), name.end(), token);
  return link;
}

cursiv::Declaration XsmpDeploymentReferences::findDeclarations(
    const cursiv::Document& document, cursiv::TextOffset offset,
    const cursiv::CancellationToken& token) const {
  auto found = DefaultReferences::findDeclarations(document, offset, token);
  if (found) return found;

  const auto& cst = document.parseResult.cst();
  // From the first leaf that ends at or after the caret.
  for (auto id = offset ? cst.leafAfter(offset - 1) : 0; id < cst.size();
       id = cst.nextLeaf(id)) {
    const auto leaf = cst.asLeaf(id);
    if (leaf.begin > offset) break;
    if (leaf.hidden || leaf.recovered) continue;
    const auto* owner = cursiv::ownerOfLeaf(cst, leaf.id);
    const auto text = cst.text(leaf.id);
    // A token made only of a placeholder denotes its parameter; a token such as
    // Child{Lane} denotes the child.
    if (text.size() > 2 && text.front() == '{' && text.back() == '}'
        && isIdentifier(text.substr(1, text.size() - 2)))
      if (const auto* target =
              findParameter(owner, text.substr(1, text.size() - 2)))
        return {.span = {.begin = leaf.begin, .end = leaf.end},
                .targets = {target}};

    const auto* segment = cursiv::ast_cast<PatternPathNamedSegment>(owner);
    if (!segment) continue;
    const auto* path = cursiv::containerOfType<Path>(segment);
    if (!path) continue;
    const auto* target = resolveSegment(segment);
    if (!target) continue;
    // The path of a configuration or an include denotes instances only.
    if ((cursiv::ast_cast<ComponentConfiguration>(path->parent)
         || cursiv::ast_cast<ConfigurationUsage>(path->parent))
        && !(cursiv::ast_cast<ModelInstance>(target)
             || cursiv::ast_cast<AssemblyInstance>(target)))
      continue;
    return {.span = {.begin = leaf.begin, .end = leaf.end},
            .targets = {target}};
  }

  return found;
}

std::vector<cursiv::ReferenceDescription>
XsmpDeploymentReferences::findReferences(
    std::span<const cursiv::AstNode* const> targets,
    const cursiv::FindReferencesOptions& options,
    const cursiv::CancellationToken& token) const {
  auto rows = DefaultReferences::findReferences(targets, options, token);
  for (const auto* target : targets) {
    const auto* parameter = cursiv::ast_cast<TemplateParameter>(target);
    const auto* home = target->getDocument();
    if (!parameter || !home) continue;

    // A placeholder lies inside a token, where no reference is written: each
    // document that may read the parameter is searched for it.
    for (const auto& document : shared.documents->all()) {
      cursiv::throwIfCancelled(token);
      if ((options.documentId != cursiv::kNoDocument
           && options.documentId != document->id)
          || !document->hasAst()
          || cursiv::ast_cast<Catalogue>(document->parseResult.value))
        continue;
      const auto& cst = document->parseResult.cst();
      for (cursiv::NodeId id = 0; id < cst.size(); id = cst.nextLeaf(id)) {
        const auto leaf = cst.asLeaf(id);
        if (leaf.hidden || leaf.recovered) continue;
        (void)visitPlaceholders(
            cst.text(leaf.id), leaf.begin,
            [&](std::string_view name, cursiv::TextOffset begin,
                cursiv::TextOffset end) {
              if (name == parameter->name
                  && findParameter(cursiv::ownerOfLeaf(cst, leaf.id), name)
                         == parameter)
                rows.push_back({.sourceDocumentId = document->id,
                                .sourceBegin = begin,
                                .sourceEnd = end,
                                .targetDocumentId = home->id,
                                .targetSymbolId = target->cstNodeId});
              return false;
            });
      }
    }
  }

  // As the base answers: each site once, the first row kept, in reading order.
  const auto site = [](const auto& row) {
    return std::tuple{row.sourceDocumentId, row.sourceBegin, row.sourceEnd};
  };
  std::ranges::stable_sort(rows, {}, site);
  const auto repeats = std::ranges::unique(rows, {}, site);
  rows.erase(repeats.begin(), repeats.end());
  return rows;
}

std::vector<cursiv::lsp::LocationLink> XsmpDefinitionProvider::getDefinition(
    const cursiv::Document& document, cursiv::Position position,
    const cursiv::CancellationToken& token) const {
  cursiv::throwIfCancelled(token);
  const auto offset = document.textDocument().offsetAt(position, token);
  const auto& cst = document.parseResult.cst();
  const Node* cursorOwner = nullptr;
  // From the first leaf that ends at or after the caret.
  for (auto id = offset ? cst.leafAfter(offset - 1) : 0; id < cst.size();
       id = cst.nextLeaf(id)) {
    const auto leaf = cst.asLeaf(id);
    if (leaf.begin > offset) break;
    if (leaf.hidden || leaf.recovered) continue;
    cursorOwner = cursiv::ownerOfLeaf(cst, leaf.id);
    // The `{name}` placeholder at the caret, if it leads somewhere.
    std::optional<cursiv::lsp::LocationLink> link;
    if (visitPlaceholders(
            cst.text(leaf.id), leaf.begin,
            [&](std::string_view name, cursiv::TextOffset begin,
                cursiv::TextOffset end) {
              if (offset + 1 < begin || offset > end + 1) return false;
              const auto* target = findParameter(cursorOwner, name);
              if (target)
                link = linkFrom(document, begin - 1, end + 1, *target, token);
              return link.has_value();
            }))
      return {*link};
  }

  const auto* owner = cursorOwner ? cursorOwner : cursiv::ownerAt(cst, offset);

  // An `unsafe` name is not checked, so it leads nowhere.
  if (const auto* segment = cursiv::ast_cast<ConcretePathNamedSegment>(owner);
      segment && segment->unsafe)
    return {};
  if (const auto* reference = cursiv::ast_cast<LocalNamedReference>(owner);
      reference && reference->unsafe)
    return {};

  // Neither does a container crossed by a configuration or an include path.
  if (const auto* path = cursiv::containerOfType<Path>(owner)) {
    const auto* configuration =
        cursiv::ast_cast<ComponentConfiguration>(path->parent);
    const auto* usage = cursiv::ast_cast<ConfigurationUsage>(path->parent);
    if ((configuration && configuration->name == path)
        || (usage && usage->path == path))
      if (const auto* segment = cursiv::ast_cast<PathSegment>(owner);
          segment && cursiv::ast_cast<Container>(resolveSegment(segment)))
        return {};
  }

  if (const auto* segment = cursiv::ast_cast<PatternPathNamedSegment>(owner))
    if (const auto* target = resolveSegment(segment)) {
      const auto& span = cst[segment->cstNodeId];
      if (auto link = linkFrom(document, span.begin, span.end, *target, token))
        return {*link};
    }

  return DefaultDefinitionProvider::getDefinition(document, position, token);
}

std::vector<cursiv::lsp::LocationLink>
XsmpcatTypeDefinitionProvider::getTypeDefinition(
    const cursiv::Document& document, cursiv::Position position,
    const cursiv::CancellationToken& token) const {
  const auto found = services.references->findDeclarations(
      document, document.textDocument().offsetAt(position, token), token);

  std::vector<cursiv::lsp::LocationLink> result;
  for (const auto* target : found.targets) {
    cursiv::throwIfCancelled(token);
    const auto* type = typeOf(target);
    if (!type) continue;
    if (auto link =
            linkFrom(document, found.span.begin, found.span.end, *type, token))
      result.push_back(*link);
  }
  return result;
}

}  // namespace xsmp
