// -----------------------------------------------------------------------------
// File Name    : Matrix.cpp
// -----------------------------------------------------------------------------
/// @file partial/Matrix.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <partial/Matrix.h>
#include <Smp/Publication/IArrayType.h>

namespace partial
{
void _Register_Matrix(::Smp::Publication::ITypeRegistry* registry) {
    registry->AddArrayType(
        "Matrix", // Name
        "", // Description
        ::partial::Uuid_Matrix, // UUID
        ::partial::Uuid_Vector, // Item Type UUID
        sizeof(::partial::Vector), // Item Type size
        2, // Number of elements
        false // Simple array
    );
}
} // namespace partial
