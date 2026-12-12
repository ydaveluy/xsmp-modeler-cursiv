// -----------------------------------------------------------------------------
// File Name    : Composite.cpp
// -----------------------------------------------------------------------------
/// @file partial/Composite.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <cstddef>
#include <partial/Composite.h>
#include <Smp/Publication/IStructureType.h>
#include <Smp/ViewKind.h>

namespace partial
{
constexpr ::Smp::Int32 Composite::DefaultCount;

void Composite::_Register(::Smp::Publication::ITypeRegistry* registry)
{
    auto *type = registry->AddStructureType(
        "Composite", // Name
        "", // Description
        ::partial::Uuid_Composite // UUID
    );

    // Register the Fields of the Class
    type->AddField(
        "first", // Name
        "", // Description
        ::Smp::Uuids::Uuid_Int32, // Type UUID
        offsetof(Composite, first), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
    type->AddField(
        "pair", // Name
        "", // Description
        ::partial::Uuid_Pair, // Type UUID
        offsetof(Composite, pair), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
    type->AddField(
        "vector", // Name
        "", // Description
        ::partial::Uuid_Vector, // Type UUID
        offsetof(Composite, vector), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
    type->AddField(
        "matrix", // Name
        "", // Description
        ::partial::Uuid_Matrix, // Type UUID
        offsetof(Composite, matrix), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
    type->AddField(
        "label", // Name
        "", // Description
        ::partial::Uuid_Label, // Type UUID
        offsetof(Composite, label), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
    type->AddField(
        "mode", // Name
        "", // Description
        ::partial::Uuid_Mode, // Type UUID
        offsetof(Composite, mode), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
    type->AddField(
        "count", // Name
        "", // Description
        ::Smp::Uuids::Uuid_Int32, // Type UUID
        offsetof(Composite, count), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
    type->AddField(
        "enabled", // Name
        "", // Description
        ::Smp::Uuids::Uuid_Bool, // Type UUID
        offsetof(Composite, enabled), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
}
} // namespace partial
