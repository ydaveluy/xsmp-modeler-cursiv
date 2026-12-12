// -----------------------------------------------------------------------------
// File Name    : Plain.cpp
// -----------------------------------------------------------------------------
/// @file partial/Plain.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <cstddef>
#include <partial/Plain.h>
#include <Smp/Publication/IStructureType.h>
#include <Smp/ViewKind.h>

namespace partial
{
void Plain::_Register(::Smp::Publication::ITypeRegistry* registry)
{
    auto *type = registry->AddStructureType(
        "Plain", // Name
        "", // Description
        ::partial::Uuid_Plain // UUID
    );

    // Register the Fields of the Class
    type->AddField(
        "first", // Name
        "", // Description
        ::Smp::Uuids::Uuid_Int32, // Type UUID
        offsetof(Plain, first), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
    type->AddField(
        "second", // Name
        "", // Description
        ::Smp::Uuids::Uuid_Int32, // Type UUID
        offsetof(Plain, second), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
}
} // namespace partial
