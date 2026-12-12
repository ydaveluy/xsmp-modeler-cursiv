// -----------------------------------------------------------------------------
// File Name    : Pair.h
// -----------------------------------------------------------------------------
/// @file partial/Pair.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef PARTIAL_PAIR_H_
#define PARTIAL_PAIR_H_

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
struct Pair
{
    ::Smp::Int32 first{1};
    ::Smp::Int32 second{2};
    ::Smp::Int32 third;

    Pair() = default;
    ~Pair() = default;
    Pair(const Pair&) = default;
    Pair(Pair&&) = default;
    Pair(::Smp::Int32 first, ::Smp::Int32 second = ::Smp::Int32{2}, ::Smp::Int32 third = ::Smp::Int32{}):
    first(first), second(second), third(third) {}
    Pair& operator=(const Pair&) = default;

    static void _Register(::Smp::Publication::ITypeRegistry* registry);
};

/// Universally unique identifier of type Pair.
constexpr ::Smp::Uuid Uuid_Pair { 0x10000000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000001U };

template<bool ...Opts>
struct _Pair : public ::TasMdk::Types::StructureType<Opts...>
{
    // the equivalent raw_type
    using raw_type = ::partial::Pair;

    // constructor
    _Pair(const std::string& name, const std::string& description,
            Smp::IObject *parent, Smp::ViewKind view,
            const Smp::Publication::ITypeRegistry *type_registry, Smp::Uuid typeUuid,
            const raw_type &default_value = raw_type{}) :
            ::TasMdk::Types::StructureType<Opts...>(name, description, parent, view, type_registry->GetType(typeUuid)),
            /// first initialization
            first{"first", "", this, view, type_registry, ::Smp::Uuids::Uuid_Int32, default_value.first},
            /// second initialization
            second{"second", "", this, view, type_registry, ::Smp::Uuids::Uuid_Int32, default_value.second},
            /// third initialization
            third{"third", "", this, view, type_registry, ::Smp::Uuids::Uuid_Int32, default_value.third} {
    }

    // copy operator
    _Pair & operator=(const _Pair &other)
    {
        first = other.first;
        second = other.second;
        third = other.third;
        return *this;
    }

    // copy operator from raw_type
    _Pair & operator=(const raw_type &other)
    {
        first = other.first;
        second = other.second;
        third = other.third;
        return *this;
    }

    // convert to raw_type
    operator raw_type() const noexcept
    {
        return {first, second, third};
    }
    typename ::TasMdk::SimpleField<::Smp::Int32>::in<Opts...>::type first;
    typename ::TasMdk::SimpleField<::Smp::Int32>::in<Opts...>::type second;
    typename ::TasMdk::SimpleField<::Smp::Int32>::in<Opts...>::type third;
};
} // namespace partial

#endif // PARTIAL_PAIR_H_
