// -----------------------------------------------------------------------------
// File Name    : Pair.h
// -----------------------------------------------------------------------------
/// @file partial/Pair.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef PARTIAL_PAIR_H_
#define PARTIAL_PAIR_H_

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
struct Pair
{
    ::Smp::Int32 first{1};
    ::Smp::Int32 second{2};
    ::Smp::Int32 third;

    Pair() = default;
    ~Pair() = default;
    Pair(const Pair&) = default;
    Pair(Pair&&) = default;
    Pair(::Smp::Int32 first, ::Smp::Int32 second = ::Smp::Int32{2}, ::Smp::Int32 third = ::Smp::Int32{}):
    first(first), second(second), third(third) {}
    Pair& operator=(const Pair&) = default;

    static void _Register(::Smp::Publication::ITypeRegistry* registry);
};

/// Universally unique identifier of type Pair.
constexpr ::Smp::Uuid Uuid_Pair { 0x10000000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000001U };
} // namespace partial

#endif // PARTIAL_PAIR_H_
