// -----------------------------------------------------------------------------
// File Name    : InArray.cpp
// -----------------------------------------------------------------------------
/// @file timelimits/InArray.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <cstddef>
#include <Smp/Publication/IStructureType.h>
#include <Smp/ViewKind.h>
#include <timelimits/InArray.h>

namespace timelimits
{
void InArray::_Register(::Smp::Publication::ITypeRegistry* registry)
{
    auto *type = registry->AddStructureType(
        "InArray", // Name
        "", // Description
        ::timelimits::Uuid_InArray // UUID
    );

    // Register the Fields of the Class
    type->AddField(
        "values", // Name
        "", // Description
        ::timelimits::Uuid_Durations, // Type UUID
        offsetof(InArray, values), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
}
} // namespace timelimits
