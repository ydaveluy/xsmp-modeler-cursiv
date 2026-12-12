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

#include <Smp/PrimitiveTypes.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <TasMdk/Types/Array.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace partial
{
using Vector = ::TasMdk::Types::Array<::Smp::Int32, 2>;

/// Universally unique identifier of type Vector.
constexpr ::Smp::Uuid Uuid_Vector { 0x10000000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000004U };

void _Register_Vector(::Smp::Publication::ITypeRegistry* registry);

template<bool ...Opts>
using _Vector = TasMdk::Types::SimpleArrayType<::Smp::Int32, 2, Opts...>;
} // namespace partial

#endif // PARTIAL_VECTOR_H_
