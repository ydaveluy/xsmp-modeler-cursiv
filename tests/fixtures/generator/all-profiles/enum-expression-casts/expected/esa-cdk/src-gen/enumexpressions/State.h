// -----------------------------------------------------------------------------
// File Name    : State.h
// -----------------------------------------------------------------------------
/// @file enumexpressions/State.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef ENUMEXPRESSIONS_STATE_H_
#define ENUMEXPRESSIONS_STATE_H_

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <cmath>
#include <enumexpressions/Inner.h>
#include <enumexpressions/Mode.h>
#include <enumexpressions/Modes.h>
#include <Smp/PrimitiveTypes.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <Smp/ViewKind.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace enumexpressions
{
struct State
{
    static constexpr ::Smp::Int32 Base{2};
    static constexpr ::enumexpressions::Mode Alias{::enumexpressions::Mode::One};
    static constexpr ::enumexpressions::Mode Calculated{static_cast<::enumexpressions::Mode>(Base - 1)};
    ::enumexpressions::Mode binary{static_cast<::enumexpressions::Mode>(2 - 1)};
    ::enumexpressions::Mode unary{static_cast<::enumexpressions::Mode>(-1)};
    ::enumexpressions::Mode parenthesized{static_cast<::enumexpressions::Mode>((2 - 1))};
    ::enumexpressions::Mode numericReference{static_cast<::enumexpressions::Mode>(Base)};
    ::enumexpressions::Mode literal{::enumexpressions::Mode::One};
    ::enumexpressions::Mode enumReference{::enumexpressions::Mode::One};
    ::enumexpressions::Mode alias{Alias};
    ::enumexpressions::Modes array{{ static_cast<::enumexpressions::Mode>(2 - 1), static_cast<::enumexpressions::Mode>(-1)}};
    ::enumexpressions::Inner nested{ /* .value = */static_cast<::enumexpressions::Mode>(2 - 1)};
    ::Smp::Float64 pi{-1.0};

    State() = default;
    ~State() = default;
    State(const State&) = default;
    State(State&&) = default;
    State(::enumexpressions::Mode binary, ::enumexpressions::Mode unary = ::enumexpressions::Mode{static_cast<::enumexpressions::Mode>(-1)}, ::enumexpressions::Mode parenthesized = ::enumexpressions::Mode{static_cast<::enumexpressions::Mode>((2 - 1))}, ::enumexpressions::Mode numericReference = ::enumexpressions::Mode{static_cast<::enumexpressions::Mode>(Base)}, ::enumexpressions::Mode literal = ::enumexpressions::Mode{::enumexpressions::Mode::One}, ::enumexpressions::Mode enumReference = ::enumexpressions::Mode{::enumexpressions::Mode::One}, ::enumexpressions::Mode alias = ::enumexpressions::Mode{Alias}, ::enumexpressions::Modes array = ::enumexpressions::Modes{{ static_cast<::enumexpressions::Mode>(2 - 1), static_cast<::enumexpressions::Mode>(-1)}}, ::enumexpressions::Inner nested = ::enumexpressions::Inner{ /* .value = */static_cast<::enumexpressions::Mode>(2 - 1)}, ::Smp::Float64 pi = ::Smp::Float64{-1.0}):
    binary(binary), unary(unary), parenthesized(parenthesized), numericReference(numericReference), literal(literal), enumReference(enumReference), alias(alias), array(array), nested(nested), pi(pi) {}
    State& operator=(const State&) = default;

    static void _Register(::Smp::Publication::ITypeRegistry* registry);
};

/// Universally unique identifier of type State.
constexpr ::Smp::Uuid Uuid_State { 0x86000000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000004U };
} // namespace enumexpressions

#endif // ENUMEXPRESSIONS_STATE_H_
