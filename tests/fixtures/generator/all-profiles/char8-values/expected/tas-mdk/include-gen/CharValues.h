// ---------------------------------------------------------------------------
// File Name    : CharValues.h
// ---------------------------------------------------------------------------
/// @file CharValues.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef CHARVALUES_H_
#define CHARVALUES_H_

// ----------------------------------------------------------------------------
// --------------------------------- Includes ---------------------------------
// ----------------------------------------------------------------------------
#include <Smp/ISimulator.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <Smp/Version.h>

// Entry points for static library
extern "C" {
    /// Initialise Package CharValues.
    /// @param simulator Simulator for registration of factories.
    /// @param typeRegistry Type Registry for registration of types.
    /// @return True if initialisation was successful, false otherwise.
    bool Initialise_CharValues(
        ::Smp::ISimulator* simulator,
        ::Smp::Publication::ITypeRegistry* typeRegistry);

    /// Finalise Package CharValues.
    /// @return True if finalisation was successful, false otherwise.
    #if ECSS_SMP_VERSION < 202503L
    bool Finalise_CharValues();
    #else
    bool Finalise_CharValues(::Smp::ISimulator *simulator);
    #endif
}

#endif // CHARVALUES_H_
