// -----------------------------------------------------------------------------
// File Name    : Buffer.h
// -----------------------------------------------------------------------------
/// @file bytes/Buffer.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef BYTES_BUFFER_H_
#define BYTES_BUFFER_H_

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <Smp/PrimitiveTypes.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <Xsmp/Array.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace bytes
{
using Buffer = ::Xsmp::Array<::Smp::Char8, 4>;

/// Universally unique identifier of type Buffer.
inline constexpr ::Smp::Uuid Uuid_Buffer { 0x8e4cfaedU, 0xcb15U, 0x448dU, 0xb6d6U, 0xf06441c98298U };

void _Register_Buffer(::Smp::Publication::ITypeRegistry* registry);
} // namespace bytes

#endif // BYTES_BUFFER_H_
