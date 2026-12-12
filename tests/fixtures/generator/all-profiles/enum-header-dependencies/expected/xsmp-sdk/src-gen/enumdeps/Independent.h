// -----------------------------------------------------------------------------
// File Name    : Independent.h
// -----------------------------------------------------------------------------
/// @file enumdeps/Independent.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef ENUMDEPS_INDEPENDENT_H_
#define ENUMDEPS_INDEPENDENT_H_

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

namespace enumdeps
{
enum class Independent: ::Smp::Int32 {
    First = 1,
    Next = 2
};

/// Universally unique identifier of type Independent.
inline constexpr ::Smp::Uuid Uuid_Independent { 0xa1200000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000003U };

void _Register_Independent(::Smp::Publication::ITypeRegistry* registry);

const std::map<Independent, std::string> Independent_name_map = {
    { Independent::First, "First" }, { Independent::Next, "Next" }
};

const std::map<Independent, std::string> Independent_descr_map = {
    { Independent::First, "" }, { Independent::Next, "" }
};
} // namespace enumdeps

#endif // ENUMDEPS_INDEPENDENT_H_
