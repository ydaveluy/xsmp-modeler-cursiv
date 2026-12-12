// -----------------------------------------------------------------------------
// File Name    : ProbeGen.cpp
// -----------------------------------------------------------------------------
/// @file stringArguments/ProbeGen.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <Smp/Publication/IPublishOperation.h>
#include <Smp/ViewKind.h>
#include <string>
#include <stringArguments/Probe.h>
#include <Xsmp/ComponentHelper.h>
#include <Xsmp/Request.h>

#if defined(__has_include)
#if __has_include(<Smp/Version.h>)
#include <Smp/Version.h>
#endif
#endif

#ifndef ECSS_SMP_VERSION
#define ECSS_SMP_VERSION 202003L
#endif

namespace stringArguments
{
//--------------------------- Constructor -------------------------
ProbeGen::ProbeGen(
    ::Smp::String8 name,
    ::Smp::String8 description,
    ::Smp::IComposite* parent,
    ::Smp::ISimulator* simulator):
    // Base class
    ::Xsmp::Model(name, description, parent, simulator) { }

void ProbeGen::Publish(::Smp::IPublication* receiver) {
    // Call parent class implementation first
    ::Xsmp::Model::Publish(receiver);

    // Publish operation value
    auto* op_value = receiver->PublishOperation(
        "value", // Name
        "", // Description
        ::Smp::ViewKind::VK_All // View Kind
    );
    op_value->PublishParameter(
        "text", // Name
        "", // Description
        ::Smp::Uuids::Uuid_String8, // Type UUID
        Smp::Publication::ParameterDirectionKind::PDK_In // Parameter Direction Kind
    );

    // Publish operation reference
    auto* op_reference = receiver->PublishOperation(
        "reference", // Name
        "", // Description
        ::Smp::ViewKind::VK_All // View Kind
    );
    op_reference->PublishParameter(
        "text", // Name
        "", // Description
        ::Smp::Uuids::Uuid_String8, // Type UUID
        Smp::Publication::ParameterDirectionKind::PDK_In // Parameter Direction Kind
    );

    // Publish operation pointer
    auto* op_pointer = receiver->PublishOperation(
        "pointer", // Name
        "", // Description
        ::Smp::ViewKind::VK_All // View Kind
    );
    op_pointer->PublishParameter(
        "text", // Name
        "", // Description
        ::Smp::Uuids::Uuid_String8, // Type UUID
        Smp::Publication::ParameterDirectionKind::PDK_In // Parameter Direction Kind
    );

    // Publish operation constReference
    auto* op_constReference = receiver->PublishOperation(
        "constReference", // Name
        "", // Description
        ::Smp::ViewKind::VK_All // View Kind
    );
    op_constReference->PublishParameter(
        "text", // Name
        "", // Description
        ::Smp::Uuids::Uuid_String8, // Type UUID
        Smp::Publication::ParameterDirectionKind::PDK_In // Parameter Direction Kind
    );

    // Publish operation constPointer
    auto* op_constPointer = receiver->PublishOperation(
        "constPointer", // Name
        "", // Description
        ::Smp::ViewKind::VK_All // View Kind
    );
    op_constPointer->PublishParameter(
        "text", // Name
        "", // Description
        ::Smp::Uuids::Uuid_String8, // Type UUID
        Smp::Publication::ParameterDirectionKind::PDK_In // Parameter Direction Kind
    );

    // Publish operation optionalPointer
    auto* op_optionalPointer = receiver->PublishOperation(
        "optionalPointer", // Name
        "", // Description
        ::Smp::ViewKind::VK_All // View Kind
    );
    op_optionalPointer->PublishParameter(
        "text", // Name
        "", // Description
        ::Smp::Uuids::Uuid_String8, // Type UUID
        Smp::Publication::ParameterDirectionKind::PDK_In // Parameter Direction Kind
    );

    // Publish operation number
    auto* op_number = receiver->PublishOperation(
        "number", // Name
        "", // Description
        ::Smp::ViewKind::VK_All // View Kind
    );
    op_number->PublishParameter(
        "value", // Name
        "", // Description
        ::Smp::Uuids::Uuid_Int32, // Type UUID
        Smp::Publication::ParameterDirectionKind::PDK_In // Parameter Direction Kind
    );

    // Call user DoPublish if any
    ::Xsmp::Component::Helper::Publish<::stringArguments::Probe>(this, receiver);
}

void ProbeGen::Configure(::Smp::Services::ILogger* logger, ::Smp::Services::ILinkRegistry* linkRegistry) {
    // Call parent implementation first
    ::Xsmp::Model::Configure(logger, linkRegistry);

    // Call user DoConfigure if any
    ::Xsmp::Component::Helper::Configure<::stringArguments::Probe>(this, logger, linkRegistry);
}

void ProbeGen::Connect(::Smp::ISimulator* simulator) {
    // Call parent implementation first
    ::Xsmp::Model::Connect(simulator);

    // Call user DoConnect if any
    ::Xsmp::Component::Helper::Connect<::stringArguments::Probe>(this, simulator);
}

void ProbeGen::Disconnect() {
    if (this->::Xsmp::Component::GetState() == ::Smp::ComponentStateKind::CSK_Connected) {
        // Call user DoDisconnect if any
        ::Xsmp::Component::Helper::Disconnect<::stringArguments::Probe>(this);
    }

    // Call parent implementation last, to remove references to the Simulator and its services
    ::Xsmp::Model::Disconnect();
}

std::map<std::string_view, std::function<void(ProbeGen*, ::Smp::IRequest*)>> ProbeGen::_requestHandlers{
    // Handler for Operation value
    {"value",
    [](ProbeGen* component, ::Smp::IRequest *request) {
        const auto storage_text = request->GetParameterValue(request->GetParameterIndex("text"));
        auto p_text = static_cast<::Smp::String8>(storage_text);

        component->value(p_text);
    }},

    // Handler for Operation reference
    {"reference",
    [](ProbeGen* component, ::Smp::IRequest *request) {
        const auto storage_text = request->GetParameterValue(request->GetParameterIndex("text"));
        auto p_text = static_cast<::Smp::String8>(storage_text);

        component->reference(p_text);
    }},

    // Handler for Operation pointer
    {"pointer",
    [](ProbeGen* component, ::Smp::IRequest *request) {
        const auto storage_text = request->GetParameterValue(request->GetParameterIndex("text"));
        auto p_text = static_cast<::Smp::String8>(storage_text);

        component->pointer(&p_text);
    }},

    // Handler for Operation constReference
    {"constReference",
    [](ProbeGen* component, ::Smp::IRequest *request) {
        const auto storage_text = request->GetParameterValue(request->GetParameterIndex("text"));
        auto p_text = static_cast<::Smp::String8>(storage_text);

        component->constReference(p_text);
    }},

    // Handler for Operation constPointer
    {"constPointer",
    [](ProbeGen* component, ::Smp::IRequest *request) {
        const auto storage_text = request->GetParameterValue(request->GetParameterIndex("text"));
        auto p_text = static_cast<::Smp::String8>(storage_text);

        component->constPointer(&p_text);
    }},

    // Handler for Operation optionalPointer
    {"optionalPointer",
    [](ProbeGen* component, ::Smp::IRequest *request) {
        const bool has_text = request->GetParameterIndex("text") >= 0;
        ::Smp::String8 p_text{};
        ::Smp::AnySimple storage_text;
        if (has_text) {
            storage_text = ::Xsmp::Request::get<::Smp::AnySimple>(component, request, "text", ::Smp::PrimitiveTypeKind::PTK_String8);
            p_text = static_cast<::Smp::String8>(storage_text);
        }

        component->optionalPointer(has_text ? &p_text : nullptr);
    }},

    // Handler for Operation number
    {"number",
    [](ProbeGen* component, ::Smp::IRequest *request) {
        auto p_value = ::Xsmp::Request::get<::Smp::Int32>(component, request, "value", ::Smp::PrimitiveTypeKind::PTK_Int32);

        component->number(p_value);
    }},
};

void ProbeGen::Invoke(::Smp::IRequest* request) {
    if (!request) {
        return;
    }
#if ECSS_SMP_VERSION >= 202503L
    // the request carries the bare property name and tells a getter
    // from a setter apart through its type
    const std::string key =
            (request->GetType() == ::Smp::RequestType::RT_Get ? "get_"
             : request->GetType() == ::Smp::RequestType::RT_Set ? "set_"
             : "") + std::string{request->GetName()};
#else
    // the request already names the property accessor
    const std::string_view key{request->GetOperationName()};
#endif
    if (auto it = _requestHandlers.find(key);
            it != _requestHandlers.end()) {
        it->second(this, request);
    } else {
        // pass the request down to the base class
        ::Xsmp::Model::Invoke(request);
    }
}

const ::Smp::Uuid& ProbeGen::GetUuid() const {
    return Uuid_Probe;
}
} // namespace stringArguments
