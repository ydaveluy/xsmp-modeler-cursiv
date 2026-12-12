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
#include <TasMdk/Types/Structure.h>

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

template<bool ...Opts>
struct _State : public ::TasMdk::Types::StructureType<Opts...>
{
    // the equivalent raw_type
    using raw_type = ::enumexpressions::State;

    // constructor
    _State(const std::string& name, const std::string& description,
            Smp::IObject *parent, Smp::ViewKind view,
            const Smp::Publication::ITypeRegistry *type_registry, Smp::Uuid typeUuid,
            const raw_type &default_value = raw_type{}) :
            ::TasMdk::Types::StructureType<Opts...>(name, description, parent, view, type_registry->GetType(typeUuid)),
            /// binary initialization
            binary{"binary", "", this, view, type_registry, ::enumexpressions::Uuid_Mode, default_value.binary},
            /// unary initialization
            unary{"unary", "", this, view, type_registry, ::enumexpressions::Uuid_Mode, default_value.unary},
            /// parenthesized initialization
            parenthesized{"parenthesized", "", this, view, type_registry, ::enumexpressions::Uuid_Mode, default_value.parenthesized},
            /// numericReference initialization
            numericReference{"numericReference", "", this, view, type_registry, ::enumexpressions::Uuid_Mode, default_value.numericReference},
            /// literal initialization
            literal{"literal", "", this, view, type_registry, ::enumexpressions::Uuid_Mode, default_value.literal},
            /// enumReference initialization
            enumReference{"enumReference", "", this, view, type_registry, ::enumexpressions::Uuid_Mode, default_value.enumReference},
            /// alias initialization
            alias{"alias", "", this, view, type_registry, ::enumexpressions::Uuid_Mode, default_value.alias},
            /// array initialization
            array{"array", "", this, view, type_registry, ::enumexpressions::Uuid_Modes, default_value.array},
            /// nested initialization
            nested{"nested", "", this, view, type_registry, ::enumexpressions::Uuid_Inner, default_value.nested},
            /// pi initialization
            pi{"pi", "", this, view, type_registry, ::Smp::Uuids::Uuid_Float64, default_value.pi} {
    }

    // copy operator
    _State & operator=(const _State &other)
    {
        binary = other.binary;
        unary = other.unary;
        parenthesized = other.parenthesized;
        numericReference = other.numericReference;
        literal = other.literal;
        enumReference = other.enumReference;
        alias = other.alias;
        array = other.array;
        nested = other.nested;
        pi = other.pi;
        return *this;
    }

    // copy operator from raw_type
    _State & operator=(const raw_type &other)
    {
        binary = other.binary;
        unary = other.unary;
        parenthesized = other.parenthesized;
        numericReference = other.numericReference;
        literal = other.literal;
        enumReference = other.enumReference;
        alias = other.alias;
        array = other.array;
        nested = other.nested;
        pi = other.pi;
        return *this;
    }

    // convert to raw_type
    operator raw_type() const noexcept
    {
        return {binary, unary, parenthesized, numericReference, literal, enumReference, alias, array, nested, pi};
    }
    typename ::TasMdk::SimpleField<::enumexpressions::Mode>::in<Opts...>::type binary;
    typename ::TasMdk::SimpleField<::enumexpressions::Mode>::in<Opts...>::type unary;
    typename ::TasMdk::SimpleField<::enumexpressions::Mode>::in<Opts...>::type parenthesized;
    typename ::TasMdk::SimpleField<::enumexpressions::Mode>::in<Opts...>::type numericReference;
    typename ::TasMdk::SimpleField<::enumexpressions::Mode>::in<Opts...>::type literal;
    typename ::TasMdk::SimpleField<::enumexpressions::Mode>::in<Opts...>::type enumReference;
    typename ::TasMdk::SimpleField<::enumexpressions::Mode>::in<Opts...>::type alias;
    typename ::TasMdk::ArrayField<::enumexpressions::_Modes>::in<Opts...>::type array;
    typename ::TasMdk::StructureField<::enumexpressions::_Inner>::in<Opts...>::type nested;
    typename ::TasMdk::SimpleField<::Smp::Float64>::in<Opts...>::type pi;
};
} // namespace enumexpressions

#endif // ENUMEXPRESSIONS_STATE_H_
