// -----------------------------------------------------------------------------
// File Name    : Holder.h
// -----------------------------------------------------------------------------
/// @file partial/Holder.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef PARTIAL_HOLDER_H_
#define PARTIAL_HOLDER_H_

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <partial/Composite.h>
#include <partial/Pair.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <Smp/ViewKind.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace partial
{
struct Holder
{
    ::partial::Pair empty{ };
    ::partial::Pair partial{ 7};
    ::partial::Pair complete{ 7, 8, 9};
    ::partial::Composite composite{ 42};

    Holder() = default;
    ~Holder() = default;
    Holder(const Holder&) = default;
    Holder(Holder&&) = default;
    Holder(::partial::Pair empty, ::partial::Pair partial = ::partial::Pair{ 7}, ::partial::Pair complete = ::partial::Pair{ 7, 8, 9}, ::partial::Composite composite = ::partial::Composite{ 42}):
    empty(empty), partial(partial), complete(complete), composite(composite) {}
    Holder& operator=(const Holder&) = default;

    static void _Register(::Smp::Publication::ITypeRegistry* registry);
};

/// Universally unique identifier of type Holder.
constexpr ::Smp::Uuid Uuid_Holder { 0x10000000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000009U };
} // namespace partial

#endif // PARTIAL_HOLDER_H_
