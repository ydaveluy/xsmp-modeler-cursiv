#include <cursiv/syntax-tree/AstReflection.hpp>
#include <cursiv/workspace/Document.hpp>
#include <cursiv/workspace/IndexManager.hpp>
#include <xsmp/DeploymentSemantics.hpp>
#include <xsmp/SharedCoreServices.hpp>
#include <xsmp/references/DeploymentScopeProvider.hpp>

namespace xsmp {

const AstNodeDescription* DeploymentScopeProvider::getScopeEntry(
    const ReferenceInfo& context, std::string_view name) const {
  // An `unsafe` name is not linked.
  if (auto* segment =
          cursiv::ast_cast<ConcretePathNamedSegment>(context.container);
      segment && segment->unsafe)
    return nullptr;
  if (auto* local = cursiv::ast_cast<LocalNamedReference>(context.container);
      local && local->unsafe)
    return nullptr;

  // A path segment resolves by itself among the members of its owner: `name`
  // plays no part.
  if (auto* segment =
          cursiv::ast_cast<ConcretePathNamedSegment>(context.container);
      segment && cursiv::containerOfType<Path>(segment)) {
    const auto owner = ownerOfSegment(segment);
    const auto selected = segmentResolution(
        segment, owner,
        cursiv::containerOfType<Path>(segment)
            && cursiv::containerOfType<Path>(segment)->head == segment);
    if (!allowsPathTarget(cursiv::containerOfType<Path>(segment), selected.node,
                          segment))
      return nullptr;
    const auto* entry = descriptionOf(selected.node);
    return entry && entry->type && context.filter().accepts(entry->type)
               ? entry
               : nullptr;
  }

  const AstNodeDescription* result = nullptr;
  if (name.empty()) return result;
  visitCandidates(context, name, [&](const AstNodeDescription& d) {
    result = &d;
    return false;
  });
  return result;
}

bool DeploymentScopeProvider::visitScopeEntries(
    const ReferenceInfo& context,
    cursiv::FunctionRef<bool(const AstNodeDescription&)> visitor) const {
  return visitCandidates(context, {}, visitor);
}

bool DeploymentScopeProvider::visitScopeEntries(
    const ReferenceInfo& context, std::string_view name,
    cursiv::FunctionRef<bool(const AstNodeDescription&)> visitor) const {
  return name.empty() || visitCandidates(context, name, visitor);
}

bool DeploymentScopeProvider::allowsPathTarget(
    const Path* path, const AstNode* target, const PathSegment* segment) const {
  if (!path) return false;
  const auto* last = path->head;
  for (const auto* element : path->elements)
    if (const auto* member = cursiv::ast_cast<PathMember>(element))
      last = member->segment;

  // Only where the path ends does the kind of target matter.
  return segment != last || roleAccepts(roleOf(*path), target);
}

bool DeploymentScopeProvider::visitCandidates(
    const ReferenceInfo& context, std::string_view name,
    cursiv::FunctionRef<bool(const AstNodeDescription&)> visitor) const {
  const auto filter = context.filter();
  const auto give = [&](const AstNodeDescription& d) {
    return !d.type || !filter.accepts(d.type) || visitor(d);
  };
  const auto giveNode = [&](const AstNode* node) {
    if (!name.empty() && nameOf(node) != name) return true;
    if (const auto* segment =
            cursiv::ast_cast<ConcretePathNamedSegment>(context.container);
        segment && cursiv::containerOfType<Path>(segment)
        && !allowsPathTarget(cursiv::containerOfType<Path>(segment), node,
                             segment))
      return true;
    auto* d = descriptionOf(node);
    return !d || give(*d);
  };
  // Those of a node in the order of `members`, with or without a name.
  const auto giveMembers = [&](const AstNode* node) {
    return name.empty() ? members(node, giveNode)
                        : membersNamed(node, name, giveNode);
  };

  if (const auto own = visitOwnCandidates(context, giveNode)) return *own;

  if (auto* segment =
          cursiv::ast_cast<ConcretePathNamedSegment>(context.container)) {
    if (segment->unsafe) return true;
    auto* path = cursiv::containerOfType<Path>(segment);
    const auto owner = ownerOfSegment(segment);
    if (path && path->head == segment && owner.node && !giveNode(owner.node))
      return false;
    return giveMembers(owner.node);
  }

  if (auto* local = cursiv::ast_cast<LocalNamedReference>(context.container))
    return local->unsafe || giveMembers(localContext(local));

  if (name.empty())
    return DefaultScopeProvider::visitScopeEntries(context, visitor);
  return DefaultScopeProvider::visitScopeEntries(context, name, visitor);
}

bool DeploymentScopeProvider::visitGlobalScope(
    const ReferenceInfo& context, const cursiv::NameQuery& query,
    cursiv::FunctionRef<bool(const AstNodeDescription&)> visitor) const {
  const auto* doc = context.getDocument();
  const auto* xsmp = dynamic_cast<const XsmpSharedCoreServices*>(&shared);
  if (!doc || !xsmp || !xsmp->projectManager)
    return DefaultScopeProvider::visitGlobalScope(context, query, visitor);
  const auto visible = xsmp->projectManager->getVisibleDocumentIds(*doc);
  if (query.name.empty()) {
    if (visible->empty()) return true;
    const std::vector<cursiv::DocumentId> ids(visible->begin(), visible->end());
    return shared.indexManager->visitElements(nullptr, ids, visitor);
  }
  return DefaultScopeProvider::visitGlobalScope(
      context, query, [&](const AstNodeDescription& entry) {
        return !visible->contains(entry.documentId) || visitor(entry);
      });
}

}  // namespace xsmp
