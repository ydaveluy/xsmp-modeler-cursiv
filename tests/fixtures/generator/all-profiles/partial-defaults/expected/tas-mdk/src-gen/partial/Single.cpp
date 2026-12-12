// -----------------------------------------------------------------------------
// File Name    : Single.cpp
// -----------------------------------------------------------------------------
/// @file partial/Single.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <cstddef>
#include <partial/Single.h>
#include <Smp/Publication/IStructureType.h>
#include <Smp/ViewKind.h>

namespace partial
{
void Single::_Register(::Smp::Publication::ITypeRegistry* registry)
{
    auto *type = registry->AddStructureType(
        "Single", // Name
        "", // Description
        ::partial::Uuid_Single // UUID
    );

    // Register the Fields of the Class
    type->AddField(
        "value", // Name
        "", // Description
        ::Smp::Uuids::Uuid_Int32, // Type UUID
        offsetof(Single, value), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
}
} // namespace partial
