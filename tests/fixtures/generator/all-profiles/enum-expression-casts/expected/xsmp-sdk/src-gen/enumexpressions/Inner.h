// -----------------------------------------------------------------------------
// File Name    : Inner.h
// -----------------------------------------------------------------------------
/// @file enumexpressions/Inner.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef ENUMEXPRESSIONS_INNER_H_
#define ENUMEXPRESSIONS_INNER_H_

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <enumexpressions/Mode.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <Smp/ViewKind.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace enumexpressions
{
struct Inner {
    ::enumexpressions::Mode value;

    static void _Register(::Smp::Publication::ITypeRegistry* registry);

    template<typename _BASE> struct _Field : public _BASE {
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry,
               ::Smp::Uuid typeUuid, ::Smp::String8 name,
               ::Smp::String8 description = "", ::Smp::IObject *parent = nullptr,
               ::Smp::ViewKind view = ::Smp::ViewKind::VK_All)
            : _Field(typeRegistry, typeUuid, name, description, parent, view,
                     ::enumexpressions::Inner{}) {}
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry, ::Smp::Uuid typeUuid,
               ::Smp::String8 name, ::Smp::String8 description, ::Smp::IObject *parent,
               ::Smp::ViewKind view, const ::enumexpressions::Inner &value) :
            _BASE(typeRegistry, typeUuid, name, description, parent, view),
            // Field value
            value{
                typeRegistry, // Type Registry
                ::enumexpressions::Uuid_Mode, //Type UUID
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

        // copy operator from ::enumexpressions::Inner
        _Field & operator=(const ::enumexpressions::Inner &other) {
            this->value = other.value;
            return *this;
        }

        // implicit convertion to ::enumexpressions::Inner
        operator ::enumexpressions::Inner() const noexcept {
            return {value};
        }

        // Fields declaration
        typename _BASE::template Field<::enumexpressions::Mode> value;
    };
};

/// Universally unique identifier of type Inner.
inline constexpr ::Smp::Uuid Uuid_Inner { 0x86000000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000003U };
} // namespace enumexpressions

#endif // ENUMEXPRESSIONS_INNER_H_
