#pragma once

#include <xsmp/validation/DeploymentValidator.hpp>

namespace xsmp {

// Checks of the configuration language (`.xsmpcfg`), on top of the shared ones.
class XsmpcfgValidator final : public DeploymentValidator {
 public:
  void checkConfiguration(const Configuration& node,
                          cursiv::ValidationAcceptor& accept) const;

  void checkComponentConfiguration(const ComponentConfiguration& node,
                                   cursiv::ValidationAcceptor& accept) const;

  void checkConfigurationUsage(const ConfigurationUsage& node,
                               cursiv::ValidationAcceptor& accept) const;
};

template <typename Services>
void registerXsmpcfgValidationChecks(Services& services) {
  cursiv::ValidationRegistry& registry = *services.validationRegistry;
  const auto& validator = *services.validator;
  registry.registerChecks<
      &XsmpcfgValidator::checkPath, &XsmpcfgValidator::checkFieldValue,
      &XsmpcfgValidator::checkIntValue, &XsmpcfgValidator::checkFloatValue,
      &XsmpcfgValidator::checkArrayValue, &XsmpcfgValidator::checkChar8Value,
      &XsmpcfgValidator::checkConfiguration,
      &XsmpcfgValidator::checkComponentConfiguration,
      &XsmpcfgValidator::checkConfigurationUsage>(validator);
}

}  // namespace xsmp
