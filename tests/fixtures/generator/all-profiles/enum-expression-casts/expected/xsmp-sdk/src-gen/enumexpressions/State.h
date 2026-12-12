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
struct State {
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

    static void _Register(::Smp::Publication::ITypeRegistry* registry);

    template<typename _BASE> struct _Field : public _BASE {
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry,
               ::Smp::Uuid typeUuid, ::Smp::String8 name,
               ::Smp::String8 description = "", ::Smp::IObject *parent = nullptr,
               ::Smp::ViewKind view = ::Smp::ViewKind::VK_All)
            : _Field(typeRegistry, typeUuid, name, description, parent, view,
                     ::enumexpressions::State{}) {}
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry, ::Smp::Uuid typeUuid,
               ::Smp::String8 name, ::Smp::String8 description, ::Smp::IObject *parent,
               ::Smp::ViewKind view, const ::enumexpressions::State &value) :
            _BASE(typeRegistry, typeUuid, name, description, parent, view),
            // Field binary
            binary{
                typeRegistry, // Type Registry
                ::enumexpressions::Uuid_Mode, //Type UUID
                "binary", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.binary // Value
            },
            // Field unary
            unary{
                typeRegistry, // Type Registry
                ::enumexpressions::Uuid_Mode, //Type UUID
                "unary", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.unary // Value
            },
            // Field parenthesized
            parenthesized{
                typeRegistry, // Type Registry
                ::enumexpressions::Uuid_Mode, //Type UUID
                "parenthesized", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.parenthesized // Value
            },
            // Field numericReference
            numericReference{
                typeRegistry, // Type Registry
                ::enumexpressions::Uuid_Mode, //Type UUID
                "numericReference", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.numericReference // Value
            },
            // Field literal
            literal{
                typeRegistry, // Type Registry
                ::enumexpressions::Uuid_Mode, //Type UUID
                "literal", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.literal // Value
            },
            // Field enumReference
            enumReference{
                typeRegistry, // Type Registry
                ::enumexpressions::Uuid_Mode, //Type UUID
                "enumReference", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.enumReference // Value
            },
            // Field alias
            alias{
                typeRegistry, // Type Registry
                ::enumexpressions::Uuid_Mode, //Type UUID
                "alias", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.alias // Value
            },
            // Field array
            array{
                typeRegistry, // Type Registry
                ::enumexpressions::Uuid_Modes, //Type UUID
                "array", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.array // Value
            },
            // Field nested
            nested{
                typeRegistry, // Type Registry
                ::enumexpressions::Uuid_Inner, //Type UUID
                "nested", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.nested // Value
            },
            // Field pi
            pi{
                typeRegistry, // Type Registry
                ::Smp::Uuids::Uuid_Float64, //Type UUID
                "pi", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.pi // Value
            }
        {
        }
        _Field(const _Field&) = delete;
        _Field& operator=(const _Field&) = delete;

        // copy operator from ::enumexpressions::State
        _Field & operator=(const ::enumexpressions::State &other) {
            this->binary = other.binary;
            this->unary = other.unary;
            this->parenthesized = other.parenthesized;
            this->numericReference = other.numericReference;
            this->literal = other.literal;
            this->enumReference = other.enumReference;
            this->alias = other.alias;
            this->array = other.array;
            this->nested = other.nested;
            this->pi = other.pi;
            return *this;
        }

        // implicit convertion to ::enumexpressions::State
        operator ::enumexpressions::State() const noexcept {
            return {binary, unary, parenthesized, numericReference, literal, enumReference, alias, array, nested, pi};
        }

        // Fields declaration
        typename _BASE::template Field<::enumexpressions::Mode> binary;
        typename _BASE::template Field<::enumexpressions::Mode> unary;
        typename _BASE::template Field<::enumexpressions::Mode> parenthesized;
        typename _BASE::template Field<::enumexpressions::Mode> numericReference;
        typename _BASE::template Field<::enumexpressions::Mode> literal;
        typename _BASE::template Field<::enumexpressions::Mode> enumReference;
        typename _BASE::template Field<::enumexpressions::Mode> alias;
        typename _BASE::template Field<::enumexpressions::Modes> array;
        typename _BASE::template Field<::enumexpressions::Inner> nested;
        typename _BASE::template Field<::Smp::Float64> pi;
    };
};

/// Universally unique identifier of type State.
inline constexpr ::Smp::Uuid Uuid_State { 0x86000000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000004U };
} // namespace enumexpressions

#endif // ENUMEXPRESSIONS_STATE_H_
