// -----------------------------------------------------------------------------
// File Name    : InArray.h
// -----------------------------------------------------------------------------
/// @file timelimits/InArray.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef TIMELIMITS_INARRAY_H_
#define TIMELIMITS_INARRAY_H_

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <limits>
#include <Smp/Publication/ITypeRegistry.h>
#include <Smp/ViewKind.h>
#include <timelimits/Durations.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace timelimits
{
struct InArray
{
    ::timelimits::Durations values{{ std::numeric_limits<::Smp::Duration>::lowest(), 0L}};

    InArray() = default;
    ~InArray() = default;
    InArray(const InArray&) = default;
    InArray(InArray&&) = default;
    InArray(::timelimits::Durations values):
    values(values) {}
    InArray& operator=(const InArray&) = default;

    static void _Register(::Smp::Publication::ITypeRegistry* registry);
};

/// Universally unique identifier of type InArray.
constexpr ::Smp::Uuid Uuid_InArray { 0xf5dec028U, 0x82b1U, 0x41deU, 0xbcf3U, 0x82771d76f7a3U };
} // namespace timelimits

#endif // TIMELIMITS_INARRAY_H_
