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
#include <TasMdk/Types/Structure.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace timelimits
{
struct RegularValues
{
    ::Smp::Duration duration{-9223372036854775807L};
    ::Smp::DateTime date{9223372036854775807L};
    ::Smp::String8 text{"-PT9223372036.854775808S"};

    RegularValues() = default;
    ~RegularValues() = default;
    RegularValues(const RegularValues&) = default;
    RegularValues(RegularValues&&) = default;
    RegularValues(::Smp::Duration duration, ::Smp::DateTime date = ::Smp::DateTime{9223372036854775807L}, ::Smp::String8 text = ::Smp::String8{"-PT9223372036.854775808S"}):
    duration(duration), date(date), text(text) {}
    RegularValues& operator=(const RegularValues&) = default;

    static void _Register(::Smp::Publication::ITypeRegistry* registry);
};

/// Universally unique identifier of type RegularValues.
constexpr ::Smp::Uuid Uuid_RegularValues { 0xf5dec028U, 0x82b1U, 0x41deU, 0xbcf3U, 0x82771d76f7a7U };

template<bool ...Opts>
struct _RegularValues : public ::TasMdk::Types::StructureType<Opts...>
{
    // the equivalent raw_type
    using raw_type = ::timelimits::RegularValues;

    // constructor
    _RegularValues(const std::string& name, const std::string& description,
            Smp::IObject *parent, Smp::ViewKind view,
            const Smp::Publication::ITypeRegistry *type_registry, Smp::Uuid typeUuid,
            const raw_type &default_value = raw_type{}) :
            ::TasMdk::Types::StructureType<Opts...>(name, description, parent, view, type_registry->GetType(typeUuid)),
            /// duration initialization
            duration{"duration", "", this, view, type_registry, ::Smp::Uuids::Uuid_Duration, default_value.duration},
            /// date initialization
            date{"date", "", this, view, type_registry, ::Smp::Uuids::Uuid_DateTime, default_value.date},
            /// text initialization
            text{"text", "", this, view, type_registry, ::Smp::Uuids::Uuid_String8, default_value.text} {
    }

    // copy operator
    _RegularValues & operator=(const _RegularValues &other)
    {
        duration = other.duration;
        date = other.date;
        text = other.text;
        return *this;
    }

    // copy operator from raw_type
    _RegularValues & operator=(const raw_type &other)
    {
        duration = other.duration;
        date = other.date;
        text = other.text;
        return *this;
    }

    // convert to raw_type
    operator raw_type() const noexcept
    {
        return {duration, date, text};
    }
    typename ::TasMdk::SimpleField<::Smp::Duration>::in<Opts...>::type duration;
    typename ::TasMdk::SimpleField<::Smp::DateTime>::in<Opts...>::type date;
    typename ::TasMdk::SimpleField<::Smp::String8>::in<Opts...>::type text;
};
} // namespace timelimits

#endif // TIMELIMITS_REGULARVALUES_H_
