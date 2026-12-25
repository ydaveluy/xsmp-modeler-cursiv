#include <xsmp/DeploymentSemantics.hpp>
#include <xsmp/validation/DeploymentDocumentValidator.hpp>

namespace xsmp {

std::optional<cursiv::Diagnostic>
DeploymentDocumentValidator::linkingDiagnostic(
    const cursiv::ReferenceInfo& site, cursiv::LinkingErrorKind why,
    cursiv::TextRange range) const {
  if (cursiv::ast_cast<ConcretePathNamedSegment>(site.container)
      || cursiv::ast_cast<LocalNamedReference>(site.container))
    return std::nullopt;
  return XsmpDocumentValidator::linkingDiagnostic(site, why, range);
}

}  // namespace xsmp
