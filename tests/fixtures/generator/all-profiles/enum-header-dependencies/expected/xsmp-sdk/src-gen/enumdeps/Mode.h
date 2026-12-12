// -----------------------------------------------------------------------------
// File Name    : Mode.h
// -----------------------------------------------------------------------------
/// @file enumdeps/Mode.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef ENUMDEPS_MODE_H_
#define ENUMDEPS_MODE_H_

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <enumdeps/Constants.h>
#include <map>
#include <Smp/PrimitiveTypes.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <string>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace enumdeps
{
enum class Mode: ::Smp::Int32 {
    First = ::enumdeps::Constants::Base,
    Next = ::enumdeps::Constants::Base + 1
};

/// Universally unique identifier of type Mode.
inline constexpr ::Smp::Uuid Uuid_Mode { 0xa1200000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000002U };

void _Register_Mode(::Smp::Publication::ITypeRegistry* registry);

const std::map<Mode, std::string> Mode_name_map = {
    { Mode::First, "First" }, { Mode::Next, "Next" }
};

const std::map<Mode, std::string> Mode_descr_map = {
    { Mode::First, "" }, { Mode::Next, "" }
};
} // namespace enumdeps

#endif // ENUMDEPS_MODE_H_
