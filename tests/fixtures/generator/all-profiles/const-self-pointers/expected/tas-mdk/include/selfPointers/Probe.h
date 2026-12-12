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
    /// Constructor setting name, description and parent.
    /// @param name Name of new model instance.
    /// @param description Description of new model instance.
    /// @param parent Parent of new model instance.
    /// @param type_registry Reference to global type registry.
    Probe(
            ::Smp::String8 name,
            ::Smp::String8 description,
            ::Smp::IObject* parent,
            ::Smp::Publication::ITypeRegistry* type_registry);

    /// Virtual destructor to release memory.
    ~Probe() noexcept override = default;

    private:
    ::selfPointers::Probe* mutableSelf() const override;
    ::selfPointers::Probe* self() override;
    const ::selfPointers::Probe* constantSelf() const override;
};
} // namespace selfPointers

#endif // SELFPOINTERS_PROBE_H_
