// -----------------------------------------------------------------------------
// File Name    : Probe.h
// -----------------------------------------------------------------------------
/// @file stringArguments/Probe.h

#ifndef STRINGARGUMENTS_PROBE_H_
#define STRINGARGUMENTS_PROBE_H_

// Include the generated header file
#include <stringArguments/ProbeGen.h>

namespace stringArguments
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

    void value(::Smp::String8 text) override;
    void reference(::Smp::String8& text) override;
    void pointer(::Smp::String8* text) override;
    void constReference(const ::Smp::String8& text) override;
    void constPointer(const ::Smp::String8* text) override;
    void optionalPointer(::Smp::String8* text = nullptr) override;
    void number(::Smp::Int32 value) override;
};
} // namespace stringArguments

#endif // STRINGARGUMENTS_PROBE_H_
