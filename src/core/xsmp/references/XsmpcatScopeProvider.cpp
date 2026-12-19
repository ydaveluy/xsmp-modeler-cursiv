#include <algorithm>
#include <cursiv/syntax-tree/AstReflection.hpp>
#include <cursiv/workspace/Document.hpp>
#include <cursiv/workspace/Documents.hpp>
#include <cursiv/workspace/IndexManager.hpp>
#include <tuple>
#include <unordered_set>
#include <vector>
#include <xsmp/ast.hpp>
#include <xsmp/references/XsmpcatScopeProvider.hpp>
#include <xsmp/workspace/SourceUri.hpp>

namespace xsmp {

namespace {

using cursiv::AstNode;
using cursiv::AstNodeDescription;
using cursiv::ReferenceInfo;

// The field of a designated initializer, which only the structure being
// initialized can answer.
bool designated(const ReferenceInfo& context) {
  return context.propertyName() == "field"
         && cursiv::ast_cast<DesignatedInitializer>(context.container);
}

// The enclosing elements of a reference, and what they inherit, each once. A
// short list is searched, a long one remembered in a set.
class Scopes {
 public:
  Scopes() { _list.reserve(kShort); }

  [[nodiscard]] const std::vector<const AstNode*>& list() const noexcept {
    return _list;
  }

  void add(const AstNode* node) { _list.push_back(node); }

  // Adds `node`, then everything it inherits. A node already there stops a
  // cycle.
  void addWithBases(const AstNode* node) {
    if (!node || !isNew(node)) return;
    add(node);
    if (const auto* c = cursiv::ast_cast<Class>(node)) {
      if (c->base) addWithBases(c->base->get());
    } else if (const auto* c = cursiv::ast_cast<Component>(node)) {
      if (c->base) addWithBases(c->base->get());
      for (const auto& i : c->interface_) addWithBases(i.get());
    } else if (const auto* i = cursiv::ast_cast<Interface>(node)) {
      for (const auto& b : i->base) addWithBases(b.get());
    }
  }

 private:
  static constexpr std::size_t kShort = 32;

  [[nodiscard]] bool isNew(const AstNode* node) {
    if (_list.size() <= kShort)
      return std::ranges::find(_list, node) == _list.end();
    if (_seen.empty()) _seen.insert(_list.begin(), _list.end());
    return _seen.insert(node).second;
  }

