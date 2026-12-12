// -----------------------------------------------------------------------------
// File Name    : ProbeGen.h
// -----------------------------------------------------------------------------
/// @file stringArguments/ProbeGen.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef STRINGARGUMENTS_PROBEGEN_H_
#define STRINGARGUMENTS_PROBEGEN_H_

// ----------------------------------------------------------------------------
// --------------------------- Forward Declarations ---------------------------
// ----------------------------------------------------------------------------

namespace stringArguments
{
class Probe;
} // namespace stringArguments

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <functional>
#include <Smp/ISimulator.h>
#include <Smp/PrimitiveTypes.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <type_traits>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace stringArguments
{
/// Universally unique identifier of type Probe.
constexpr ::Smp::Uuid Uuid_Probe { 0x89000000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000401U };

class ProbeGen: public ::TasMdk::Model
{
    friend class ::stringArguments::Probe;

    virtual void value(::Smp::String8 text)=0;
    virtual void reference(::Smp::String8& text)=0;
    virtual void pointer(::Smp::String8* text)=0;
    virtual void constReference(const ::Smp::String8& text)=0;
    virtual void constPointer(const ::Smp::String8* text)=0;
    virtual void optionalPointer(::Smp::String8* text = nullptr)=0;
    virtual void number(::Smp::Int32 value)=0;

    // ------------------------------------------------------------------------------------
    // ------------------------- Constructors/Destructor -------------------------
    // ------------------------------------------------------------------------------------
    public:
    /// Constructor setting name, description and parent.
    /// @param name Name of new model instance.
    /// @param description Description of new model instance.
    /// @param parent Parent of new model instance.
    /// @param type_registry Reference to global type registry.
    ProbeGen(
            ::Smp::String8 name,
            ::Smp::String8 description,
            ::Smp::IObject* parent,
            ::Smp::Publication::ITypeRegistry* type_registry);

    /// Virtual destructor to release memory.
    ~ProbeGen() override;

    static ::TasMdk::Request::Handler<ProbeGen>::CollectionType requestHandlers;

    // ----------------------------------------------------------------------------------
    // ------------------------------- IComponent --------------------------------
    // ----------------------------------------------------------------------------------

    /// Publish fields, operations and properties of the model.
    /// @param receiver Publication receiver.
    void Publish(::Smp::IPublication* receiver) override;

    /// Request for configuration.
    /// @param logger Logger to use for log messages during Configure().
    /// @param linkRegistry Link Registry to use for registration of
    ///         links created during Configure() or later.
    void Configure(::Smp::Services::ILogger* logger, ::Smp::Services::ILinkRegistry* linkRegistry) override;

    /// Connect model to simulator.
    /// @param simulator Simulation  Environment  that  hosts the model.
    ///
    void Connect(
        ::Smp::ISimulator* simulator) override;

    /// Disconnect model to simulator.
    /// @throws Smp::InvalidComponentState
    void Disconnect() override;

    /// Return the Universally Unique Identifier of the Model.
    /// @return  Universally Unique Identifier of the Model.
    const Smp::Uuid& GetUuid() const override;

    /// Invoke the operation for the given request.
    /// @param request Request object to invoke.
    void Invoke(::Smp::IRequest* request) override;

    protected:
    /// It populates the static map of request handler to implement the invoke function.
    /// @param bluePrint an object to use as blue print if needed
    /// @param handlers the map to be populated.
    template <typename _Type>
    static void PopulateRequestHandlers(_Type* bluePrint, typename ::TasMdk::Request::Handler<_Type>::CollectionType& handlers);

    private:
    /// Callback for custom publication
    std::function<void(::Smp::IPublication*)> Publish_Callback;
    /// Callback for custom configuration
    std::function<void(::Smp::Services::ILogger *, ::Smp::Services::ILinkRegistry*)> Configure_Callback;
    /// Callback for custom connection
    std::function<void(::Smp::ISimulator*)> Connect_Callback;
    /// Callback for custom disconnection
    std::function<void()> Disconnect_Callback;
};

template <typename _Type>
void ProbeGen::PopulateRequestHandlers(
    [[maybe_unused]] _Type* bluePrint,
    [[maybe_unused]] typename ::TasMdk::Request::Handler<_Type>::CollectionType& handlers)
{
    if (handlers.find("value") == handlers.end()) {
        handlers["value"] = [](_Type & component, [[maybe_unused]] ::Smp::IRequest* request) {
            ::Smp::String8 p_text;
            ::TasMdk::Request::initParameter(p_text, request, "text", ::Smp::PrimitiveTypeKind::PTK_String8);

            /// Invoke value
            component.value(p_text);
        };
    }

    if (handlers.find("reference") == handlers.end()) {
        handlers["reference"] = [](_Type & component, [[maybe_unused]] ::Smp::IRequest* request) {
            ::Smp::String8 p_text;
            ::TasMdk::Request::initParameter(p_text, request, "text", ::Smp::PrimitiveTypeKind::PTK_String8);

            /// Invoke reference
            component.reference(p_text);
        };
    }

    if (handlers.find("pointer") == handlers.end()) {
        handlers["pointer"] = [](_Type & component, [[maybe_unused]] ::Smp::IRequest* request) {
            ::Smp::String8 p_text;
            ::TasMdk::Request::initParameter(p_text, request, "text", ::Smp::PrimitiveTypeKind::PTK_String8);

            /// Invoke pointer
            component.pointer(&p_text);
        };
    }

    if (handlers.find("constReference") == handlers.end()) {
        handlers["constReference"] = [](_Type & component, [[maybe_unused]] ::Smp::IRequest* request) {
            ::Smp::String8 p_text;
            ::TasMdk::Request::initParameter(p_text, request, "text", ::Smp::PrimitiveTypeKind::PTK_String8);

            /// Invoke constReference
            component.constReference(p_text);
        };
    }

    if (handlers.find("constPointer") == handlers.end()) {
        handlers["constPointer"] = [](_Type & component, [[maybe_unused]] ::Smp::IRequest* request) {
            ::Smp::String8 p_text;
            ::TasMdk::Request::initParameter(p_text, request, "text", ::Smp::PrimitiveTypeKind::PTK_String8);

            /// Invoke constPointer
            component.constPointer(&p_text);
        };
    }

    if (handlers.find("optionalPointer") == handlers.end()) {
        handlers["optionalPointer"] = [](_Type & component, [[maybe_unused]] ::Smp::IRequest* request) {
            bool has_text = request->GetParameterIndex("text") >= 0;
            ::Smp::String8 p_text{};
            ::Smp::AnySimple storage_text;
            if (has_text) {
                ::TasMdk::Request::initParameter(storage_text, request, "text", ::Smp::PrimitiveTypeKind::PTK_String8, true);
                has_text = storage_text.GetType() != ::Smp::PrimitiveTypeKind::PTK_None;
                if (has_text) { p_text = static_cast<::Smp::String8>(storage_text); }
            }

            /// Invoke optionalPointer
            component.optionalPointer(has_text ? &p_text : nullptr);
        };
    }

    if (handlers.find("number") == handlers.end()) {
        handlers["number"] = [](_Type & component, [[maybe_unused]] ::Smp::IRequest* request) {
            ::Smp::Int32 p_value;
            ::TasMdk::Request::initParameter(p_value, request, "value", ::Smp::PrimitiveTypeKind::PTK_Int32);

            /// Invoke number
            component.number(p_value);
        };
    }
}
} // namespace stringArguments

#endif // STRINGARGUMENTS_PROBEGEN_H_
