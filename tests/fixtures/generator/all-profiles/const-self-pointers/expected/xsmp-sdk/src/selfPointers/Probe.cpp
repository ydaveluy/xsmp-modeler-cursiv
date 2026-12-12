// -----------------------------------------------------------------------------
// File Name    : Probe.cpp
// -----------------------------------------------------------------------------
/// @file selfPointers/Probe.cpp

#include <selfPointers/Probe.h>

namespace selfPointers
{
void Probe::DoPublish(::Smp::IPublication* receiver) {
}

void Probe::DoConfigure(::Smp::Services::ILogger* logger, ::Smp::Services::ILinkRegistry* linkRegistry) {
}

void Probe::DoConnect(::Smp::ISimulator* simulator) {
}

void Probe::DoDisconnect() {
}

::selfPointers::Probe* Probe::mutableSelf() const {
    // TODO
    return nullptr;
}

::selfPointers::Probe* Probe::self() {
    // TODO
    return this;
}

const ::selfPointers::Probe* Probe::constantSelf() const {
    // TODO
    return this;
}

::selfPointers::Probe* ProbeGen::staticSelf() {
    // TODO
    return nullptr;
}
} // namespace selfPointers
