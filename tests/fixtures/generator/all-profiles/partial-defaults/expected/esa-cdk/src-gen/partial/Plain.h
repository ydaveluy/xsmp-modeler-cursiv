// -----------------------------------------------------------------------------
// File Name    : Plain.h
// -----------------------------------------------------------------------------
/// @file partial/Plain.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef PARTIAL_PLAIN_H_
#define PARTIAL_PLAIN_H_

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
struct Plain
{
    ::Smp::Int32 first;
    ::Smp::Int32 second;

    static void _Register(::Smp::Publication::ITypeRegistry* registry);
};

/// Universally unique identifier of type Plain.
constexpr ::Smp::Uuid Uuid_Plain { 0x10000000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000003U };
} // namespace partial

#endif // PARTIAL_PLAIN_H_
