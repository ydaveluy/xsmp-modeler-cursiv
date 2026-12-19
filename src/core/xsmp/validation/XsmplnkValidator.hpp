#pragma once

#include <xsmp/validation/DeploymentValidator.hpp>

namespace xsmp {

// Checks of the link base language (`.xsmplnk`), on top of the shared ones.
class XsmplnkValidator final : public DeploymentValidator {
 public:
  void checkLinkBase(const LinkBase& node,
                     cursiv::ValidationAcceptor& accept) const;

  void checkComponentLinkBase(const ComponentLinkBase& node,
                              cursiv::ValidationAcceptor& accept) const;

  void checkInterfaceLink(const InterfaceLink& node,
                          cursiv::ValidationAcceptor& accept) const;

  void checkEventLink(const EventLink& node,
                      cursiv::ValidationAcceptor& accept) const;

  void checkFieldLink(const FieldLink& node,
                      cursiv::ValidationAcceptor& accept) const;
};

template <typename Services>
void registerXsmplnkValidationChecks(Services& services) {
  cursiv::ValidationRegistry& registry = *services.validationRegistry;
  const auto& validator = *services.validator;
  registry.registerChecks<
      &XsmplnkValidator::checkPath, &XsmplnkValidator::checkLinkBase,
      &XsmplnkValidator::checkComponentLinkBase,
      &XsmplnkValidator::checkInterfaceLink, &XsmplnkValidator::checkEventLink,
      &XsmplnkValidator::checkFieldLink>(validator);
}

}  // namespace xsmp
