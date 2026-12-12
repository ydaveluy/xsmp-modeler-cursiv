// -----------------------------------------------------------------------------
// File Name    : Mode.cpp
// -----------------------------------------------------------------------------
/// @file partial/Mode.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <partial/Mode.h>
#include <Smp/Publication/IEnumerationType.h>
#include <Smp/Version.h>

namespace partial
{
void _Register_Mode(::Smp::Publication::ITypeRegistry* registry) {
    auto *type = registry->AddEnumerationType(
        "Mode", // Name
        "", // Description
        #if ECSS_SMP_VERSION < 202503L
        ::partial::Uuid_Mode, // UUID
        sizeof(::partial::Mode) // Size
        #else
        ::partial::Uuid_Mode // UUID
        #endif
    );

    // Register the Literals of the Enumeration
    type->AddLiteral("Off", "", static_cast<::Smp::Int32>(::partial::Mode::Off));
    type->AddLiteral("On", "", static_cast<::Smp::Int32>(::partial::Mode::On));
}
} // namespace partial
