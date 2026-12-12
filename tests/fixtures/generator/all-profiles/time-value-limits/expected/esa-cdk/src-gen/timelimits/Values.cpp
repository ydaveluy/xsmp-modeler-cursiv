// -----------------------------------------------------------------------------
// File Name    : Values.cpp
// -----------------------------------------------------------------------------
/// @file timelimits/Values.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <cstddef>
#include <Smp/Publication/IStructureType.h>
#include <Smp/ViewKind.h>
#include <timelimits/Values.h>

namespace timelimits
{
constexpr ::Smp::Duration Values::MinimumDuration;

constexpr ::Smp::Duration Values::AdjacentDuration;

constexpr ::Smp::Duration Values::MaximumDuration;

constexpr ::Smp::Duration Values::Zero;

constexpr ::Smp::DateTime Values::MinimumDate;

constexpr ::Smp::DateTime Values::AdjacentDate;

constexpr ::Smp::DateTime Values::MaximumDate;

void Values::_Register(::Smp::Publication::ITypeRegistry* registry)
{
    auto *type = registry->AddStructureType(
        "Values", // Name
        "", // Description
        ::timelimits::Uuid_Values // UUID
    );

    // Register the Fields of the Class
    type->AddField(
        "duration", // Name
        "", // Description
        ::Smp::Uuids::Uuid_Duration, // Type UUID
        offsetof(Values, duration), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
    type->AddField(
        "date", // Name
        "", // Description
        ::Smp::Uuids::Uuid_DateTime, // Type UUID
        offsetof(Values, date), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
}
} // namespace timelimits
