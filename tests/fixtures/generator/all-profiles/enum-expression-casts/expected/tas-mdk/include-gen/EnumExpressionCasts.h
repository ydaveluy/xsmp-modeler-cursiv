// ---------------------------------------------------------------------------
// File Name    : EnumExpressionCasts.h
// ---------------------------------------------------------------------------
/// @file EnumExpressionCasts.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef ENUMEXPRESSIONCASTS_H_
#define ENUMEXPRESSIONCASTS_H_

// ----------------------------------------------------------------------------
// --------------------------------- Includes ---------------------------------
// ----------------------------------------------------------------------------
#include <Smp/ISimulator.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <Smp/Version.h>

// Entry points for static library
extern "C" {
    /// Initialise Package EnumExpressionCasts.
    /// @param simulator Simulator for registration of factories.
    /// @param typeRegistry Type Registry for registration of types.
    /// @return True if initialisation was successful, false otherwise.
    bool Initialise_EnumExpressionCasts(
        ::Smp::ISimulator* simulator,
        ::Smp::Publication::ITypeRegistry* typeRegistry);

    /// Finalise Package EnumExpressionCasts.
    /// @return True if finalisation was successful, false otherwise.
    #if ECSS_SMP_VERSION < 202503L
    bool Finalise_EnumExpressionCasts();
    #else
    bool Finalise_EnumExpressionCasts(::Smp::ISimulator *simulator);
    #endif
}

#endif // ENUMEXPRESSIONCASTS_H_
