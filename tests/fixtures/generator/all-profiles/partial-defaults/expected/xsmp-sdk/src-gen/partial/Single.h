// -----------------------------------------------------------------------------
// File Name    : Single.h
// -----------------------------------------------------------------------------
/// @file partial/Single.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef PARTIAL_SINGLE_H_
#define PARTIAL_SINGLE_H_

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <Smp/PrimitiveTypes.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <Smp/ViewKind.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace partial
{
struct Single {
    ::Smp::Int32 value{3};

    static void _Register(::Smp::Publication::ITypeRegistry* registry);

    template<typename _BASE> struct _Field : public _BASE {
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry,
               ::Smp::Uuid typeUuid, ::Smp::String8 name,
               ::Smp::String8 description = "", ::Smp::IObject *parent = nullptr,
               ::Smp::ViewKind view = ::Smp::ViewKind::VK_All)
            : _Field(typeRegistry, typeUuid, name, description, parent, view,
                     ::partial::Single{}) {}
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry, ::Smp::Uuid typeUuid,
               ::Smp::String8 name, ::Smp::String8 description, ::Smp::IObject *parent,
               ::Smp::ViewKind view, const ::partial::Single &value) :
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

        // copy operator from ::partial::Single
        _Field & operator=(const ::partial::Single &other) {
            this->value = other.value;
            return *this;
        }

        // implicit convertion to ::partial::Single
        operator ::partial::Single() const noexcept {
            return {value};
        }

        // Fields declaration
        typename _BASE::template Field<::Smp::Int32> value;
    };
};

/// Universally unique identifier of type Single.
inline constexpr ::Smp::Uuid Uuid_Single { 0x10000000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000002U };
} // namespace partial

#endif // PARTIAL_SINGLE_H_
