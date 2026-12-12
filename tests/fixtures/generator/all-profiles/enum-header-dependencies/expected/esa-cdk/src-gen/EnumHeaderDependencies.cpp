// -----------------------------------------------------------------------------
// File Name    : EnumHeaderDependencies.cpp
// -----------------------------------------------------------------------------
/// @file EnumHeaderDependencies.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <enumdeps/Constants.h>
#include <enumdeps/Independent.h>
#include <enumdeps/Mode.h>
#include <EnumHeaderDependencies.h>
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
    /// Initialise Package EnumHeaderDependencies.
    /// @param simulator Simulator for registration of factories.
    /// @param typeRegistry Type Registry for registration of types.
    /// @return True if initialisation was successful, false otherwise.
    bool Initialise_EnumHeaderDependencies(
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

        // register Structure Constants
        ::enumdeps::Constants::_Register(typeRegistry);
        // register Enumeration Mode
        ::enumdeps::_Register_Mode(typeRegistry);
        // register Enumeration Independent
        ::enumdeps::_Register_Independent(typeRegistry);

        return true;
    }
}

// ---------------------------------------------------------------------------------
// ---------------------------- Finalise Function ------------------------------
// ---------------------------------------------------------------------------------

extern "C"
{
#if ECSS_SMP_VERSION >= 202503L
    /// Finalise Package EnumHeaderDependencies.
    /// @param simulator Simulator to finalise.
    /// @return True if finalisation was successful, false otherwise.
    bool Finalise_EnumHeaderDependencies(::Smp::ISimulator* simulator) {
        // avoid double finalisation of that simulator
        if (::simulators.erase(simulator) == 0) {
            return true;
        }
        return true;
    }

    /// Get the revision of the SMP standard Package EnumHeaderDependencies was
    /// built against.
    /// @return The revision of the SMP standard.
    ::Smp::UInt64 GetSmpVersion_EnumHeaderDependencies() {
        return ECSS_SMP_VERSION;
    }
#else
    /// Finalise Package EnumHeaderDependencies.
    /// @return True if finalisation was successful, false otherwise.
    bool Finalise_EnumHeaderDependencies() {
        // avoid double finalisation
        if (::simulators.empty()) {
            return true;
        }
        ::simulators.clear();

        return true;
    }
#endif
}
