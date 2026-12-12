// -----------------------------------------------------------------------------
// File Name    : InStructure.h
// -----------------------------------------------------------------------------
/// @file timelimits/InStructure.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef TIMELIMITS_INSTRUCTURE_H_
#define TIMELIMITS_INSTRUCTURE_H_

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <limits>
#include <Smp/Publication/ITypeRegistry.h>
#include <Smp/ViewKind.h>
#include <timelimits/Timestamp.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace timelimits
{
struct InStructure {
    ::timelimits::Timestamp nested{ /* .value = */std::numeric_limits<::Smp::DateTime>::lowest()};

    static void _Register(::Smp::Publication::ITypeRegistry* registry);

    template<typename _BASE> struct _Field : public _BASE {
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry,
               ::Smp::Uuid typeUuid, ::Smp::String8 name,
               ::Smp::String8 description = "", ::Smp::IObject *parent = nullptr,
               ::Smp::ViewKind view = ::Smp::ViewKind::VK_All)
            : _Field(typeRegistry, typeUuid, name, description, parent, view,
                     ::timelimits::InStructure{}) {}
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry, ::Smp::Uuid typeUuid,
               ::Smp::String8 name, ::Smp::String8 description, ::Smp::IObject *parent,
               ::Smp::ViewKind view, const ::timelimits::InStructure &value) :
            _BASE(typeRegistry, typeUuid, name, description, parent, view),
            // Field nested
            nested{
                typeRegistry, // Type Registry
                ::timelimits::Uuid_Timestamp, //Type UUID
                "nested", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.nested // Value
            }
        {
        }
        _Field(const _Field&) = delete;
        _Field& operator=(const _Field&) = delete;

        // copy operator from ::timelimits::InStructure
        _Field & operator=(const ::timelimits::InStructure &other) {
            this->nested = other.nested;
            return *this;
        }

        // implicit convertion to ::timelimits::InStructure
        operator ::timelimits::InStructure() const noexcept {
            return {nested};
        }

        // Fields declaration
        typename _BASE::template Field<::timelimits::Timestamp> nested;
    };
};

/// Universally unique identifier of type InStructure.
inline constexpr ::Smp::Uuid Uuid_InStructure { 0xf5dec028U, 0x82b1U, 0x41deU, 0xbcf3U, 0x82771d76f7a5U };
} // namespace timelimits

#endif // TIMELIMITS_INSTRUCTURE_H_
