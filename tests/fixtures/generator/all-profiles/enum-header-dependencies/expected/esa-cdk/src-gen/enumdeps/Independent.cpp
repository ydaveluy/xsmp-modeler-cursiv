// -----------------------------------------------------------------------------
// File Name    : Independent.cpp
// -----------------------------------------------------------------------------
/// @file enumdeps/Independent.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <enumdeps/Independent.h>
#include <Smp/Publication/IEnumerationType.h>

namespace enumdeps
{
void _Register_Independent(::Smp::Publication::ITypeRegistry* registry) {
    auto *type = registry->AddEnumerationType(
        "Independent", // Name
        "", // Description
        ::enumdeps::Uuid_Independent, // UUID
        sizeof(::enumdeps::Independent) // Size
    );

    // Register the Literals of the Enumeration
    type->AddLiteral("First", "", static_cast<::Smp::Int32>(::enumdeps::Independent::First));
    type->AddLiteral("Next", "", static_cast<::Smp::Int32>(::enumdeps::Independent::Next));
}
} // namespace enumdeps
