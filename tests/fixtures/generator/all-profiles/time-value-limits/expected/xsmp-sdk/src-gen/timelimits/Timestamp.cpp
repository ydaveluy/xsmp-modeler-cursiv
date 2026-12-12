// -----------------------------------------------------------------------------
// File Name    : Timestamp.cpp
// -----------------------------------------------------------------------------
/// @file timelimits/Timestamp.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <cstddef>
#include <Smp/Publication/IStructureType.h>
#include <Smp/ViewKind.h>
#include <timelimits/Timestamp.h>

namespace timelimits
{
void Timestamp::_Register(::Smp::Publication::ITypeRegistry* registry)
{
    auto *type = registry->AddStructureType(
        "Timestamp", // Name
        "", // Description
        ::timelimits::Uuid_Timestamp // UUID
    );

    // Register the Fields of the Class
    type->AddField(
        "value", // Name
        "", // Description
        ::Smp::Uuids::Uuid_DateTime, // Type UUID
        offsetof(Timestamp, value), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
}
} // namespace timelimits
