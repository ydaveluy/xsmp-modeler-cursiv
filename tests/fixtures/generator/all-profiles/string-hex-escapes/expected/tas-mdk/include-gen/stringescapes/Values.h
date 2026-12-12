// -----------------------------------------------------------------------------
// File Name    : Values.h
// -----------------------------------------------------------------------------
/// @file stringescapes/Values.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef STRINGESCAPES_VALUES_H_
#define STRINGESCAPES_VALUES_H_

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

namespace stringescapes
{
struct Values
{
    static constexpr ::Smp::String8 Hex{"\10142"};
    static constexpr ::Smp::String8 Concatenated{"\101" "42"};
    static constexpr ::Smp::String8 NulDigit{"\0007"};
    static constexpr ::Smp::String8 Backslash{"\\x4142"};
    static constexpr ::Smp::String8 EscapedThenHex{"\\\10142"};
    static constexpr ::Smp::String8 HighByte{"\351"};
    static constexpr ::Smp::String8 Unicode{"\u00e9"};
    static constexpr ::Smp::String8 Ascii{"abc"};
    static constexpr ::Smp::String8 Quotes{"\"quoted\" and \\"};

    static void _Register(::Smp::Publication::ITypeRegistry* registry);
};

/// Universally unique identifier of type Values.
constexpr ::Smp::Uuid Uuid_Values { 0x821a4904U, 0xdd34U, 0x4bc7U, 0xb4c1U, 0x54021a26df43U };

template<bool ...Opts>
struct _Values : public ::TasMdk::Types::StructureType<Opts...>
{
    // the equivalent raw_type
    using raw_type = ::stringescapes::Values;

    // constructor
    _Values(const std::string& name, const std::string& description,
            Smp::IObject *parent, Smp::ViewKind view,
            const Smp::Publication::ITypeRegistry *type_registry, Smp::Uuid typeUuid,
            const raw_type &default_value = raw_type{}) :
            ::TasMdk::Types::StructureType<Opts...>(name, description, parent, view, type_registry->GetType(typeUuid)) {
    }

    // copy operator
    _Values & operator=(const _Values &other)
    {
        return *this;
    }

    // copy operator from raw_type
    _Values & operator=(const raw_type &other)
    {
        return *this;
    }

    // convert to raw_type
    operator raw_type() const noexcept
    {
        return {};
    }
};
} // namespace stringescapes

#endif // STRINGESCAPES_VALUES_H_
