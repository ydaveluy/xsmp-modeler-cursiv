// -----------------------------------------------------------------------------
// File Name    : Probe.cpp
// -----------------------------------------------------------------------------
/// @file stringArguments/Probe.cpp

#include <stringArguments/Probe.h>

namespace stringArguments
{
void Probe::DoPublish(::Smp::IPublication* receiver) {
}

void Probe::DoConfigure(::Smp::Services::ILogger* logger, ::Smp::Services::ILinkRegistry* linkRegistry) {
}

void Probe::DoConnect(::Smp::ISimulator* simulator) {
}

void Probe::DoDisconnect() {
}

void Probe::value(::Smp::String8 text) {
    // TODO
}

void Probe::reference(::Smp::String8& text) {
    // TODO
}

void Probe::pointer(::Smp::String8* text) {
    // TODO
}

void Probe::constReference(const ::Smp::String8& text) {
    // TODO
}

void Probe::constPointer(const ::Smp::String8* text) {
    // TODO
}

void Probe::optionalPointer(::Smp::String8* text) {
    // TODO
}

void Probe::number(::Smp::Int32 value) {
    // TODO
}
} // namespace stringArguments
