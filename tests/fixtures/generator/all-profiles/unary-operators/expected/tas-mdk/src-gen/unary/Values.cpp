// -----------------------------------------------------------------------------
// File Name    : Values.cpp
// -----------------------------------------------------------------------------
/// @file unary/Values.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <cstddef>
#include <Smp/Publication/IStructureType.h>
#include <Smp/ViewKind.h>
#include <unary/Values.h>

namespace unary
{
constexpr ::Smp::Int32 Values::Base;

constexpr ::Smp::Int32 Values::DoubleMinus;

constexpr ::Smp::Int32 Values::TripleMinus;

constexpr ::Smp::Int32 Values::DoublePlus;

constexpr ::Smp::Int32 Values::Mixed;

constexpr ::Smp::Int32 Values::Negative;

constexpr ::Smp::Bool Values::Negated;

void Values::_Register(::Smp::Publication::ITypeRegistry* registry)
{
    auto *type = registry->AddStructureType(
        "Values", // Name
        "", // Description
        ::unary::Uuid_Values // UUID
    );

    // Register the Fields of the Class
    type->AddField(
        "value", // Name
        "", // Description
        ::Smp::Uuids::Uuid_Int32, // Type UUID
        offsetof(Values, value), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
}
} // namespace unary
