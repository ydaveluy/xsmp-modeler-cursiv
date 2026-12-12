// -----------------------------------------------------------------------------
// File Name    : Holder.h
// -----------------------------------------------------------------------------
/// @file partial/Holder.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef PARTIAL_HOLDER_H_
#define PARTIAL_HOLDER_H_

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <partial/Composite.h>
#include <partial/Pair.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <Smp/ViewKind.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace partial
{
struct Holder {
    ::partial::Pair empty{ };
    ::partial::Pair partial{ 7};
    ::partial::Pair complete{ 7, 8, 9};
    ::partial::Composite composite{ 42};

    static void _Register(::Smp::Publication::ITypeRegistry* registry);

    template<typename _BASE> struct _Field : public _BASE {
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry,
               ::Smp::Uuid typeUuid, ::Smp::String8 name,
               ::Smp::String8 description = "", ::Smp::IObject *parent = nullptr,
               ::Smp::ViewKind view = ::Smp::ViewKind::VK_All)
            : _Field(typeRegistry, typeUuid, name, description, parent, view,
                     ::partial::Holder{}) {}
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry, ::Smp::Uuid typeUuid,
               ::Smp::String8 name, ::Smp::String8 description, ::Smp::IObject *parent,
               ::Smp::ViewKind view, const ::partial::Holder &value) :
            _BASE(typeRegistry, typeUuid, name, description, parent, view),
            // Field empty
            empty{
                typeRegistry, // Type Registry
                ::partial::Uuid_Pair, //Type UUID
                "empty", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.empty // Value
            },
            // Field partial
            partial{
                typeRegistry, // Type Registry
                ::partial::Uuid_Pair, //Type UUID
                "partial", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.partial // Value
            },
            // Field complete
            complete{
                typeRegistry, // Type Registry
                ::partial::Uuid_Pair, //Type UUID
                "complete", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.complete // Value
            },
            // Field composite
            composite{
                typeRegistry, // Type Registry
                ::partial::Uuid_Composite, //Type UUID
                "composite", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.composite // Value
            }
        {
        }
        _Field(const _Field&) = delete;
        _Field& operator=(const _Field&) = delete;

        // copy operator from ::partial::Holder
        _Field & operator=(const ::partial::Holder &other) {
            this->empty = other.empty;
            this->partial = other.partial;
            this->complete = other.complete;
            this->composite = other.composite;
            return *this;
        }

        // implicit convertion to ::partial::Holder
        operator ::partial::Holder() const noexcept {
            return {empty, partial, complete, composite};
        }

        // Fields declaration
        typename _BASE::template Field<::partial::Pair> empty;
        typename _BASE::template Field<::partial::Pair> partial;
        typename _BASE::template Field<::partial::Pair> complete;
        typename _BASE::template Field<::partial::Composite> composite;
    };
};

/// Universally unique identifier of type Holder.
inline constexpr ::Smp::Uuid Uuid_Holder { 0x10000000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000009U };
} // namespace partial

#endif // PARTIAL_HOLDER_H_
