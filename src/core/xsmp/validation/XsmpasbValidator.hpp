#pragma once

#include <xsmp/validation/DeploymentValidator.hpp>

namespace xsmp {

// Checks of the assembly language (`.xsmpasb`), on top of the shared ones.
class XsmpasbValidator final : public DeploymentValidator {
 public:
  void checkAssembly(const Assembly& node,
                     cursiv::ValidationAcceptor& accept) const;

  void checkEventLink(const EventLink& node,
                      cursiv::ValidationAcceptor& accept) const;

  void checkFieldLink(const FieldLink& node,
                      cursiv::ValidationAcceptor& accept) const;

  void checkInterfaceLink(const InterfaceLink& node,
                          cursiv::ValidationAcceptor& accept) const;

  // Its name and implementation and, for its children, unique names and the
  // upper bound of each Container.
  void checkModelInstance(const ModelInstance& node,
                          cursiv::ValidationAcceptor& accept) const;

  // Its name, and that it does not instantiate the assembly it sits in, however
  // deep.
  void checkAssemblyInstance(const AssemblyInstance& node,
                             cursiv::ValidationAcceptor& accept) const;

  void checkSubInstance(const SubInstance& node,
                        cursiv::ValidationAcceptor& accept) const;

  void checkGlobalEventHandler(const GlobalEventHandler& node,
                               cursiv::ValidationAcceptor& accept) const;

  void checkOperationCall(const OperationCall& node,
                          cursiv::ValidationAcceptor& accept) const;

  void checkPropertyValue(const PropertyValue& node,
                          cursiv::ValidationAcceptor& accept) const;
};

template <typename Services>
void registerXsmpasbValidationChecks(Services& services) {
  cursiv::ValidationRegistry& registry = *services.validationRegistry;
  const auto& validator = *services.validator;
  registry.registerChecks<
      &XsmpasbValidator::checkPath, &XsmpasbValidator::checkFieldValue,
      &XsmpasbValidator::checkIntValue, &XsmpasbValidator::checkFloatValue,
      &XsmpasbValidator::checkArrayValue, &XsmpasbValidator::checkChar8Value,
      &XsmpasbValidator::checkInt32Parameter,
      &XsmpasbValidator::checkStringParameter, &XsmpasbValidator::checkAssembly,
      &XsmpasbValidator::checkEventLink, &XsmpasbValidator::checkFieldLink,
      &XsmpasbValidator::checkInterfaceLink,
      &XsmpasbValidator::checkModelInstance,
      &XsmpasbValidator::checkAssemblyInstance,
      &XsmpasbValidator::checkSubInstance,
      &XsmpasbValidator::checkGlobalEventHandler,
      &XsmpasbValidator::checkOperationCall,
      &XsmpasbValidator::checkPropertyValue>(validator);
}

}  // namespace xsmp
