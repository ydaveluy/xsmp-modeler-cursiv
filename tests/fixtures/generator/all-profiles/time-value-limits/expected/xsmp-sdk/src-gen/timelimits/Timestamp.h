// -----------------------------------------------------------------------------
// File Name    : Timestamp.h
// -----------------------------------------------------------------------------
/// @file timelimits/Timestamp.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef TIMELIMITS_TIMESTAMP_H_
#define TIMELIMITS_TIMESTAMP_H_

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <Smp/PrimitiveTypes.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <Smp/ViewKind.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace timelimits
{
struct Timestamp {
    ::Smp::DateTime value;

    static void _Register(::Smp::Publication::ITypeRegistry* registry);

    template<typename _BASE> struct _Field : public _BASE {
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry,
               ::Smp::Uuid typeUuid, ::Smp::String8 name,
               ::Smp::String8 description = "", ::Smp::IObject *parent = nullptr,
               ::Smp::ViewKind view = ::Smp::ViewKind::VK_All)
            : _Field(typeRegistry, typeUuid, name, description, parent, view,
                     ::timelimits::Timestamp{}) {}
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry, ::Smp::Uuid typeUuid,
               ::Smp::String8 name, ::Smp::String8 description, ::Smp::IObject *parent,
               ::Smp::ViewKind view, const ::timelimits::Timestamp &value) :
            _BASE(typeRegistry, typeUuid, name, description, parent, view),
            // Field value
            value{
                typeRegistry, // Type Registry
                ::Smp::Uuids::Uuid_DateTime, //Type UUID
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

        // copy operator from ::timelimits::Timestamp
        _Field & operator=(const ::timelimits::Timestamp &other) {
            this->value = other.value;
            return *this;
        }

        // implicit convertion to ::timelimits::Timestamp
        operator ::timelimits::Timestamp() const noexcept {
            return {value};
        }

        // Fields declaration
        typename _BASE::template Field<::Smp::DateTime> value;
    };
};

/// Universally unique identifier of type Timestamp.
inline constexpr ::Smp::Uuid Uuid_Timestamp { 0xf5dec028U, 0x82b1U, 0x41deU, 0xbcf3U, 0x82771d76f7a4U };
} // namespace timelimits

#endif // TIMELIMITS_TIMESTAMP_H_
