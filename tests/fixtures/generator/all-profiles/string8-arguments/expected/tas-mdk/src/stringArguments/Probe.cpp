// -----------------------------------------------------------------------------
// File Name    : Probe.cpp
// -----------------------------------------------------------------------------
/// @file stringArguments/Probe.cpp

#include <stringArguments/Probe.h>

namespace stringArguments
{
Probe::Probe(
        ::Smp::String8 name,
        ::Smp::String8 description,
        ::Smp::IObject* parent,
        ::Smp::Publication::ITypeRegistry* type_registry)
        : ProbeGen::ProbeGen(name, description, parent, type_registry) {
    // Publish_Callback = std::bind(&Probe::_publishHook, this, std::placeholders::_1);

    // Configure_Callback = std::bind(&Probe::_configureHook, this, std::placeholders::_1, std::placeholders::_2);

    // Connect_Callback = std::bind(&Probe::_connectHook, this, std::placeholders::_1);

    // Disconnect_Callback = std::bind(&Probe::_disconnectHook, this);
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
