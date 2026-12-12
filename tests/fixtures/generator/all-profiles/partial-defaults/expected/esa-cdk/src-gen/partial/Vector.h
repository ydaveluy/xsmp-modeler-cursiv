// -----------------------------------------------------------------------------
// File Name    : Vector.h
// -----------------------------------------------------------------------------
/// @file partial/Vector.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef PARTIAL_VECTOR_H_
#define PARTIAL_VECTOR_H_

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <esa/ecss/smp/cdk/Array.h>
#include <Smp/PrimitiveTypes.h>
#include <Smp/Publication/ITypeRegistry.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace partial
{
using Vector = ::esa::ecss::smp::cdk::Array<::Smp::Int32, 2>;

/// Universally unique identifier of type Vector.
constexpr ::Smp::Uuid Uuid_Vector { 0x10000000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000004U };

void _Register_Vector(::Smp::Publication::ITypeRegistry* registry);
} // namespace partial

#endif // PARTIAL_VECTOR_H_
