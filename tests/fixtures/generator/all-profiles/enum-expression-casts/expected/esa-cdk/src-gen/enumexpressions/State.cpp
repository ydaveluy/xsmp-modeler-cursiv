// -----------------------------------------------------------------------------
// File Name    : State.cpp
// -----------------------------------------------------------------------------
/// @file enumexpressions/State.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <cstddef>
#include <enumexpressions/State.h>
#include <Smp/Publication/IStructureType.h>
#include <Smp/ViewKind.h>

namespace enumexpressions
{
constexpr ::Smp::Int32 State::Base;

constexpr ::enumexpressions::Mode State::Alias;

constexpr ::enumexpressions::Mode State::Calculated;

void State::_Register(::Smp::Publication::ITypeRegistry* registry)
{
    auto *type = registry->AddStructureType(
        "State", // Name
        "", // Description
        ::enumexpressions::Uuid_State // UUID
    );

    // Register the Fields of the Class
    type->AddField(
        "binary", // Name
        "", // Description
        ::enumexpressions::Uuid_Mode, // Type UUID
        offsetof(State, binary), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
    type->AddField(
        "unary", // Name
        "", // Description
        ::enumexpressions::Uuid_Mode, // Type UUID
        offsetof(State, unary), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
    type->AddField(
        "parenthesized", // Name
        "", // Description
        ::enumexpressions::Uuid_Mode, // Type UUID
        offsetof(State, parenthesized), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
    type->AddField(
        "numericReference", // Name
        "", // Description
        ::enumexpressions::Uuid_Mode, // Type UUID
        offsetof(State, numericReference), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
    type->AddField(
        "literal", // Name
        "", // Description
        ::enumexpressions::Uuid_Mode, // Type UUID
        offsetof(State, literal), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
    type->AddField(
        "enumReference", // Name
        "", // Description
        ::enumexpressions::Uuid_Mode, // Type UUID
        offsetof(State, enumReference), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
    type->AddField(
        "alias", // Name
        "", // Description
        ::enumexpressions::Uuid_Mode, // Type UUID
        offsetof(State, alias), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
    type->AddField(
        "array", // Name
        "", // Description
        ::enumexpressions::Uuid_Modes, // Type UUID
        offsetof(State, array), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
    type->AddField(
        "nested", // Name
        "", // Description
        ::enumexpressions::Uuid_Inner, // Type UUID
        offsetof(State, nested), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
    type->AddField(
        "pi", // Name
        "", // Description
        ::Smp::Uuids::Uuid_Float64, // Type UUID
        offsetof(State, pi), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
}
} // namespace enumexpressions
