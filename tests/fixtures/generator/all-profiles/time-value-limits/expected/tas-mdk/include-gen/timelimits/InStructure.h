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
#include <TasMdk/Types/Structure.h>
#include <timelimits/Timestamp.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace timelimits
{
struct InStructure
{
    ::timelimits::Timestamp nested{ /* .value = */std::numeric_limits<::Smp::DateTime>::lowest()};

    InStructure() = default;
    ~InStructure() = default;
    InStructure(const InStructure&) = default;
    InStructure(InStructure&&) = default;
    InStructure(::timelimits::Timestamp nested):
    nested(nested) {}
    InStructure& operator=(const InStructure&) = default;

    static void _Register(::Smp::Publication::ITypeRegistry* registry);
};

/// Universally unique identifier of type InStructure.
constexpr ::Smp::Uuid Uuid_InStructure { 0xf5dec028U, 0x82b1U, 0x41deU, 0xbcf3U, 0x82771d76f7a5U };

template<bool ...Opts>
struct _InStructure : public ::TasMdk::Types::StructureType<Opts...>
{
    // the equivalent raw_type
    using raw_type = ::timelimits::InStructure;

    // constructor
    _InStructure(const std::string& name, const std::string& description,
            Smp::IObject *parent, Smp::ViewKind view,
            const Smp::Publication::ITypeRegistry *type_registry, Smp::Uuid typeUuid,
            const raw_type &default_value = raw_type{}) :
            ::TasMdk::Types::StructureType<Opts...>(name, description, parent, view, type_registry->GetType(typeUuid)),
            /// nested initialization
            nested{"nested", "", this, view, type_registry, ::timelimits::Uuid_Timestamp, default_value.nested} {
    }

    // copy operator
    _InStructure & operator=(const _InStructure &other)
    {
        nested = other.nested;
        return *this;
    }

    // copy operator from raw_type
    _InStructure & operator=(const raw_type &other)
    {
        nested = other.nested;
        return *this;
    }

    // convert to raw_type
    operator raw_type() const noexcept
    {
        return {nested};
    }
    typename ::TasMdk::StructureField<::timelimits::_Timestamp>::in<Opts...>::type nested;
};
} // namespace timelimits

#endif // TIMELIMITS_INSTRUCTURE_H_
