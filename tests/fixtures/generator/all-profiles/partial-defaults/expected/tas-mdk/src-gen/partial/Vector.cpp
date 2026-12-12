// -----------------------------------------------------------------------------
// File Name    : Vector.cpp
// -----------------------------------------------------------------------------
/// @file partial/Vector.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <partial/Vector.h>
#include <Smp/Publication/IArrayType.h>

namespace partial
{
void _Register_Vector(::Smp::Publication::ITypeRegistry* registry) {
    registry->AddArrayType(
        "Vector", // Name
        "", // Description
        ::partial::Uuid_Vector, // UUID
        ::Smp::Uuids::Uuid_Int32, // Item Type UUID
        sizeof(::Smp::Int32), // Item Type size
        2, // Number of elements
        false // Simple array
    );
}
} // namespace partial
