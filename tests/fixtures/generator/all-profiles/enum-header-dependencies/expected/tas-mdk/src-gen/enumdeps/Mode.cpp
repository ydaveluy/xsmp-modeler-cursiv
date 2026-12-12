// -----------------------------------------------------------------------------
// File Name    : Mode.cpp
// -----------------------------------------------------------------------------
/// @file enumdeps/Mode.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <enumdeps/Mode.h>
#include <Smp/Publication/IEnumerationType.h>
#include <Smp/Version.h>

namespace enumdeps
{
void _Register_Mode(::Smp::Publication::ITypeRegistry* registry) {
    auto *type = registry->AddEnumerationType(
        "Mode", // Name
        "", // Description
        #if ECSS_SMP_VERSION < 202503L
        ::enumdeps::Uuid_Mode, // UUID
        sizeof(::enumdeps::Mode) // Size
        #else
        ::enumdeps::Uuid_Mode // UUID
        #endif
    );

    // Register the Literals of the Enumeration
    type->AddLiteral("First", "", static_cast<::Smp::Int32>(::enumdeps::Mode::First));
    type->AddLiteral("Next", "", static_cast<::Smp::Int32>(::enumdeps::Mode::Next));
}
} // namespace enumdeps
