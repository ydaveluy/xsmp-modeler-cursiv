#include <algorithm>
#include <cursiv/hierarchy/HierarchyProviderSupport.hpp>
#include <cursiv/references/References.hpp>
#include <cursiv/services/SharedCoreServices.hpp>
#include <cursiv/syntax-tree/AstNode.hpp>
#include <cursiv/syntax-tree/CstUtils.hpp>
#include <cursiv/text/Position.hpp>
#include <cursiv/workspace/Documents.hpp>
#include <optional>
#include <unordered_set>
#include <utility>
#include <vector>
#include <xsmp/XsmpDefinitionProvider.hpp>
#include <xsmp/XsmpDocumentSymbolProvider.hpp>
#include <xsmp/XsmpNodeKindProvider.hpp>
#include <xsmp/XsmpcatTypeHierarchyProvider.hpp>
#include <xsmp/ast.hpp>
#include <xsmp/utils/XsmpDocumentation.hpp>

namespace xsmp {

namespace {

// Resolved bases, implemented interfaces and numeric primitive types.
std::vector<const Type*> directSupertypes(const Type& type) {
  std::vector<const Type*> result;
  const auto add = [&](const Type* candidate) {
    if (candidate != nullptr) {
      result.push_back(candidate);
    }
  };
  if (const auto* clazz = cursiv::ast_cast<const Class>(&type)) {
    if (clazz->base.has_value()) {
      add(clazz->base->get());
    }
  } else if (const auto* interface = cursiv::ast_cast<const Interface>(&type)) {
    for (const auto& base : interface->base) {
      add(base.get());
    }
  } else if (const auto* component = cursiv::ast_cast<const Component>(&type)) {
    if (component->base.has_value()) {
      add(component->base->get());
    }
    for (const auto& interface : component->interface_) {
      add(interface.get());
    }
  } else if (const auto* integer = cursiv::ast_cast<Integer>(&type)) {
    if (integer->primitiveType) add(integer->primitiveType->get());
  } else if (const auto* floating = cursiv::ast_cast<Float>(&type)) {
    if (floating->primitiveType) add(floating->primitiveType->get());
  }
  return result;
}

// The view's item for a type, selecting its name. Nothing for a type with no
// name in a parsed document.
std::optional<cursiv::lsp::TypeHierarchyItem> makeItem(
    const Type& type, const cursiv::CancellationToken& token) {
  const auto link = targetLink(type, token);
  if (!link) return std::nullopt;

  cursiv::lsp::TypeHierarchyItem item;
  item.name = std::string(type.name);
  item.kind = XsmpNodeKindProvider{}.getSymbolKind(type);
  item.detail = getXsmpNodeDetails(type);
  if (docTag(type, "deprecated")) {
    item.tags.emplace();
    item.tags->emplace_back(cursiv::lsp::SymbolTag::Deprecated);
  }

  item.uri = link->targetUri;
  item.range = link->targetRange;
  item.selectionRange = link->targetSelectionRange;
  return item;
}

}  // namespace

std::vector<cursiv::lsp::TypeHierarchyItem>
XsmpcatTypeHierarchyProvider::prepareTypeHierarchy(
    const cursiv::Document& document, cursiv::Position position,
    const cursiv::CancellationToken& token) const {
  std::vector<cursiv::lsp::TypeHierarchyItem> result;
  for (const auto* node :
       cursiv::hierarchyNodesAt(*_core.references, document, position, token))
    if (const auto* type = cursiv::ast_cast<Type>(node))
      if (auto item = makeItem(*type, token))
        result.push_back(std::move(*item));
  return result;
}

std::vector<cursiv::lsp::TypeHierarchyItem>
XsmpcatTypeHierarchyProvider::supertypes(
    const cursiv::lsp::TypeHierarchyItem& item,
    const cursiv::CancellationToken& token) const {
  const auto* node =
      cursiv::hierarchyNodeOfItem(*_core.shared().documents, *_core.references,
                                  item.uri, item.selectionRange.start, token);
  const auto* type = cursiv::ast_cast<Type>(node);
  std::vector<cursiv::lsp::TypeHierarchyItem> result;
  if (!type) return result;
  for (const auto* super : directSupertypes(*type)) {
    cursiv::throwIfCancelled(token);
    if (auto row = makeItem(*super, token)) result.push_back(std::move(*row));
  }
  return result;
}

std::vector<cursiv::lsp::TypeHierarchyItem>
XsmpcatTypeHierarchyProvider::subtypes(
    const cursiv::lsp::TypeHierarchyItem& item,
    const cursiv::CancellationToken& token) const {
  const auto* node =
      cursiv::hierarchyNodeOfItem(*_core.shared().documents, *_core.references,
                                  item.uri, item.selectionRange.start, token);
  const auto* type = cursiv::ast_cast<Type>(node);
  std::vector<cursiv::lsp::TypeHierarchyItem> result;
  if (!cursiv::ast_cast<LanguageType>(type)) return result;
  std::unordered_set<const Type*> seen;
  for (const auto& reference :
       _core.references->findReferences({&node, 1}, {}, token)) {
    cursiv::throwIfCancelled(token);
    const auto document =
        _core.shared().documents->getDocument(reference.sourceDocumentId);
    if (!document) continue;
    const auto* candidate = cursiv::ast_cast<LanguageType>(
        cursiv::ownerAt(document->parseResult.cst(), reference.sourceBegin));
    if (!candidate || !seen.insert(candidate).second) continue;
    const auto bases = directSupertypes(*candidate);
    if (std::ranges::find(bases, type) != bases.end())
      if (auto row = makeItem(*candidate, token))
        result.push_back(std::move(*row));
  }
  return result;
}

}  // namespace xsmp
