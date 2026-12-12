// -----------------------------------------------------------------------------
// File Name    : InStructure.h
// -----------------------------------------------------------------------------
/// @file timelimits/InStructure.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef TIMELIMITS_INSTRUCTURE_H_
#define TIMELIMITS_INSTRUCTURE_H_

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <limits>
#include <Smp/Publication/ITypeRegistry.h>
#include <Smp/ViewKind.h>
#include <timelimits/Timestamp.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace timelimits
{
struct InStructure
{
    ::timelimits::Timestamp nested{ /* .value = */std::numeric_limits<::Smp::DateTime>::lowest()};

    InStructure() = default;
    ~InStructure() = default;
    InStructure(const InStructure&) = default;
    InStructure(InStructure&&) = default;
    InStructure(::timelimits::Timestamp nested):
    nested(nested) {}
    InStructure& operator=(const InStructure&) = default;

    static void _Register(::Smp::Publication::ITypeRegistry* registry);
};

/// Universally unique identifier of type InStructure.
constexpr ::Smp::Uuid Uuid_InStructure { 0xf5dec028U, 0x82b1U, 0x41deU, 0xbcf3U, 0x82771d76f7a5U };
} // namespace timelimits

#endif // TIMELIMITS_INSTRUCTURE_H_
