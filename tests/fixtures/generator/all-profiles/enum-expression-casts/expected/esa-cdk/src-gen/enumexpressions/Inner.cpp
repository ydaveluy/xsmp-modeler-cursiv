// -----------------------------------------------------------------------------
// File Name    : Inner.cpp
// -----------------------------------------------------------------------------
/// @file enumexpressions/Inner.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <cstddef>
#include <enumexpressions/Inner.h>
#include <Smp/Publication/IStructureType.h>
#include <Smp/ViewKind.h>

namespace enumexpressions
{
void Inner::_Register(::Smp::Publication::ITypeRegistry* registry)
{
    auto *type = registry->AddStructureType(
        "Inner", // Name
        "", // Description
        ::enumexpressions::Uuid_Inner // UUID
    );

    // Register the Fields of the Class
    type->AddField(
        "value", // Name
        "", // Description
        ::enumexpressions::Uuid_Mode, // Type UUID
        offsetof(Inner, value), // Field offset
        ::Smp::ViewKind::VK_All, // View Kind
        true, // State
        false, // Input
        false // Output
    );
}
} // namespace enumexpressions
