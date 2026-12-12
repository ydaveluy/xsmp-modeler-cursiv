// -----------------------------------------------------------------------------
// File Name    : Probe.h
// -----------------------------------------------------------------------------
/// @file selfPointers/Probe.h

#ifndef SELFPOINTERS_PROBE_H_
#define SELFPOINTERS_PROBE_H_

// Include the generated header file
#include <selfPointers/ProbeGen.h>

namespace selfPointers
{
class Probe: public ProbeGen {
public:
    /// Re-use parent constructor
    using ProbeGen::ProbeGen;

    /// Virtual destructor to release memory.
    ~Probe() noexcept override = default;

private:
    // visibility to call DoPublish / DoConfigure / DoConnect / DoDisconnect
    friend class ::Xsmp::Component::Helper;

    /// Publish fields, operations and properties of the Model.
    /// @param receiver Publication receiver.
    void DoPublish(::Smp::IPublication* receiver);

    /// Perform any custom configuration of the Model.
    /// @param logger Logger to use for log messages during Configure().
    /// @param linkRegistry Link Registry to use for registration of
    ///         links created during Configure() or later.
    void DoConfigure(::Smp::Services::ILogger* logger, ::Smp::Services::ILinkRegistry* linkRegistry);

    /// Connect the Model to the simulator and its simulation
    /// services.
    /// @param simulator Simulation Environment that hosts the Model.
    void DoConnect(::Smp::ISimulator* simulator);

    /// Disconnect the Model from the simulator and all its
    /// simulation services.
    void DoDisconnect();

    ::selfPointers::Probe* mutableSelf() const override;
    ::selfPointers::Probe* self() override;
    const ::selfPointers::Probe* constantSelf() const override;
};
} // namespace selfPointers

#endif // SELFPOINTERS_PROBE_H_
