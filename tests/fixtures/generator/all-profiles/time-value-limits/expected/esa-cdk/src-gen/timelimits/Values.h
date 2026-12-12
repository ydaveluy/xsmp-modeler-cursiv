// -----------------------------------------------------------------------------
// File Name    : Values.h
// -----------------------------------------------------------------------------
/// @file timelimits/Values.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef TIMELIMITS_VALUES_H_
#define TIMELIMITS_VALUES_H_

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <limits>
#include <Smp/PrimitiveTypes.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <Smp/ViewKind.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace timelimits
{
struct Values
{
    static constexpr ::Smp::Duration MinimumDuration{std::numeric_limits<::Smp::Duration>::lowest()};
    static constexpr ::Smp::Duration AdjacentDuration{-9223372036854775807L};
    static constexpr ::Smp::Duration MaximumDuration{9223372036854775807L};
    static constexpr ::Smp::Duration Zero{0L};
    static constexpr ::Smp::DateTime MinimumDate{std::numeric_limits<::Smp::DateTime>::lowest()};
    static constexpr ::Smp::DateTime AdjacentDate{-9223372036854775807L};
    static constexpr ::Smp::DateTime MaximumDate{9223372036854775807L};
    ::Smp::Duration duration{std::numeric_limits<::Smp::Duration>::lowest()};
    ::Smp::DateTime date{std::numeric_limits<::Smp::DateTime>::lowest()};

    Values() = default;
    ~Values() = default;
    Values(const Values&) = default;
    Values(Values&&) = default;
    Values(::Smp::Duration duration, ::Smp::DateTime date = ::Smp::DateTime{std::numeric_limits<::Smp::DateTime>::lowest()}):
    duration(duration), date(date) {}
    Values& operator=(const Values&) = default;

    static void _Register(::Smp::Publication::ITypeRegistry* registry);
};

/// Universally unique identifier of type Values.
constexpr ::Smp::Uuid Uuid_Values { 0xf5dec028U, 0x82b1U, 0x41deU, 0xbcf3U, 0x82771d76f7a1U };
} // namespace timelimits

#endif // TIMELIMITS_VALUES_H_
