// -----------------------------------------------------------------------------
// File Name    : Durations.cpp
// -----------------------------------------------------------------------------
/// @file timelimits/Durations.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <Smp/Publication/IArrayType.h>
#include <timelimits/Durations.h>

namespace timelimits
{
void _Register_Durations(::Smp::Publication::ITypeRegistry* registry) {
    registry->AddArrayType(
        "Durations", // Name
        "", // Description
        ::timelimits::Uuid_Durations, // UUID
        ::Smp::Uuids::Uuid_Duration, // Item Type UUID
        sizeof(::Smp::Duration), // Item Type size
        2, // Number of elements
        false // Simple array
    );
}
} // namespace timelimits
