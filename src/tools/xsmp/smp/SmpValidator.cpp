#include <cursiv/validation/ValidationRegistry.hpp>
#include <xsmp/smp/SmpValidator.hpp>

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

void registerSmpValidationChecks(XsmpcatCoreServices& services,
                                 const cursiv::ValidationCategory& category) {
  using Registry = cursiv::ValidationRegistry;
  // It holds nothing, so one serves every workspace.
  static const SmpValidator validator;
  services.validationRegistry->registerChecks(
      {Registry::makeValidationCheck<&SmpValidator::checkAttributeType>(
          validator)},
      &category);
}

}  // namespace xsmp
