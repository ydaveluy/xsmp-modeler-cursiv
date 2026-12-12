// ---------------------------------------------------------------------------
// File Name    : StringArguments.h
// ---------------------------------------------------------------------------
/// @file StringArguments.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef STRINGARGUMENTS_H_
#define STRINGARGUMENTS_H_

// ----------------------------------------------------------------------------
// --------------------------------- Includes ---------------------------------
// ----------------------------------------------------------------------------
#include <Smp/ISimulator.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <Smp/Version.h>

// Entry points for static library
extern "C" {
    /// Initialise Package StringArguments.
    /// @param simulator Simulator for registration of factories.
    /// @param typeRegistry Type Registry for registration of types.
    /// @return True if initialisation was successful, false otherwise.
    bool Initialise_StringArguments(
        ::Smp::ISimulator* simulator,
        ::Smp::Publication::ITypeRegistry* typeRegistry);

    /// Finalise Package StringArguments.
    /// @return True if finalisation was successful, false otherwise.
    #if ECSS_SMP_VERSION < 202503L
    bool Finalise_StringArguments();
    #else
    bool Finalise_StringArguments(::Smp::ISimulator *simulator);
    #endif
}

#endif // STRINGARGUMENTS_H_
