// -----------------------------------------------------------------------------
// File Name    : Plain.h
// -----------------------------------------------------------------------------
/// @file partial/Plain.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef PARTIAL_PLAIN_H_
#define PARTIAL_PLAIN_H_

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
struct Plain {
    ::Smp::Int32 first;
    ::Smp::Int32 second;

    static void _Register(::Smp::Publication::ITypeRegistry* registry);

    template<typename _BASE> struct _Field : public _BASE {
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry,
               ::Smp::Uuid typeUuid, ::Smp::String8 name,
               ::Smp::String8 description = "", ::Smp::IObject *parent = nullptr,
               ::Smp::ViewKind view = ::Smp::ViewKind::VK_All)
            : _Field(typeRegistry, typeUuid, name, description, parent, view,
                     ::partial::Plain{}) {}
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry, ::Smp::Uuid typeUuid,
               ::Smp::String8 name, ::Smp::String8 description, ::Smp::IObject *parent,
               ::Smp::ViewKind view, const ::partial::Plain &value) :
            _BASE(typeRegistry, typeUuid, name, description, parent, view),
            // Field first
            first{
                typeRegistry, // Type Registry
                ::Smp::Uuids::Uuid_Int32, //Type UUID
                "first", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.first // Value
            },
            // Field second
            second{
                typeRegistry, // Type Registry
                ::Smp::Uuids::Uuid_Int32, //Type UUID
                "second", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.second // Value
            }
        {
        }
        _Field(const _Field&) = delete;
        _Field& operator=(const _Field&) = delete;

        // copy operator from ::partial::Plain
        _Field & operator=(const ::partial::Plain &other) {
            this->first = other.first;
            this->second = other.second;
            return *this;
        }

        // implicit convertion to ::partial::Plain
        operator ::partial::Plain() const noexcept {
            return {first, second};
        }

        // Fields declaration
        typename _BASE::template Field<::Smp::Int32> first;
        typename _BASE::template Field<::Smp::Int32> second;
    };
};

/// Universally unique identifier of type Plain.
inline constexpr ::Smp::Uuid Uuid_Plain { 0x10000000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000003U };
} // namespace partial

#endif // PARTIAL_PLAIN_H_
