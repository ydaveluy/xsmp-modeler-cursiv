// -----------------------------------------------------------------------------
// File Name    : Value.cpp
// -----------------------------------------------------------------------------
/// @file selfPointers/Value.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <cstddef>
#include <selfPointers/Value.h>
#include <Smp/Publication/IClassType.h>

namespace selfPointers
{
void Value::_Register(::Smp::Publication::ITypeRegistry* registry)
{
    registry->AddClassType(
        "Value", // Name
        "", // Description
        ::selfPointers::Uuid_Value, // UUID
        ::Smp::Uuids::Uuid_Void // Base Class UUID
    );
}
} // namespace selfPointers
