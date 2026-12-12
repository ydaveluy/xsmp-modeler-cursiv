// ---------------------------------------------------------------------------
// File Name    : TimeValueLimits.h
// ---------------------------------------------------------------------------
/// @file TimeValueLimits.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef TIMEVALUELIMITS_H_
#define TIMEVALUELIMITS_H_

// ----------------------------------------------------------------------------
// --------------------------------- Includes ---------------------------------
// ----------------------------------------------------------------------------
#include <Smp/ISimulator.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <Smp/Version.h>

// Entry points for static library
extern "C" {
    /// Initialise Package TimeValueLimits.
    /// @param simulator Simulator for registration of factories.
    /// @param typeRegistry Type Registry for registration of types.
    /// @return True if initialisation was successful, false otherwise.
    bool Initialise_TimeValueLimits(
        ::Smp::ISimulator* simulator,
        ::Smp::Publication::ITypeRegistry* typeRegistry);

    /// Finalise Package TimeValueLimits.
    /// @return True if finalisation was successful, false otherwise.
    #if ECSS_SMP_VERSION < 202503L
    bool Finalise_TimeValueLimits();
    #else
    bool Finalise_TimeValueLimits(::Smp::ISimulator *simulator);
    #endif
}

#endif // TIMEVALUELIMITS_H_
