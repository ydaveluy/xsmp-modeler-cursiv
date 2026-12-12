// -----------------------------------------------------------------------------
// File Name    : Pair.h
// -----------------------------------------------------------------------------
/// @file partial/Pair.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef PARTIAL_PAIR_H_
#define PARTIAL_PAIR_H_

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
struct Pair {
    ::Smp::Int32 first{1};
    ::Smp::Int32 second{2};
    ::Smp::Int32 third;

    static void _Register(::Smp::Publication::ITypeRegistry* registry);

    template<typename _BASE> struct _Field : public _BASE {
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry,
               ::Smp::Uuid typeUuid, ::Smp::String8 name,
               ::Smp::String8 description = "", ::Smp::IObject *parent = nullptr,
               ::Smp::ViewKind view = ::Smp::ViewKind::VK_All)
            : _Field(typeRegistry, typeUuid, name, description, parent, view,
                     ::partial::Pair{}) {}
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry, ::Smp::Uuid typeUuid,
               ::Smp::String8 name, ::Smp::String8 description, ::Smp::IObject *parent,
               ::Smp::ViewKind view, const ::partial::Pair &value) :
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
            },
            // Field third
            third{
                typeRegistry, // Type Registry
                ::Smp::Uuids::Uuid_Int32, //Type UUID
                "third", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.third // Value
            }
        {
        }
        _Field(const _Field&) = delete;
        _Field& operator=(const _Field&) = delete;

        // copy operator from ::partial::Pair
        _Field & operator=(const ::partial::Pair &other) {
            this->first = other.first;
            this->second = other.second;
            this->third = other.third;
            return *this;
        }

        // implicit convertion to ::partial::Pair
        operator ::partial::Pair() const noexcept {
            return {first, second, third};
        }

        // Fields declaration
        typename _BASE::template Field<::Smp::Int32> first;
        typename _BASE::template Field<::Smp::Int32> second;
        typename _BASE::template Field<::Smp::Int32> third;
    };
};

/// Universally unique identifier of type Pair.
inline constexpr ::Smp::Uuid Uuid_Pair { 0x10000000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000001U };
} // namespace partial

#endif // PARTIAL_PAIR_H_
