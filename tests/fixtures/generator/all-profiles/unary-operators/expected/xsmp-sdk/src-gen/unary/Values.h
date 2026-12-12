// -----------------------------------------------------------------------------
// File Name    : Values.h
// -----------------------------------------------------------------------------
/// @file unary/Values.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef UNARY_VALUES_H_
#define UNARY_VALUES_H_

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <Smp/PrimitiveTypes.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <Smp/ViewKind.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace unary
{
struct Values {
    static constexpr ::Smp::Int32 Base{7};
    static constexpr ::Smp::Int32 DoubleMinus{-(-1)};
    static constexpr ::Smp::Int32 TripleMinus{-(-(-1))};
    static constexpr ::Smp::Int32 Mixed{-(+1)};
    static constexpr ::Smp::Int32 Negative{-7};
    static constexpr ::Smp::Bool Negated{!false};
    static constexpr ::Smp::Int32 DoublePlus{+(+Base)};
    ::Smp::Int32 value{+(+1)};

    static void _Register(::Smp::Publication::ITypeRegistry* registry);

    template<typename _BASE> struct _Field : public _BASE {
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry,
               ::Smp::Uuid typeUuid, ::Smp::String8 name,
               ::Smp::String8 description = "", ::Smp::IObject *parent = nullptr,
               ::Smp::ViewKind view = ::Smp::ViewKind::VK_All)
            : _Field(typeRegistry, typeUuid, name, description, parent, view,
                     ::unary::Values{}) {}
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry, ::Smp::Uuid typeUuid,
               ::Smp::String8 name, ::Smp::String8 description, ::Smp::IObject *parent,
               ::Smp::ViewKind view, const ::unary::Values &value) :
            _BASE(typeRegistry, typeUuid, name, description, parent, view),
            // Field value
            value{
                typeRegistry, // Type Registry
                ::Smp::Uuids::Uuid_Int32, //Type UUID
                "value", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.value // Value
            }
        {
        }
        _Field(const _Field&) = delete;
        _Field& operator=(const _Field&) = delete;

        // copy operator from ::unary::Values
        _Field & operator=(const ::unary::Values &other) {
            this->value = other.value;
            return *this;
        }

        // implicit convertion to ::unary::Values
        operator ::unary::Values() const noexcept {
            return {value};
        }

        // Fields declaration
        typename _BASE::template Field<::Smp::Int32> value;
    };
};

/// Universally unique identifier of type Values.
inline constexpr ::Smp::Uuid Uuid_Values { 0xa1100000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000001U };
} // namespace unary

#endif // UNARY_VALUES_H_
