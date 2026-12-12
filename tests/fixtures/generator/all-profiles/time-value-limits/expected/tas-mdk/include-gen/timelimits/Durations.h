// -----------------------------------------------------------------------------
// File Name    : Durations.h
// -----------------------------------------------------------------------------
/// @file timelimits/Durations.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef TIMELIMITS_DURATIONS_H_
#define TIMELIMITS_DURATIONS_H_

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <Smp/PrimitiveTypes.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <TasMdk/Types/Array.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace timelimits
{
using Durations = ::TasMdk::Types::Array<::Smp::Duration, 2>;

/// Universally unique identifier of type Durations.
constexpr ::Smp::Uuid Uuid_Durations { 0xf5dec028U, 0x82b1U, 0x41deU, 0xbcf3U, 0x82771d76f7a2U };

void _Register_Durations(::Smp::Publication::ITypeRegistry* registry);

template<bool ...Opts>
using _Durations = TasMdk::Types::SimpleArrayType<::Smp::Duration, 2, Opts...>;
} // namespace timelimits

#endif // TIMELIMITS_DURATIONS_H_
