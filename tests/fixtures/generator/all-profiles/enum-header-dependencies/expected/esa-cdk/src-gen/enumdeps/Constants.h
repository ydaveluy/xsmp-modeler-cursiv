// -----------------------------------------------------------------------------
// File Name    : Constants.h
// -----------------------------------------------------------------------------
/// @file enumdeps/Constants.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef ENUMDEPS_CONSTANTS_H_
#define ENUMDEPS_CONSTANTS_H_

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <Smp/PrimitiveTypes.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <Smp/ViewKind.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace enumdeps
{
struct Constants
{
    static constexpr ::Smp::Int32 Base{7};

    static void _Register(::Smp::Publication::ITypeRegistry* registry);
};

/// Universally unique identifier of type Constants.
constexpr ::Smp::Uuid Uuid_Constants { 0xa1200000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000001U };
} // namespace enumdeps

#endif // ENUMDEPS_CONSTANTS_H_
