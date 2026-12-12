// -----------------------------------------------------------------------------
// File Name    : Constants.cpp
// -----------------------------------------------------------------------------
/// @file enumdeps/Constants.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <cstddef>
#include <enumdeps/Constants.h>
#include <Smp/Publication/IStructureType.h>
#include <Smp/ViewKind.h>

namespace enumdeps
{
constexpr ::Smp::Int32 Constants::Base;

void Constants::_Register(::Smp::Publication::ITypeRegistry* registry)
{
    registry->AddStructureType(
        "Constants", // Name
        "", // Description
        ::enumdeps::Uuid_Constants // UUID
    );
}
} // namespace enumdeps
