// -----------------------------------------------------------------------------
// File Name    : TimeValueLimits.cpp
// -----------------------------------------------------------------------------
/// @file TimeValueLimits.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <timelimits/Durations.h>
#include <timelimits/InArray.h>
#include <timelimits/InStructure.h>
#include <timelimits/RegularValues.h>
#include <timelimits/Timestamp.h>
#include <timelimits/Values.h>
#include <TimeValueLimits.h>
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
    /// Initialise Package TimeValueLimits.
    /// @param simulator Simulator for registration of factories.
    /// @param typeRegistry Type Registry for registration of types.
    /// @return True if initialisation was successful, false otherwise.
    bool Initialise_TimeValueLimits(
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

        // register Structure Values
        ::timelimits::Values::_Register(typeRegistry);
        // register Array Durations
        ::timelimits::_Register_Durations(typeRegistry);
        // register Structure Timestamp
        ::timelimits::Timestamp::_Register(typeRegistry);
        // register Structure RegularValues
        ::timelimits::RegularValues::_Register(typeRegistry);
        // register Structure InArray
        ::timelimits::InArray::_Register(typeRegistry);
        // register Structure InStructure
        ::timelimits::InStructure::_Register(typeRegistry);

        return true;
    }
}

// ---------------------------------------------------------------------------------
// ---------------------------- Finalise Function ------------------------------
// ---------------------------------------------------------------------------------

extern "C"
{
#if ECSS_SMP_VERSION >= 202503L
    /// Finalise Package TimeValueLimits.
    /// @param simulator Simulator to finalise.
    /// @return True if finalisation was successful, false otherwise.
    bool Finalise_TimeValueLimits(::Smp::ISimulator* simulator) {
        // avoid double finalisation of that simulator
        if (::simulators.erase(simulator) == 0) {
            return true;
        }
        return true;
    }

    /// Get the revision of the SMP standard Package TimeValueLimits was
    /// built against.
    /// @return The revision of the SMP standard.
    ::Smp::UInt64 GetSmpVersion_TimeValueLimits() {
        return ECSS_SMP_VERSION;
    }
#else
    /// Finalise Package TimeValueLimits.
    /// @return True if finalisation was successful, false otherwise.
    bool Finalise_TimeValueLimits() {
        // avoid double finalisation
        if (::simulators.empty()) {
            return true;
        }
        ::simulators.clear();

        return true;
    }
#endif
}
