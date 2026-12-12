// -----------------------------------------------------------------------------
// File Name    : Probe.cpp
// -----------------------------------------------------------------------------
/// @file selfPointers/Probe.cpp

#include <selfPointers/Probe.h>

namespace selfPointers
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
