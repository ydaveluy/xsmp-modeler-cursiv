// -----------------------------------------------------------------------------
// File Name    : ProbeGen.cpp
// -----------------------------------------------------------------------------
/// @file stringArguments/ProbeGen.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <Smp/ViewKind.h>
#include <stringArguments/Probe.h>

namespace stringArguments
{
//--------------------------- Constructor -------------------------
ProbeGen::ProbeGen(
    ::Smp::String8 name,
    ::Smp::String8 description,
    ::Smp::IComposite* parent,
    ::Smp::ISimulator* simulator):
    // Base class
    ::esa::ecss::smp::cdk::Model(name, description, parent, simulator) {
}

/// Virtual destructor that is called by inherited classes as well.
ProbeGen::~ProbeGen() {
}

void ProbeGen::Publish(::Smp::IPublication* receiver) {
    // Call parent class implementation first
    ::esa::ecss::smp::cdk::Model::Publish(receiver);

    // WARNING: Operation value is not invokable: it has no @View attribute.

    // WARNING: Operation reference is not invokable: it has no @View attribute.

    // WARNING: Operation pointer is not invokable: it has no @View attribute.

    // WARNING: Operation constReference is not invokable: it has no @View attribute.

    // WARNING: Operation constPointer is not invokable: it has no @View attribute.

    // WARNING: Operation optionalPointer is not invokable: it has no @View attribute.

    // WARNING: Operation number is not invokable: it has no @View attribute.

    dynamic_cast<::stringArguments::Probe*>(this)->DoPublish(receiver);
}

void ProbeGen::Configure(::Smp::Services::ILogger* logger, ::Smp::Services::ILinkRegistry* linkRegistry) {
    // Call parent implementation first
    ::esa::ecss::smp::cdk::Model::Configure(logger, linkRegistry);

    dynamic_cast<::stringArguments::Probe*>(this)->DoConfigure(logger, linkRegistry);
}

void ProbeGen::Connect(::Smp::ISimulator* simulator) {
    // Call parent implementation first
    ::esa::ecss::smp::cdk::Model::Connect(simulator);

    dynamic_cast<::stringArguments::Probe*>(this)->DoConnect(simulator);
}

void ProbeGen::Disconnect() {
    if (this->GetState() == ::Smp::ComponentStateKind::CSK_Connected) {
        dynamic_cast<::stringArguments::Probe*>(this)->DoDisconnect();
    }

    // Call parent implementation last, to remove references to the Simulator and its services
    ::esa::ecss::smp::cdk::Model::Disconnect();
}

const ::Smp::Uuid& ProbeGen::GetUuid() const {
    return Uuid_Probe;
}
} // namespace stringArguments
