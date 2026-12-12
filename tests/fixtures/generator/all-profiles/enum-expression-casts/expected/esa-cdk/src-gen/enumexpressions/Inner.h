// -----------------------------------------------------------------------------
// File Name    : Inner.h
// -----------------------------------------------------------------------------
/// @file enumexpressions/Inner.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef ENUMEXPRESSIONS_INNER_H_
#define ENUMEXPRESSIONS_INNER_H_

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <enumexpressions/Mode.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <Smp/ViewKind.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace enumexpressions
{
struct Inner
{
    ::enumexpressions::Mode value;

    static void _Register(::Smp::Publication::ITypeRegistry* registry);
};

/// Universally unique identifier of type Inner.
constexpr ::Smp::Uuid Uuid_Inner { 0x86000000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000003U };
} // namespace enumexpressions

#endif // ENUMEXPRESSIONS_INNER_H_
