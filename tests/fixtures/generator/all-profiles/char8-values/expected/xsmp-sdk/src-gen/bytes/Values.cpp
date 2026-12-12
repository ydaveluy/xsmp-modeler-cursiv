// -----------------------------------------------------------------------------
// File Name    : Values.cpp
// -----------------------------------------------------------------------------
/// @file bytes/Values.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <bytes/Values.h>
#include <cstddef>
#include <Smp/Publication/IStructureType.h>
#include <Smp/ViewKind.h>

namespace bytes
{
void Values::_Register(::Smp::Publication::ITypeRegistry* registry)
{
    auto *type = registry->AddStructureType(
        "Values", // Name
        "", // Description
        ::bytes::Uuid_Values // UUID
    );

    // Register the Fields of the Class
    type->AddField(
        "buffer", // Name
        "", // Description
        ::bytes::Uuid_Buffer, // Type UUID
        offsetof(Values, buffer), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
}
} // namespace bytes
