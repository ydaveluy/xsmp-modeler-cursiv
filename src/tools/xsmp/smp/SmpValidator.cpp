#include <cursiv/services/CoreServices.hpp>
#include <cursiv/services/ServiceRegistry.hpp>
#include <cursiv/validation/ValidationRegistry.hpp>
#include <xsmp/smp/SmpValidator.hpp>
#include <xsmp/utils/TreeUtils.hpp>

namespace xsmp {

// SMP XML gives every attribute type a default value.
void SmpValidator::checkAttributeType(const AttributeType& type,
                                      cursiv::ValidationAcceptor& accept) const {
  if (!type.default_)
    accept
        .warning(type, "SMP export requires a default value for attribute "
                       "types.")
        .property<&AttributeType::name>();
}

void SmpValidator::checkModelInstance(
    const ModelInstance& node, cursiv::ValidationAcceptor& accept) const {
  if (!smpImplementation(node))
    accept.error(node, kSmpImplementationError)
        .range(rangeForFeature(
            node, node.strImplementation ? "strImplementation" : "name"));
}

void registerSmpValidationChecks(XsmpSharedCoreServices& services,
                                 const cursiv::ValidationCategory& category) {
  using Registry = cursiv::ValidationRegistry;
  // It holds nothing, so one serves every workspace.
  static const SmpValidator validator;
  services.serviceRegistry->getServices({}, "xsmpcat")
      .validationRegistry->registerChecks(
          {Registry::makeValidationCheck<&SmpValidator::checkAttributeType>(
              validator)},
          &category);
  if (const auto* assembly =
          services.serviceRegistry->findServices({}, "xsmpasb"))
    assembly->validationRegistry->registerChecks(
        {Registry::makeValidationCheck<&SmpValidator::checkModelInstance>(
            validator)},
        &category);
}

}  // namespace xsmp
