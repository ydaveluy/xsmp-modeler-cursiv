// -----------------------------------------------------------------------------
// File Name    : Values.cpp
// -----------------------------------------------------------------------------
/// @file stringescapes/Values.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <cstddef>
#include <Smp/Publication/IStructureType.h>
#include <Smp/ViewKind.h>
#include <stringescapes/Values.h>

namespace stringescapes
{
constexpr ::Smp::String8 Values::Hex;

constexpr ::Smp::String8 Values::Concatenated;

constexpr ::Smp::String8 Values::NulDigit;

constexpr ::Smp::String8 Values::Backslash;

constexpr ::Smp::String8 Values::EscapedThenHex;

constexpr ::Smp::String8 Values::HighByte;

constexpr ::Smp::String8 Values::Unicode;

constexpr ::Smp::String8 Values::Ascii;

constexpr ::Smp::String8 Values::Quotes;

void Values::_Register(::Smp::Publication::ITypeRegistry* registry)
{
    registry->AddStructureType(
        "Values", // Name
        "", // Description
        ::stringescapes::Uuid_Values // UUID
    );
}
} // namespace stringescapes
