// -----------------------------------------------------------------------------
// File Name    : Modes.h
// -----------------------------------------------------------------------------
/// @file enumexpressions/Modes.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef ENUMEXPRESSIONS_MODES_H_
#define ENUMEXPRESSIONS_MODES_H_

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <enumexpressions/Mode.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <TasMdk/Types/Array.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace enumexpressions
{
using Modes = ::TasMdk::Types::Array<::enumexpressions::Mode, 2>;

/// Universally unique identifier of type Modes.
constexpr ::Smp::Uuid Uuid_Modes { 0x86000000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000002U };

void _Register_Modes(::Smp::Publication::ITypeRegistry* registry);

template<bool ...Opts>
using _Modes = TasMdk::Types::SimpleArrayType<::enumexpressions::Mode, 2, Opts...>;
} // namespace enumexpressions

#endif // ENUMEXPRESSIONS_MODES_H_
