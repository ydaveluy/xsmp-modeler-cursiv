// ---------------------------------------------------------------------------
// File Name    : ConstSelfPointers.h
// ---------------------------------------------------------------------------
/// @file ConstSelfPointers.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef CONSTSELFPOINTERS_H_
#define CONSTSELFPOINTERS_H_

// ----------------------------------------------------------------------------
// --------------------------------- Includes ---------------------------------
// ----------------------------------------------------------------------------
#include <Smp/ISimulator.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <Smp/Version.h>

// Entry points for static library
extern "C" {
    /// Initialise Package ConstSelfPointers.
    /// @param simulator Simulator for registration of factories.
    /// @param typeRegistry Type Registry for registration of types.
    /// @return True if initialisation was successful, false otherwise.
    bool Initialise_ConstSelfPointers(
        ::Smp::ISimulator* simulator,
        ::Smp::Publication::ITypeRegistry* typeRegistry);

    /// Finalise Package ConstSelfPointers.
    /// @return True if finalisation was successful, false otherwise.
    #if ECSS_SMP_VERSION < 202503L
    bool Finalise_ConstSelfPointers();
    #else
    bool Finalise_ConstSelfPointers(::Smp::ISimulator *simulator);
    #endif
}

#endif // CONSTSELFPOINTERS_H_