  std::vector<const AstNode*> _list;
  std::unordered_set<const AstNode*> _seen;
};

}  // namespace

bool XsmpcatScopeProvider::visitLocal(
    const ReferenceInfo& context, std::string_view name,
    cursiv::FunctionRef<bool(const AstNodeDescription&)> visitor) const {
  const auto* source = context.getDocument();
  if (!source) return true;

  const auto filter = context.filter();
  Scopes scopes;
  if (designated(context)) {
    const auto* expected =
        context.container && context.container->parent
            ? _xsmpServices.typeProvider->getType(*context.container->parent)
            : nullptr;
    if (cursiv::ast_cast<Structure>(expected)) scopes.addWithBases(expected);
  } else {
    // Resolving an owner's base must not consult that owner's inheritance.
    const auto* first = context.container;
    if (cursiv::ast_cast<Type>(first)) first = first->parent;
    for (const auto* scope = first; scope && scope != source;
         scope = scope->parent) {
      if (cursiv::ast_cast<Type>(scope))
        scopes.addWithBases(scope);
      else
        scopes.add(scope);
    }
  }

  const cursiv::NameQuery query{name, true};
  for (const auto* scope : scopes.list()) {
    const auto* document = scope->getDocument();
    if (!document) continue;

    // Inside a type, a member may also be named through it: `Type.Member`, or
    // with the qualified name of the type.
    auto lookup = name;
    if (cursiv::ast_cast<const Type>(scope)
        && name.find('.') != std::string_view::npos) {
      const auto separator = name.rfind('.');
      const auto qualifier = name.substr(0, separator);
      const auto* type = cursiv::ast_cast<const Type>(scope);
      if (qualifier == type->name || hasQualifiedName(*type, qualifier))
        lookup = name.substr(separator + 1);
    }

    const auto& symbols = document->localSymbols;
    // The last declared of several homonyms wins.
    if (!lookup.empty()) {
      const AstNodeDescription* last = nullptr;
      const auto& key = lookup.size() == name.size()
                            ? query
                            : cursiv::NameQuery{lookup, true};
      symbols.visitNamed(scope, key, [&](const AstNodeDescription& entry) {
        if (filter.accepts(entry.type)) last = &entry;
        return true;
      });
      if (last && !visitor(*last)) return false;
      continue;
    }

    const auto entries = symbols.forContainer(scope);
    std::unordered_set<std::string_view> names;
    for (auto at = entries.end(); at != entries.begin();) {
      const auto& entry = *--at;
      if (!filter.accepts(entry.type) || !names.insert(entry.name).second)
        continue;
      if (!visitor(entry)) return false;
    }
  }
  return true;
}

const AstNodeDescription* XsmpcatScopeProvider::getScopeEntry(
    const ReferenceInfo& context, std::string_view name) const {
  if (name.empty()) return nullptr;
  const AstNodeDescription* found = nullptr;
  (void)visitLocal(context, name, [&](const AstNodeDescription& entry) {
    found = &entry;
    return false;
  });
  if (found || designated(context)) return found;

  // Prefer canonical names, then the current document, then other user
  // documents.
  std::tuple<bool, int, std::string_view, cursiv::NodeId> priority{};
  const auto* document = context.getDocument();
  (void)visitGlobalScope(
      context, {name, true}, [&](const AstNodeDescription& entry) {
        const auto target =
            _xsmpServices.shared.documents->getDocument(entry.documentId);
        const auto locality = document && entry.documentId == document->id ? 2
                              : target && !isBuiltinUri(target->uri)       ? 1
                                                                           : 0;
        const auto candidate = std::tuple(
            entry.name == name, locality,
            target ? std::string_view(target->uri) : std::string_view{},
            entry.symbolId);
        if (!found || candidate >= priority) {
          priority = candidate;
          found = &entry;
        }
        return true;
      });
  return found;
}

bool XsmpcatScopeProvider::visitScopeEntries(
    const ReferenceInfo& context,
    cursiv::FunctionRef<bool(const AstNodeDescription&)> visitor) const {
  if (!visitLocal(context, {}, visitor)) return false;
  return designated(context) || visitGlobalScope(context, {{}, true}, visitor);
}

bool XsmpcatScopeProvider::visitScopeEntries(
    const ReferenceInfo& context, std::string_view name,
    cursiv::FunctionRef<bool(const AstNodeDescription&)> visitor) const {
  if (name.empty()) return true;
  if (!visitLocal(context, name, visitor)) return false;
  return designated(context)
         || visitGlobalScope(context, {name, true}, visitor);
}

bool XsmpcatScopeProvider::visitGlobalScope(
    const ReferenceInfo& context, const cursiv::NameQuery& query,
    cursiv::FunctionRef<bool(const AstNodeDescription&)> visitor) const {
  const auto* document = context.getDocument();
  if (!document) return true;
  const auto visible =
      _xsmpServices.shared.projectManager->getVisibleDocumentIds(*document);
  const auto filter = context.filter();
  if (query.name.empty()) {
    if (visible->empty()) return true;
    const std::vector<cursiv::DocumentId> ids(visible->begin(), visible->end());
    return shared.indexManager->visitElements(
        nullptr, ids, [&](const AstNodeDescription& entry) {
          return !filter.accepts(entry.type) || visitor(entry);
        });
  }

  const auto take = [&](const AstNodeDescription& entry) {
    return !visible->contains(entry.documentId) || !filter.accepts(entry.type)
           || visitor(entry);
  };
  if (!DefaultScopeProvider::visitGlobalScope(context, query, take))
    return false;
  for (const auto prefix : {"Smp.", "Attributes."}) {
    const auto alias = std::string(prefix) + std::string(query.name);
    if (!DefaultScopeProvider::visitGlobalScope(context, {alias, true}, take))
      return false;
  }
  return true;
}

}  // namespace xsmp
