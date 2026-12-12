// ---------------------------------------------------------------------------
// File Name    : StringHexEscapes.h
// ---------------------------------------------------------------------------
/// @file StringHexEscapes.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef STRINGHEXESCAPES_H_
#define STRINGHEXESCAPES_H_

// ----------------------------------------------------------------------------
// --------------------------------- Includes ---------------------------------
// ----------------------------------------------------------------------------
#include <Smp/ISimulator.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <Smp/Version.h>

// Entry points for static library
extern "C" {
    /// Initialise Package StringHexEscapes.
    /// @param simulator Simulator for registration of factories.
    /// @param typeRegistry Type Registry for registration of types.
    /// @return True if initialisation was successful, false otherwise.
    bool Initialise_StringHexEscapes(
        ::Smp::ISimulator* simulator,
        ::Smp::Publication::ITypeRegistry* typeRegistry);

    /// Finalise Package StringHexEscapes.
    /// @return True if finalisation was successful, false otherwise.
    #if ECSS_SMP_VERSION < 202503L
    bool Finalise_StringHexEscapes();
    #else
    bool Finalise_StringHexEscapes(::Smp::ISimulator *simulator);
    #endif
}

#endif // STRINGHEXESCAPES_H_
