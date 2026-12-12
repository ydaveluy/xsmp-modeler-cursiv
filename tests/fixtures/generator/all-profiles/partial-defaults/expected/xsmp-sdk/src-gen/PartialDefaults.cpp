// -----------------------------------------------------------------------------
// File Name    : PartialDefaults.cpp
// -----------------------------------------------------------------------------
/// @file PartialDefaults.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <partial/Composite.h>
#include <partial/Holder.h>
#include <partial/Label.h>
#include <partial/Matrix.h>
#include <partial/Mode.h>
#include <partial/Pair.h>
#include <partial/Plain.h>
#include <partial/Single.h>
#include <partial/Vector.h>
#include <PartialDefaults.h>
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
    /// Initialise Package PartialDefaults.
    /// @param simulator Simulator for registration of factories.
    /// @param typeRegistry Type Registry for registration of types.
    /// @return True if initialisation was successful, false otherwise.
    bool Initialise_PartialDefaults(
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

        // register Structure Pair
        ::partial::Pair::_Register(typeRegistry);
        // register Structure Single
        ::partial::Single::_Register(typeRegistry);
        // register Structure Plain
        ::partial::Plain::_Register(typeRegistry);
        // register Array Vector
        ::partial::_Register_Vector(typeRegistry);
        // register String Label
        ::partial::_Register_Label(typeRegistry);
        // register Enumeration Mode
        ::partial::_Register_Mode(typeRegistry);
        // register Array Matrix
        ::partial::_Register_Matrix(typeRegistry);
        // register Structure Composite
        ::partial::Composite::_Register(typeRegistry);
        // register Structure Holder
        ::partial::Holder::_Register(typeRegistry);

        return true;
    }
}

// ---------------------------------------------------------------------------------
// ---------------------------- Finalise Function ------------------------------
// ---------------------------------------------------------------------------------

extern "C"
{
#if ECSS_SMP_VERSION >= 202503L
    /// Finalise Package PartialDefaults.
    /// @param simulator Simulator to finalise.
    /// @return True if finalisation was successful, false otherwise.
    bool Finalise_PartialDefaults(::Smp::ISimulator* simulator) {
        // avoid double finalisation of that simulator
        if (::simulators.erase(simulator) == 0) {
            return true;
        }
        return true;
    }

    /// Get the revision of the SMP standard Package PartialDefaults was
    /// built against.
    /// @return The revision of the SMP standard.
    ::Smp::UInt64 GetSmpVersion_PartialDefaults() {
        return ECSS_SMP_VERSION;
    }
#else
    /// Finalise Package PartialDefaults.
    /// @return True if finalisation was successful, false otherwise.
    bool Finalise_PartialDefaults() {
        // avoid double finalisation
        if (::simulators.empty()) {
            return true;
        }
        ::simulators.clear();

        return true;
    }
#endif
}
