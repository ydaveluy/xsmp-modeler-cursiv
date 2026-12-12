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
void Values::_Register(::Smp::Publication::ITypeRegistry* registry)
{
    registry->AddStructureType(
        "Values", // Name
        "", // Description
        ::stringescapes::Uuid_Values // UUID
    );
}
} // namespace stringescapes
