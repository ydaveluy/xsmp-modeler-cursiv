// -----------------------------------------------------------------------------
// File Name    : Single.h
// -----------------------------------------------------------------------------
/// @file partial/Single.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef PARTIAL_SINGLE_H_
#define PARTIAL_SINGLE_H_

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
struct Single
{
    ::Smp::Int32 value{3};

    Single() = default;
    ~Single() = default;
    Single(const Single&) = default;
    Single(Single&&) = default;
    Single(::Smp::Int32 value):
    value(value) {}
    Single& operator=(const Single&) = default;

    static void _Register(::Smp::Publication::ITypeRegistry* registry);
};

/// Universally unique identifier of type Single.
constexpr ::Smp::Uuid Uuid_Single { 0x10000000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000002U };

template<bool ...Opts>
struct _Single : public ::TasMdk::Types::StructureType<Opts...>
{
    // the equivalent raw_type
    using raw_type = ::partial::Single;

    // constructor
    _Single(const std::string& name, const std::string& description,
            Smp::IObject *parent, Smp::ViewKind view,
            const Smp::Publication::ITypeRegistry *type_registry, Smp::Uuid typeUuid,
            const raw_type &default_value = raw_type{}) :
            ::TasMdk::Types::StructureType<Opts...>(name, description, parent, view, type_registry->GetType(typeUuid)),
            /// value initialization
            value{"value", "", this, view, type_registry, ::Smp::Uuids::Uuid_Int32, default_value.value} {
    }

    // copy operator
    _Single & operator=(const _Single &other)
    {
        value = other.value;
        return *this;
    }

    // copy operator from raw_type
    _Single & operator=(const raw_type &other)
    {
        value = other.value;
        return *this;
    }

    // convert to raw_type
    operator raw_type() const noexcept
    {
        return {value};
    }
    typename ::TasMdk::SimpleField<::Smp::Int32>::in<Opts...>::type value;
};
} // namespace partial

#endif // PARTIAL_SINGLE_H_
