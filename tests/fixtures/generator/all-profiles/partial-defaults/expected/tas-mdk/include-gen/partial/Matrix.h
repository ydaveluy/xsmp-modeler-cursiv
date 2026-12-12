// -----------------------------------------------------------------------------
// File Name    : Matrix.h
// -----------------------------------------------------------------------------
/// @file partial/Matrix.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef PARTIAL_MATRIX_H_
#define PARTIAL_MATRIX_H_

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <partial/Vector.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <TasMdk/Types/Array.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace partial
{
using Matrix = ::TasMdk::Types::Array<::partial::Vector, 2>;

/// Universally unique identifier of type Matrix.
constexpr ::Smp::Uuid Uuid_Matrix { 0x10000000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000005U };

void _Register_Matrix(::Smp::Publication::ITypeRegistry* registry);

template<bool ...Opts>
using _Matrix = TasMdk::Types::ArrayType<::partial::_Vector, 2, Opts...>;
} // namespace partial

#endif // PARTIAL_MATRIX_H_
