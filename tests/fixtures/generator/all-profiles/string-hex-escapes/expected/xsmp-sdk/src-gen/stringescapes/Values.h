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

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace stringescapes
{
struct Values {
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

    template<typename _BASE> struct _Field : public _BASE {
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry,
               ::Smp::Uuid typeUuid, ::Smp::String8 name,
               ::Smp::String8 description = "", ::Smp::IObject *parent = nullptr,
               ::Smp::ViewKind view = ::Smp::ViewKind::VK_All)
            : _Field(typeRegistry, typeUuid, name, description, parent, view,
                     ::stringescapes::Values{}) {}
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry, ::Smp::Uuid typeUuid,
               ::Smp::String8 name, ::Smp::String8 description, ::Smp::IObject *parent,
               ::Smp::ViewKind view, const ::stringescapes::Values &value) :
            _BASE(typeRegistry, typeUuid, name, description, parent, view)
        {
        }
        _Field(const _Field&) = delete;
        _Field& operator=(const _Field&) = delete;

        // copy operator from ::stringescapes::Values
        _Field & operator=(const ::stringescapes::Values &other) {
            return *this;
        }

        // implicit convertion to ::stringescapes::Values
        operator ::stringescapes::Values() const noexcept {
            return {};
        }
    };
};

/// Universally unique identifier of type Values.
inline constexpr ::Smp::Uuid Uuid_Values { 0x821a4904U, 0xdd34U, 0x4bc7U, 0xb4c1U, 0x54021a26df43U };
} // namespace stringescapes

#endif // STRINGESCAPES_VALUES_H_
