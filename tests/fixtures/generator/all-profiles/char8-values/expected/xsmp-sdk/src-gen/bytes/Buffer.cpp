// -----------------------------------------------------------------------------
// File Name    : Buffer.cpp
// -----------------------------------------------------------------------------
/// @file bytes/Buffer.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <bytes/Buffer.h>
#include <Smp/Publication/IArrayType.h>

namespace bytes
{
void _Register_Buffer(::Smp::Publication::ITypeRegistry* registry) {
    registry->AddArrayType(
        "Buffer", // Name
        "", // Description
        ::bytes::Uuid_Buffer, // UUID
        ::Smp::Uuids::Uuid_Char8, // Item Type UUID
        sizeof(::Smp::Char8), // Item Type size
        4, // Number of elements
        false // Simple array
    );
}
} // namespace bytes
