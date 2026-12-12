#pragma once

#include <cursiv/validation/ValidationAcceptor.hpp>
#include <xsmp/XsmpcatCoreServices.hpp>

namespace xsmp {

// The rules of the xsmp-sdk profile, on top of the standard checks.
class XsmpSdkValidator final {
 public:
  void checkProperty(const Property&, cursiv::ValidationAcceptor&) const;
};

// The checks apply where a document runs `category`.
void registerXsmpSdkValidationChecks(
    XsmpcatCoreServices&, const cursiv::ValidationCategory& category);

}  // namespace xsmp
