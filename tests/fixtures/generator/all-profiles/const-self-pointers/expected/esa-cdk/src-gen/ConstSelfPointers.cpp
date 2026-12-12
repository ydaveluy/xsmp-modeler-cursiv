// -----------------------------------------------------------------------------
// File Name    : ConstSelfPointers.cpp
// -----------------------------------------------------------------------------
/// @file ConstSelfPointers.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <ConstSelfPointers.h>
#include <esa/ecss/smp/cdk/Factory.h>
#include <selfPointers/Probe.h>
#include <selfPointers/Value.h>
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
    /// Initialise Package ConstSelfPointers.
    /// @param simulator Simulator for registration of factories.
    /// @param typeRegistry Type Registry for registration of types.
    /// @return True if initialisation was successful, false otherwise.
    bool Initialise_ConstSelfPointers(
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

        // register Class Value
        ::selfPointers::Value::_Register(typeRegistry);

        // Register factory for Model Probe
        simulator->RegisterFactory(new ::esa::ecss::smp::cdk::Factory<::selfPointers::Probe>(
            "Probe", // Name
            "", // Description
            simulator, // Simulator
            ::selfPointers::Uuid_Probe // UUID
        ));

        return true;
    }
}

// ---------------------------------------------------------------------------------
// ---------------------------- Finalise Function ------------------------------
// ---------------------------------------------------------------------------------

extern "C"
{
#if ECSS_SMP_VERSION >= 202503L
    /// Finalise Package ConstSelfPointers.
    /// @param simulator Simulator to finalise.
    /// @return True if finalisation was successful, false otherwise.
    bool Finalise_ConstSelfPointers(::Smp::ISimulator* simulator) {
        // avoid double finalisation of that simulator
        if (::simulators.erase(simulator) == 0) {
            return true;
        }
        return true;
    }

    /// Get the revision of the SMP standard Package ConstSelfPointers was
    /// built against.
    /// @return The revision of the SMP standard.
    ::Smp::UInt64 GetSmpVersion_ConstSelfPointers() {
        return ECSS_SMP_VERSION;
    }
#else
    /// Finalise Package ConstSelfPointers.
    /// @return True if finalisation was successful, false otherwise.
    bool Finalise_ConstSelfPointers() {
        // avoid double finalisation
        if (::simulators.empty()) {
            return true;
        }
        ::simulators.clear();

        return true;
    }
#endif
}
