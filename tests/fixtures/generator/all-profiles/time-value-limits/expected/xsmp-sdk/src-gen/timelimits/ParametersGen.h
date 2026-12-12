// -----------------------------------------------------------------------------
// File Name    : ParametersGen.h
// -----------------------------------------------------------------------------
/// @file timelimits/ParametersGen.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef TIMELIMITS_PARAMETERSGEN_H_
#define TIMELIMITS_PARAMETERSGEN_H_

// ----------------------------------------------------------------------------
// --------------------------- Forward Declarations ---------------------------
// ----------------------------------------------------------------------------

namespace timelimits
{
class Parameters;
} // namespace timelimits

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <limits>
#include <Smp/PrimitiveTypes.h>
#include <Smp/Uuid.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace timelimits
{
class ParametersGen {
public:
    virtual ~ParametersGen() = default;
    virtual void operation(::Smp::Duration duration = std::numeric_limits<::Smp::Duration>::lowest(), ::Smp::DateTime date = std::numeric_limits<::Smp::DateTime>::lowest())=0;
};

/// Universally unique identifier of type Parameters.
inline constexpr ::Smp::Uuid Uuid_Parameters { 0xf5dec028U, 0x82b1U, 0x41deU, 0xbcf3U, 0x82771d76f7a6U };
} // namespace timelimits

#endif // TIMELIMITS_PARAMETERSGEN_H_
