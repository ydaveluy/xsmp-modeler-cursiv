// -----------------------------------------------------------------------------
// File Name    : RegularValues.h
// -----------------------------------------------------------------------------
/// @file timelimits/RegularValues.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef TIMELIMITS_REGULARVALUES_H_
#define TIMELIMITS_REGULARVALUES_H_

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
struct RegularValues {
    ::Smp::Duration duration{-9223372036854775807L};
    ::Smp::DateTime date{9223372036854775807L};
    ::Smp::String8 text{"-PT9223372036.854775808S"};

    static void _Register(::Smp::Publication::ITypeRegistry* registry);

    template<typename _BASE> struct _Field : public _BASE {
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry,
               ::Smp::Uuid typeUuid, ::Smp::String8 name,
               ::Smp::String8 description = "", ::Smp::IObject *parent = nullptr,
               ::Smp::ViewKind view = ::Smp::ViewKind::VK_All)
            : _Field(typeRegistry, typeUuid, name, description, parent, view,
                     ::timelimits::RegularValues{}) {}
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry, ::Smp::Uuid typeUuid,
               ::Smp::String8 name, ::Smp::String8 description, ::Smp::IObject *parent,
               ::Smp::ViewKind view, const ::timelimits::RegularValues &value) :
            _BASE(typeRegistry, typeUuid, name, description, parent, view),
            // Field duration
            duration{
                typeRegistry, // Type Registry
                ::Smp::Uuids::Uuid_Duration, //Type UUID
                "duration", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.duration // Value
            },
            // Field date
            date{
                typeRegistry, // Type Registry
                ::Smp::Uuids::Uuid_DateTime, //Type UUID
                "date", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.date // Value
            },
            // Field text
            text{
                typeRegistry, // Type Registry
                ::Smp::Uuids::Uuid_String8, //Type UUID
                "text", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.text // Value
            }
        {
        }
        _Field(const _Field&) = delete;
        _Field& operator=(const _Field&) = delete;

        // copy operator from ::timelimits::RegularValues
        _Field & operator=(const ::timelimits::RegularValues &other) {
            this->duration = other.duration;
            this->date = other.date;
            this->text = other.text;
            return *this;
        }

        // implicit convertion to ::timelimits::RegularValues
        operator ::timelimits::RegularValues() const noexcept {
            return {duration, date, text};
        }

        // Fields declaration
        typename _BASE::template Field<::Smp::Duration> duration;
        typename _BASE::template Field<::Smp::DateTime> date;
        typename _BASE::template Field<::Smp::String8> text;
    };
};

/// Universally unique identifier of type RegularValues.
inline constexpr ::Smp::Uuid Uuid_RegularValues { 0xf5dec028U, 0x82b1U, 0x41deU, 0xbcf3U, 0x82771d76f7a7U };
} // namespace timelimits

#endif // TIMELIMITS_REGULARVALUES_H_
