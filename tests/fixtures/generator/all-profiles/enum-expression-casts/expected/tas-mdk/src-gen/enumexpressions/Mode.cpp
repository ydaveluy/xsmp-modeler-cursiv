// -----------------------------------------------------------------------------
// File Name    : Mode.cpp
// -----------------------------------------------------------------------------
/// @file enumexpressions/Mode.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <enumexpressions/Mode.h>
#include <Smp/Publication/IEnumerationType.h>
#include <Smp/Version.h>

namespace enumexpressions
{
void _Register_Mode(::Smp::Publication::ITypeRegistry* registry) {
    auto *type = registry->AddEnumerationType(
        "Mode", // Name
        "", // Description
        #if ECSS_SMP_VERSION < 202503L
        ::enumexpressions::Uuid_Mode, // UUID
        sizeof(::enumexpressions::Mode) // Size
        #else
        ::enumexpressions::Uuid_Mode // UUID
        #endif
    );

    // Register the Literals of the Enumeration
    type->AddLiteral("Negative", "", static_cast<::Smp::Int32>(::enumexpressions::Mode::Negative));
    type->AddLiteral("Zero", "", static_cast<::Smp::Int32>(::enumexpressions::Mode::Zero));
    type->AddLiteral("One", "", static_cast<::Smp::Int32>(::enumexpressions::Mode::One));
    type->AddLiteral("Two", "", static_cast<::Smp::Int32>(::enumexpressions::Mode::Two));
}
} // namespace enumexpressions
