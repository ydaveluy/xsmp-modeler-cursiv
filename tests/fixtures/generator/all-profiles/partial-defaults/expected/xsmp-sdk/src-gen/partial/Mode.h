// -----------------------------------------------------------------------------
// File Name    : Mode.h
// -----------------------------------------------------------------------------
/// @file partial/Mode.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef PARTIAL_MODE_H_
#define PARTIAL_MODE_H_

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <map>
#include <Smp/PrimitiveTypes.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <string>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace partial
{
enum class Mode: ::Smp::Int32 {
    Off = 0,
    On = 1
};

/// Universally unique identifier of type Mode.
inline constexpr ::Smp::Uuid Uuid_Mode { 0x10000000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000007U };

void _Register_Mode(::Smp::Publication::ITypeRegistry* registry);

const std::map<Mode, std::string> Mode_name_map = {
    { Mode::Off, "Off" }, { Mode::On, "On" }
};

const std::map<Mode, std::string> Mode_descr_map = {
    { Mode::Off, "" }, { Mode::On, "" }
};
} // namespace partial

#endif // PARTIAL_MODE_H_
