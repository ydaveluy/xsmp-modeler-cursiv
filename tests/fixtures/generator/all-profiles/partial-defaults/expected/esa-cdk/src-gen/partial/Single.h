// -----------------------------------------------------------------------------
// File Name    : Single.h
// -----------------------------------------------------------------------------
/// @file partial/Single.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef PARTIAL_SINGLE_H_
#define PARTIAL_SINGLE_H_

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <Smp/PrimitiveTypes.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <Smp/ViewKind.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace partial
{
struct Single
{
    ::Smp::Int32 value{3};

    Single() = default;
    ~Single() = default;
    Single(const Single&) = default;
    Single(Single&&) = default;
    Single(::Smp::Int32 value):
    value(value) {}
    Single& operator=(const Single&) = default;

    static void _Register(::Smp::Publication::ITypeRegistry* registry);
};

/// Universally unique identifier of type Single.
constexpr ::Smp::Uuid Uuid_Single { 0x10000000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000002U };
} // namespace partial

#endif // PARTIAL_SINGLE_H_
