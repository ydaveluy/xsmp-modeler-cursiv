// -----------------------------------------------------------------------------
// File Name    : Values.h
// -----------------------------------------------------------------------------
/// @file timelimits/Values.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef TIMELIMITS_VALUES_H_
#define TIMELIMITS_VALUES_H_

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <limits>
#include <Smp/PrimitiveTypes.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <Smp/ViewKind.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace timelimits
{
struct Values {
    static constexpr ::Smp::Duration MinimumDuration{std::numeric_limits<::Smp::Duration>::lowest()};
    static constexpr ::Smp::Duration AdjacentDuration{-9223372036854775807L};
    static constexpr ::Smp::Duration MaximumDuration{9223372036854775807L};
    static constexpr ::Smp::Duration Zero{0L};
    static constexpr ::Smp::DateTime MinimumDate{std::numeric_limits<::Smp::DateTime>::lowest()};
    static constexpr ::Smp::DateTime AdjacentDate{-9223372036854775807L};
    static constexpr ::Smp::DateTime MaximumDate{9223372036854775807L};
    ::Smp::Duration duration{std::numeric_limits<::Smp::Duration>::lowest()};
    ::Smp::DateTime date{std::numeric_limits<::Smp::DateTime>::lowest()};

    static void _Register(::Smp::Publication::ITypeRegistry* registry);

    template<typename _BASE> struct _Field : public _BASE {
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry,
               ::Smp::Uuid typeUuid, ::Smp::String8 name,
               ::Smp::String8 description = "", ::Smp::IObject *parent = nullptr,
               ::Smp::ViewKind view = ::Smp::ViewKind::VK_All)
            : _Field(typeRegistry, typeUuid, name, description, parent, view,
                     ::timelimits::Values{}) {}
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry, ::Smp::Uuid typeUuid,
               ::Smp::String8 name, ::Smp::String8 description, ::Smp::IObject *parent,
               ::Smp::ViewKind view, const ::timelimits::Values &value) :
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
            }
        {
        }
        _Field(const _Field&) = delete;
        _Field& operator=(const _Field&) = delete;

        // copy operator from ::timelimits::Values
        _Field & operator=(const ::timelimits::Values &other) {
            this->duration = other.duration;
            this->date = other.date;
            return *this;
        }

        // implicit convertion to ::timelimits::Values
        operator ::timelimits::Values() const noexcept {
            return {duration, date};
        }

        // Fields declaration
        typename _BASE::template Field<::Smp::Duration> duration;
        typename _BASE::template Field<::Smp::DateTime> date;
    };
};

/// Universally unique identifier of type Values.
inline constexpr ::Smp::Uuid Uuid_Values { 0xf5dec028U, 0x82b1U, 0x41deU, 0xbcf3U, 0x82771d76f7a1U };
} // namespace timelimits

#endif // TIMELIMITS_VALUES_H_
