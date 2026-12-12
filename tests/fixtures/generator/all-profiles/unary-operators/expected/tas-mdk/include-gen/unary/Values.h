// -----------------------------------------------------------------------------
// File Name    : Values.h
// -----------------------------------------------------------------------------
/// @file unary/Values.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef UNARY_VALUES_H_
#define UNARY_VALUES_H_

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

namespace unary
{
struct Values
{
    static constexpr ::Smp::Int32 Base{7};
    static constexpr ::Smp::Int32 DoubleMinus{-(-1)};
    static constexpr ::Smp::Int32 TripleMinus{-(-(-1))};
    static constexpr ::Smp::Int32 Mixed{-(+1)};
    static constexpr ::Smp::Int32 Negative{-7};
    static constexpr ::Smp::Bool Negated{!false};
    static constexpr ::Smp::Int32 DoublePlus{+(+Base)};
    ::Smp::Int32 value{+(+1)};

    Values() = default;
    ~Values() = default;
    Values(const Values&) = default;
    Values(Values&&) = default;
    Values(::Smp::Int32 value):
    value(value) {}
    Values& operator=(const Values&) = default;

    static void _Register(::Smp::Publication::ITypeRegistry* registry);
};

/// Universally unique identifier of type Values.
constexpr ::Smp::Uuid Uuid_Values { 0xa1100000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000001U };

template<bool ...Opts>
struct _Values : public ::TasMdk::Types::StructureType<Opts...>
{
    // the equivalent raw_type
    using raw_type = ::unary::Values;

    // constructor
    _Values(const std::string& name, const std::string& description,
            Smp::IObject *parent, Smp::ViewKind view,
            const Smp::Publication::ITypeRegistry *type_registry, Smp::Uuid typeUuid,
            const raw_type &default_value = raw_type{}) :
            ::TasMdk::Types::StructureType<Opts...>(name, description, parent, view, type_registry->GetType(typeUuid)),
            /// value initialization
            value{"value", "", this, view, type_registry, ::Smp::Uuids::Uuid_Int32, default_value.value} {
    }

    // copy operator
    _Values & operator=(const _Values &other)
    {
        value = other.value;
        return *this;
    }

    // copy operator from raw_type
    _Values & operator=(const raw_type &other)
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
} // namespace unary

#endif // UNARY_VALUES_H_
