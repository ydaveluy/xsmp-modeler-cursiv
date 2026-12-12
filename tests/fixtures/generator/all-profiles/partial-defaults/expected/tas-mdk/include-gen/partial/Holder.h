// -----------------------------------------------------------------------------
// File Name    : Holder.h
// -----------------------------------------------------------------------------
/// @file partial/Holder.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef PARTIAL_HOLDER_H_
#define PARTIAL_HOLDER_H_

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <partial/Composite.h>
#include <partial/Pair.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <Smp/ViewKind.h>
#include <TasMdk/Types/Structure.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace partial
{
struct Holder
{
    ::partial::Pair empty{ };
    ::partial::Pair partial{ 7};
    ::partial::Pair complete{ 7, 8, 9};
    ::partial::Composite composite{ 42};

    Holder() = default;
    ~Holder() = default;
    Holder(const Holder&) = default;
    Holder(Holder&&) = default;
    Holder(::partial::Pair empty, ::partial::Pair partial = ::partial::Pair{ 7}, ::partial::Pair complete = ::partial::Pair{ 7, 8, 9}, ::partial::Composite composite = ::partial::Composite{ 42}):
    empty(empty), partial(partial), complete(complete), composite(composite) {}
    Holder& operator=(const Holder&) = default;

    static void _Register(::Smp::Publication::ITypeRegistry* registry);
};

/// Universally unique identifier of type Holder.
constexpr ::Smp::Uuid Uuid_Holder { 0x10000000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000009U };

template<bool ...Opts>
struct _Holder : public ::TasMdk::Types::StructureType<Opts...>
{
    // the equivalent raw_type
    using raw_type = ::partial::Holder;

    // constructor
    _Holder(const std::string& name, const std::string& description,
            Smp::IObject *parent, Smp::ViewKind view,
            const Smp::Publication::ITypeRegistry *type_registry, Smp::Uuid typeUuid,
            const raw_type &default_value = raw_type{}) :
            ::TasMdk::Types::StructureType<Opts...>(name, description, parent, view, type_registry->GetType(typeUuid)),
            /// empty initialization
            empty{"empty", "", this, view, type_registry, ::partial::Uuid_Pair, default_value.empty},
            /// partial initialization
            partial{"partial", "", this, view, type_registry, ::partial::Uuid_Pair, default_value.partial},
            /// complete initialization
            complete{"complete", "", this, view, type_registry, ::partial::Uuid_Pair, default_value.complete},
            /// composite initialization
            composite{"composite", "", this, view, type_registry, ::partial::Uuid_Composite, default_value.composite} {
    }

    // copy operator
    _Holder & operator=(const _Holder &other)
    {
        empty = other.empty;
        partial = other.partial;
        complete = other.complete;
        composite = other.composite;
        return *this;
    }

    // copy operator from raw_type
    _Holder & operator=(const raw_type &other)
    {
        empty = other.empty;
        partial = other.partial;
        complete = other.complete;
        composite = other.composite;
        return *this;
    }

    // convert to raw_type
    operator raw_type() const noexcept
    {
        return {empty, partial, complete, composite};
    }
    typename ::TasMdk::StructureField<::partial::_Pair>::in<Opts...>::type empty;
    typename ::TasMdk::StructureField<::partial::_Pair>::in<Opts...>::type partial;
    typename ::TasMdk::StructureField<::partial::_Pair>::in<Opts...>::type complete;
    typename ::TasMdk::StructureField<::partial::_Composite>::in<Opts...>::type composite;
};
} // namespace partial

#endif // PARTIAL_HOLDER_H_
