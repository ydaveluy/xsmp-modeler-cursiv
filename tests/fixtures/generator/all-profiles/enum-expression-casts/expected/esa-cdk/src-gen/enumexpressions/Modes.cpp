// -----------------------------------------------------------------------------
// File Name    : Modes.cpp
// -----------------------------------------------------------------------------
/// @file enumexpressions/Modes.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <enumexpressions/Modes.h>
#include <Smp/Publication/IArrayType.h>

namespace enumexpressions
{
void _Register_Modes(::Smp::Publication::ITypeRegistry* registry) {
    registry->AddArrayType(
        "Modes", // Name
        "", // Description
        ::enumexpressions::Uuid_Modes, // UUID
        ::enumexpressions::Uuid_Mode, // Item Type UUID
        sizeof(::enumexpressions::Mode), // Item Type size
        2, // Number of elements
        false // Simple array
    );
}
} // namespace enumexpressions
