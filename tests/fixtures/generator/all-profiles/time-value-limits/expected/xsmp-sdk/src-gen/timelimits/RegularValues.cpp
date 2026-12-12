// -----------------------------------------------------------------------------
// File Name    : RegularValues.cpp
// -----------------------------------------------------------------------------
/// @file timelimits/RegularValues.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <cstddef>
#include <Smp/Publication/IStructureType.h>
#include <Smp/ViewKind.h>
#include <timelimits/RegularValues.h>

namespace timelimits
{
void RegularValues::_Register(::Smp::Publication::ITypeRegistry* registry)
{
    auto *type = registry->AddStructureType(
        "RegularValues", // Name
        "", // Description
        ::timelimits::Uuid_RegularValues // UUID
    );

    // Register the Fields of the Class
    type->AddField(
        "duration", // Name
        "", // Description
        ::Smp::Uuids::Uuid_Duration, // Type UUID
        offsetof(RegularValues, duration), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
    type->AddField(
        "date", // Name
        "", // Description
        ::Smp::Uuids::Uuid_DateTime, // Type UUID
        offsetof(RegularValues, date), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
}
} // namespace timelimits
