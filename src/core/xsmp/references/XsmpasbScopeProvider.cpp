#include <xsmp/DeploymentSemantics.hpp>
#include <xsmp/references/XsmpasbScopeProvider.hpp>

namespace xsmp {

std::optional<bool> XsmpasbScopeProvider::visitOwnCandidates(
    const ReferenceInfo& context, NodeVisitor give) const {
  // A template argument names a parameter of the assembly it instantiates.
  const auto* argument = cursiv::ast_cast<TemplateArgument>(context.container);
  if (!argument) return std::nullopt;
  if (auto* instance = cursiv::ast_cast<AssemblyInstance>(argument->parent);
      instance && instance->assembly.get())
    for (auto* parameter : instance->assembly.get()->parameters)
      if (!give(parameter)) return false;
  return true;
}

}  // namespace xsmp
