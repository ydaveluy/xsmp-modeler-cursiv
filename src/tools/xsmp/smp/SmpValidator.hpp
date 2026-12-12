#pragma once

#include <cursiv/validation/ValidationAcceptor.hpp>
#include <xsmp/XsmpcatCoreServices.hpp>

namespace xsmp {

// What SMP export needs on top of the standard checks.
class SmpValidator final {
 public:
  void checkAttributeType(const AttributeType&,
                          cursiv::ValidationAcceptor&) const;
};

// The checks apply where a document runs `category`.
void registerSmpValidationChecks(XsmpcatCoreServices&,
                                 const cursiv::ValidationCategory& category);

}  // namespace xsmp
