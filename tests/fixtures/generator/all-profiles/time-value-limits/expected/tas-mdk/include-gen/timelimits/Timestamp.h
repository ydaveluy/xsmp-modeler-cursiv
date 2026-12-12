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
#include <TasMdk/Types/Structure.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace timelimits
{
struct Timestamp
{
    ::Smp::DateTime value;

    static void _Register(::Smp::Publication::ITypeRegistry* registry);
};

/// Universally unique identifier of type Timestamp.
constexpr ::Smp::Uuid Uuid_Timestamp { 0xf5dec028U, 0x82b1U, 0x41deU, 0xbcf3U, 0x82771d76f7a4U };

template<bool ...Opts>
struct _Timestamp : public ::TasMdk::Types::StructureType<Opts...>
{
    // the equivalent raw_type
    using raw_type = ::timelimits::Timestamp;

    // constructor
    _Timestamp(const std::string& name, const std::string& description,
            Smp::IObject *parent, Smp::ViewKind view,
            const Smp::Publication::ITypeRegistry *type_registry, Smp::Uuid typeUuid,
            const raw_type &default_value = raw_type{}) :
            ::TasMdk::Types::StructureType<Opts...>(name, description, parent, view, type_registry->GetType(typeUuid)),
            /// value initialization
            value{"value", "", this, view, type_registry, ::Smp::Uuids::Uuid_DateTime, default_value.value} {
    }

    // copy operator
    _Timestamp & operator=(const _Timestamp &other)
    {
        value = other.value;
        return *this;
    }

    // copy operator from raw_type
    _Timestamp & operator=(const raw_type &other)
    {
        value = other.value;
        return *this;
    }

    // convert to raw_type
    operator raw_type() const noexcept
    {
        return {value};
    }
    typename ::TasMdk::SimpleField<::Smp::DateTime>::in<Opts...>::type value;
};
} // namespace timelimits

#endif // TIMELIMITS_TIMESTAMP_H_
