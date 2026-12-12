// -----------------------------------------------------------------------------
// File Name    : Label.cpp
// -----------------------------------------------------------------------------
/// @file partial/Label.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <partial/Label.h>
#include <Smp/Publication/IType.h>

namespace partial
{
void _Register_Label(::Smp::Publication::ITypeRegistry* registry) {
    registry->AddStringType(
        "Label", // Name
        "", // Description
        ::partial::Uuid_Label, // UUID
        16 // Length
    );
}
} // namespace partial
