// -----------------------------------------------------------------------------
// File Name    : Mode.h
// -----------------------------------------------------------------------------
/// @file enumexpressions/Mode.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef ENUMEXPRESSIONS_MODE_H_
#define ENUMEXPRESSIONS_MODE_H_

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

namespace enumexpressions
{
enum class Mode: ::Smp::Int32 {
    Negative = -1,
    Zero = 0,
    One = 1,
    Two = 2
};

/// Universally unique identifier of type Mode.
inline constexpr ::Smp::Uuid Uuid_Mode { 0x86000000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000001U };

void _Register_Mode(::Smp::Publication::ITypeRegistry* registry);

const std::map<Mode, std::string> Mode_name_map = {
    { Mode::Negative, "Negative" }, { Mode::Zero, "Zero" }, { Mode::One, "One" }, { Mode::Two, "Two" }
};

const std::map<Mode, std::string> Mode_descr_map = {
    { Mode::Negative, "" }, { Mode::Zero, "" }, { Mode::One, "" }, { Mode::Two, "" }
};
} // namespace enumexpressions

#endif // ENUMEXPRESSIONS_MODE_H_
