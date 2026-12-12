// -----------------------------------------------------------------------------
// File Name    : Constants.h
// -----------------------------------------------------------------------------
/// @file enumdeps/Constants.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef ENUMDEPS_CONSTANTS_H_
#define ENUMDEPS_CONSTANTS_H_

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

namespace enumdeps
{
struct Constants
{
    static constexpr ::Smp::Int32 Base{7};

    static void _Register(::Smp::Publication::ITypeRegistry* registry);
};

/// Universally unique identifier of type Constants.
constexpr ::Smp::Uuid Uuid_Constants { 0xa1200000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000001U };

template<bool ...Opts>
struct _Constants : public ::TasMdk::Types::StructureType<Opts...>
{
    // the equivalent raw_type
    using raw_type = ::enumdeps::Constants;

    // constructor
    _Constants(const std::string& name, const std::string& description,
            Smp::IObject *parent, Smp::ViewKind view,
            const Smp::Publication::ITypeRegistry *type_registry, Smp::Uuid typeUuid,
            const raw_type &default_value = raw_type{}) :
            ::TasMdk::Types::StructureType<Opts...>(name, description, parent, view, type_registry->GetType(typeUuid)) {
    }

    // copy operator
    _Constants & operator=(const _Constants &other)
    {
        return *this;
    }

    // copy operator from raw_type
    _Constants & operator=(const raw_type &other)
    {
        return *this;
    }

    // convert to raw_type
    operator raw_type() const noexcept
    {
        return {};
    }
};
} // namespace enumdeps

#endif // ENUMDEPS_CONSTANTS_H_
