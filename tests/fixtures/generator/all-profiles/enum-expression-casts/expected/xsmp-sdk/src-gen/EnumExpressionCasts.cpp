// -----------------------------------------------------------------------------
// File Name    : EnumExpressionCasts.cpp
// -----------------------------------------------------------------------------
/// @file EnumExpressionCasts.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <EnumExpressionCasts.h>
#include <enumexpressions/Inner.h>
#include <enumexpressions/Mode.h>
#include <enumexpressions/Modes.h>
#include <enumexpressions/State.h>
#include <unordered_set>

// -----------------------------------------------------------------------------
// ----------------------------- Global variables ------------------------------
// -----------------------------------------------------------------------------

namespace {
/// Simulators set.
std::unordered_set<::Smp::ISimulator*> simulators { };
} // namespace

// -----------------------------------------------------------------------------
// --------------------------- Initialise Function -----------------------------
// -----------------------------------------------------------------------------

extern "C"
{
    /// Initialise Package EnumExpressionCasts.
    /// @param simulator Simulator for registration of factories.
    /// @param typeRegistry Type Registry for registration of types.
    /// @return True if initialisation was successful, false otherwise.
    bool Initialise_EnumExpressionCasts(
            ::Smp::ISimulator* simulator,
            ::Smp::Publication::ITypeRegistry* typeRegistry) {
        // check simulator validity
        if (!simulator) {
            return false;
        }
        // avoid double initialisation
        if (!::simulators.emplace(simulator).second) {
            return true;
        }

        // register Enumeration Mode
        ::enumexpressions::_Register_Mode(typeRegistry);
        // register Array Modes
        ::enumexpressions::_Register_Modes(typeRegistry);
        // register Structure Inner
        ::enumexpressions::Inner::_Register(typeRegistry);
        // register Structure State
        ::enumexpressions::State::_Register(typeRegistry);

        return true;
    }
}

// ---------------------------------------------------------------------------------
// ---------------------------- Finalise Function ------------------------------
// ---------------------------------------------------------------------------------

extern "C"
{
#if ECSS_SMP_VERSION >= 202503L
    /// Finalise Package EnumExpressionCasts.
    /// @param simulator Simulator to finalise.
    /// @return True if finalisation was successful, false otherwise.
    bool Finalise_EnumExpressionCasts(::Smp::ISimulator* simulator) {
        // avoid double finalisation of that simulator
        if (::simulators.erase(simulator) == 0) {
            return true;
        }
        return true;
    }

    /// Get the revision of the SMP standard Package EnumExpressionCasts was
    /// built against.
    /// @return The revision of the SMP standard.
    ::Smp::UInt64 GetSmpVersion_EnumExpressionCasts() {
        return ECSS_SMP_VERSION;
    }
#else
    /// Finalise Package EnumExpressionCasts.
    /// @return True if finalisation was successful, false otherwise.
    bool Finalise_EnumExpressionCasts() {
        // avoid double finalisation
        if (::simulators.empty()) {
            return true;
        }
        ::simulators.clear();

        return true;
    }
#endif
}
