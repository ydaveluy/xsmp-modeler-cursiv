// -----------------------------------------------------------------------------
// File Name    : Values.h
// -----------------------------------------------------------------------------
/// @file bytes/Values.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef BYTES_VALUES_H_
#define BYTES_VALUES_H_

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <bytes/Buffer.h>
#include <Smp/PrimitiveTypes.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <Smp/ViewKind.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace bytes
{
struct Values
{
    static constexpr ::Smp::Char8 Low{static_cast<::Smp::Char8>(0)};
    static constexpr ::Smp::Char8 High{static_cast<::Smp::Char8>(255)};
    static constexpr ::Smp::Char8 Computed{static_cast<::Smp::Char8>(255 / 2)};
    static constexpr ::Smp::Char8 Unicode{'\377'};
    static constexpr ::Smp::Char8 Null{'\000'};
    static constexpr ::Smp::Char8 Tab{'\011'};
    static constexpr ::Smp::Char8 Quote{'\''};
    static constexpr ::Smp::Char8 Slash{'\\'};
    static constexpr ::Smp::Char8 Ascii{'A'};
    static constexpr ::Smp::Char8 Alias{High};
    ::bytes::Buffer buffer{{ static_cast<::Smp::Char8>(128), static_cast<::Smp::Char8>(255), static_cast<::Smp::Char8>(255 / 2), '\377'}};

    Values() = default;
    ~Values() = default;
    Values(const Values&) = default;
    Values(Values&&) = default;
    Values(::bytes::Buffer buffer):
    buffer(buffer) {}
    Values& operator=(const Values&) = default;

    static void _Register(::Smp::Publication::ITypeRegistry* registry);
};

/// Universally unique identifier of type Values.
constexpr ::Smp::Uuid Uuid_Values { 0x8e4cfaedU, 0xcb15U, 0x448dU, 0xb6d6U, 0xf06441c98299U };
} // namespace bytes

#endif // BYTES_VALUES_H_
