// -----------------------------------------------------------------------------
// File Name    : Inner.h
// -----------------------------------------------------------------------------
/// @file enumexpressions/Inner.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef ENUMEXPRESSIONS_INNER_H_
#define ENUMEXPRESSIONS_INNER_H_

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <enumexpressions/Mode.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <Smp/ViewKind.h>
#include <TasMdk/Types/Structure.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace enumexpressions
{
struct Inner
{
    ::enumexpressions::Mode value;

    static void _Register(::Smp::Publication::ITypeRegistry* registry);
};

/// Universally unique identifier of type Inner.
constexpr ::Smp::Uuid Uuid_Inner { 0x86000000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000003U };

template<bool ...Opts>
struct _Inner : public ::TasMdk::Types::StructureType<Opts...>
{
    // the equivalent raw_type
    using raw_type = ::enumexpressions::Inner;

    // constructor
    _Inner(const std::string& name, const std::string& description,
            Smp::IObject *parent, Smp::ViewKind view,
            const Smp::Publication::ITypeRegistry *type_registry, Smp::Uuid typeUuid,
            const raw_type &default_value = raw_type{}) :
            ::TasMdk::Types::StructureType<Opts...>(name, description, parent, view, type_registry->GetType(typeUuid)),
            /// value initialization
            value{"value", "", this, view, type_registry, ::enumexpressions::Uuid_Mode, default_value.value} {
    }

    // copy operator
    _Inner & operator=(const _Inner &other)
    {
        value = other.value;
        return *this;
    }

    // copy operator from raw_type
    _Inner & operator=(const raw_type &other)
    {
        value = other.value;
        return *this;
    }

    // convert to raw_type
    operator raw_type() const noexcept
    {
        return {value};
    }
    typename ::TasMdk::SimpleField<::enumexpressions::Mode>::in<Opts...>::type value;
};
} // namespace enumexpressions

#endif // ENUMEXPRESSIONS_INNER_H_
