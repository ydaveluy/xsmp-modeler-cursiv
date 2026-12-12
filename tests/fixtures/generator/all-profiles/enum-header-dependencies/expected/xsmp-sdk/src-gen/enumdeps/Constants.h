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

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace enumdeps
{
struct Constants {
    static constexpr ::Smp::Int32 Base{7};

    static void _Register(::Smp::Publication::ITypeRegistry* registry);

    template<typename _BASE> struct _Field : public _BASE {
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry,
               ::Smp::Uuid typeUuid, ::Smp::String8 name,
               ::Smp::String8 description = "", ::Smp::IObject *parent = nullptr,
               ::Smp::ViewKind view = ::Smp::ViewKind::VK_All)
            : _Field(typeRegistry, typeUuid, name, description, parent, view,
                     ::enumdeps::Constants{}) {}
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry, ::Smp::Uuid typeUuid,
               ::Smp::String8 name, ::Smp::String8 description, ::Smp::IObject *parent,
               ::Smp::ViewKind view, const ::enumdeps::Constants &value) :
            _BASE(typeRegistry, typeUuid, name, description, parent, view)
        {
        }
        _Field(const _Field&) = delete;
        _Field& operator=(const _Field&) = delete;

        // copy operator from ::enumdeps::Constants
        _Field & operator=(const ::enumdeps::Constants &other) {
            return *this;
        }

        // implicit convertion to ::enumdeps::Constants
        operator ::enumdeps::Constants() const noexcept {
            return {};
        }
    };
};

/// Universally unique identifier of type Constants.
inline constexpr ::Smp::Uuid Uuid_Constants { 0xa1200000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000001U };
} // namespace enumdeps

#endif // ENUMDEPS_CONSTANTS_H_
