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
#include <TasMdk/Types/Structure.h>
#include <timelimits/Durations.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace timelimits
{
struct InArray
{
    ::timelimits::Durations values{{ std::numeric_limits<::Smp::Duration>::lowest(), 0L}};

    InArray() = default;
    ~InArray() = default;
    InArray(const InArray&) = default;
    InArray(InArray&&) = default;
    InArray(::timelimits::Durations values):
    values(values) {}
    InArray& operator=(const InArray&) = default;

    static void _Register(::Smp::Publication::ITypeRegistry* registry);
};

/// Universally unique identifier of type InArray.
constexpr ::Smp::Uuid Uuid_InArray { 0xf5dec028U, 0x82b1U, 0x41deU, 0xbcf3U, 0x82771d76f7a3U };

template<bool ...Opts>
struct _InArray : public ::TasMdk::Types::StructureType<Opts...>
{
    // the equivalent raw_type
    using raw_type = ::timelimits::InArray;

    // constructor
    _InArray(const std::string& name, const std::string& description,
            Smp::IObject *parent, Smp::ViewKind view,
            const Smp::Publication::ITypeRegistry *type_registry, Smp::Uuid typeUuid,
            const raw_type &default_value = raw_type{}) :
            ::TasMdk::Types::StructureType<Opts...>(name, description, parent, view, type_registry->GetType(typeUuid)),
            /// values initialization
            values{"values", "", this, view, type_registry, ::timelimits::Uuid_Durations, default_value.values} {
    }

    // copy operator
    _InArray & operator=(const _InArray &other)
    {
        values = other.values;
        return *this;
    }

    // copy operator from raw_type
    _InArray & operator=(const raw_type &other)
    {
        values = other.values;
        return *this;
    }

    // convert to raw_type
    operator raw_type() const noexcept
    {
        return {values};
    }
    typename ::TasMdk::ArrayField<::timelimits::_Durations>::in<Opts...>::type values;
};
} // namespace timelimits

#endif // TIMELIMITS_INARRAY_H_
