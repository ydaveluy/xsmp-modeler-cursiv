// -----------------------------------------------------------------------------
// File Name    : Plain.h
// -----------------------------------------------------------------------------
/// @file partial/Plain.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef PARTIAL_PLAIN_H_
#define PARTIAL_PLAIN_H_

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

namespace partial
{
struct Plain
{
    ::Smp::Int32 first;
    ::Smp::Int32 second;

    static void _Register(::Smp::Publication::ITypeRegistry* registry);
};

/// Universally unique identifier of type Plain.
constexpr ::Smp::Uuid Uuid_Plain { 0x10000000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000003U };

template<bool ...Opts>
struct _Plain : public ::TasMdk::Types::StructureType<Opts...>
{
    // the equivalent raw_type
    using raw_type = ::partial::Plain;

    // constructor
    _Plain(const std::string& name, const std::string& description,
            Smp::IObject *parent, Smp::ViewKind view,
            const Smp::Publication::ITypeRegistry *type_registry, Smp::Uuid typeUuid,
            const raw_type &default_value = raw_type{}) :
            ::TasMdk::Types::StructureType<Opts...>(name, description, parent, view, type_registry->GetType(typeUuid)),
            /// first initialization
            first{"first", "", this, view, type_registry, ::Smp::Uuids::Uuid_Int32, default_value.first},
            /// second initialization
            second{"second", "", this, view, type_registry, ::Smp::Uuids::Uuid_Int32, default_value.second} {
    }

    // copy operator
    _Plain & operator=(const _Plain &other)
    {
        first = other.first;
        second = other.second;
        return *this;
    }

    // copy operator from raw_type
    _Plain & operator=(const raw_type &other)
    {
        first = other.first;
        second = other.second;
        return *this;
    }

    // convert to raw_type
    operator raw_type() const noexcept
    {
        return {first, second};
    }
    typename ::TasMdk::SimpleField<::Smp::Int32>::in<Opts...>::type first;
    typename ::TasMdk::SimpleField<::Smp::Int32>::in<Opts...>::type second;
};
} // namespace partial

#endif // PARTIAL_PLAIN_H_
