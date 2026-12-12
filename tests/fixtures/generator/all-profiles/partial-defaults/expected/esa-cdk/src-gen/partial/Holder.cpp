// -----------------------------------------------------------------------------
// File Name    : Holder.cpp
// -----------------------------------------------------------------------------
/// @file partial/Holder.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <cstddef>
#include <partial/Holder.h>
#include <Smp/Publication/IStructureType.h>
#include <Smp/ViewKind.h>

namespace partial
{
void Holder::_Register(::Smp::Publication::ITypeRegistry* registry)
{
    auto *type = registry->AddStructureType(
        "Holder", // Name
        "", // Description
        ::partial::Uuid_Holder // UUID
    );

    // Register the Fields of the Class
    type->AddField(
        "empty", // Name
        "", // Description
        ::partial::Uuid_Pair, // Type UUID
        offsetof(Holder, empty), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
    type->AddField(
        "partial", // Name
        "", // Description
        ::partial::Uuid_Pair, // Type UUID
        offsetof(Holder, partial), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
    type->AddField(
        "complete", // Name
        "", // Description
        ::partial::Uuid_Pair, // Type UUID
        offsetof(Holder, complete), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
    type->AddField(
        "composite", // Name
        "", // Description
        ::partial::Uuid_Composite, // Type UUID
        offsetof(Holder, composite), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
}
} // namespace partial
