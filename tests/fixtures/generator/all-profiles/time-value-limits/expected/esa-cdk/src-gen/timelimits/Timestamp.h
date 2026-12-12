// -----------------------------------------------------------------------------
// File Name    : Timestamp.h
// -----------------------------------------------------------------------------
/// @file timelimits/Timestamp.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef TIMELIMITS_TIMESTAMP_H_
#define TIMELIMITS_TIMESTAMP_H_

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <Smp/PrimitiveTypes.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <Smp/ViewKind.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace timelimits
{
struct Timestamp
{
    ::Smp::DateTime value;

    static void _Register(::Smp::Publication::ITypeRegistry* registry);
};

/// Universally unique identifier of type Timestamp.
constexpr ::Smp::Uuid Uuid_Timestamp { 0xf5dec028U, 0x82b1U, 0x41deU, 0xbcf3U, 0x82771d76f7a4U };
} // namespace timelimits

#endif // TIMELIMITS_TIMESTAMP_H_
