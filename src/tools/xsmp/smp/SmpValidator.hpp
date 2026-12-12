#pragma once

#include <cursiv/validation/ValidationAcceptor.hpp>
#include <optional>
#include <string>
#include <xsmp/SharedCoreServices.hpp>
#include <xsmp/ast.hpp>

namespace xsmp {

// The factory UUID or type name written to Assembly:Model/@Implementation.
std::optional<std::string> smpImplementation(const ModelInstance&);

inline constexpr char kSmpImplementationError[] =
    "An SMP model implementation shall be a factory UUID or a C++ type name.";

// What SMP export needs on top of the standard checks.
class SmpValidator final {
 public:
  void checkModelInstance(const ModelInstance&,
                          cursiv::ValidationAcceptor&) const;
  void checkAttributeType(const AttributeType&,
                          cursiv::ValidationAcceptor&) const;
};

// The checks apply where a document runs `category`.
void registerSmpValidationChecks(XsmpSharedCoreServices&,
                                 const cursiv::ValidationCategory& category);

}  // namespace xsmp
