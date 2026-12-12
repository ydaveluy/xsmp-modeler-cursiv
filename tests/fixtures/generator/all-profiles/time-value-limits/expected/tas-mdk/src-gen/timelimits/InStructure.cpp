// -----------------------------------------------------------------------------
// File Name    : InStructure.cpp
// -----------------------------------------------------------------------------
/// @file timelimits/InStructure.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <cstddef>
#include <Smp/Publication/IStructureType.h>
#include <Smp/ViewKind.h>
#include <timelimits/InStructure.h>

namespace timelimits
{
void InStructure::_Register(::Smp::Publication::ITypeRegistry* registry)
{
    auto *type = registry->AddStructureType(
        "InStructure", // Name
        "", // Description
        ::timelimits::Uuid_InStructure // UUID
    );

    // Register the Fields of the Class
    type->AddField(
        "nested", // Name
        "", // Description
        ::timelimits::Uuid_Timestamp, // Type UUID
        offsetof(InStructure, nested), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
}
} // namespace timelimits
