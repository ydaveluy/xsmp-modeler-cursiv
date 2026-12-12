// -----------------------------------------------------------------------------
// File Name    : InArray.h
// -----------------------------------------------------------------------------
/// @file timelimits/InArray.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef TIMELIMITS_INARRAY_H_
#define TIMELIMITS_INARRAY_H_

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <limits>
#include <Smp/Publication/ITypeRegistry.h>
#include <Smp/ViewKind.h>
#include <timelimits/Durations.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace timelimits
{
struct InArray {
    ::timelimits::Durations values{{ std::numeric_limits<::Smp::Duration>::lowest(), 0L}};

    static void _Register(::Smp::Publication::ITypeRegistry* registry);

    template<typename _BASE> struct _Field : public _BASE {
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry,
               ::Smp::Uuid typeUuid, ::Smp::String8 name,
               ::Smp::String8 description = "", ::Smp::IObject *parent = nullptr,
               ::Smp::ViewKind view = ::Smp::ViewKind::VK_All)
            : _Field(typeRegistry, typeUuid, name, description, parent, view,
                     ::timelimits::InArray{}) {}
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry, ::Smp::Uuid typeUuid,
               ::Smp::String8 name, ::Smp::String8 description, ::Smp::IObject *parent,
               ::Smp::ViewKind view, const ::timelimits::InArray &value) :
            _BASE(typeRegistry, typeUuid, name, description, parent, view),
            // Field values
            values{
                typeRegistry, // Type Registry
                ::timelimits::Uuid_Durations, //Type UUID
                "values", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.values // Value
            }
        {
        }
        _Field(const _Field&) = delete;
        _Field& operator=(const _Field&) = delete;

        // copy operator from ::timelimits::InArray
        _Field & operator=(const ::timelimits::InArray &other) {
            this->values = other.values;
            return *this;
        }

        // implicit convertion to ::timelimits::InArray
        operator ::timelimits::InArray() const noexcept {
            return {values};
        }

        // Fields declaration
        typename _BASE::template Field<::timelimits::Durations> values;
    };
};

/// Universally unique identifier of type InArray.
inline constexpr ::Smp::Uuid Uuid_InArray { 0xf5dec028U, 0x82b1U, 0x41deU, 0xbcf3U, 0x82771d76f7a3U };
} // namespace timelimits

#endif // TIMELIMITS_INARRAY_H_
