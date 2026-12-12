// -----------------------------------------------------------------------------
// File Name    : RegularValues.h
// -----------------------------------------------------------------------------
/// @file timelimits/RegularValues.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef TIMELIMITS_REGULARVALUES_H_
#define TIMELIMITS_REGULARVALUES_H_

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
struct RegularValues
{
    ::Smp::Duration duration{-9223372036854775807L};
    ::Smp::DateTime date{9223372036854775807L};
    ::Smp::String8 text{"-PT9223372036.854775808S"};

    RegularValues() = default;
    ~RegularValues() = default;
    RegularValues(const RegularValues&) = default;
    RegularValues(RegularValues&&) = default;
    RegularValues(::Smp::Duration duration, ::Smp::DateTime date = ::Smp::DateTime{9223372036854775807L}, ::Smp::String8 text = ::Smp::String8{"-PT9223372036.854775808S"}):
    duration(duration), date(date), text(text) {}
    RegularValues& operator=(const RegularValues&) = default;

    static void _Register(::Smp::Publication::ITypeRegistry* registry);
};

/// Universally unique identifier of type RegularValues.
constexpr ::Smp::Uuid Uuid_RegularValues { 0xf5dec028U, 0x82b1U, 0x41deU, 0xbcf3U, 0x82771d76f7a7U };
} // namespace timelimits

#endif // TIMELIMITS_REGULARVALUES_H_
