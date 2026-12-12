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
