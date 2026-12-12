// -----------------------------------------------------------------------------
// File Name    : ProbeGen.cpp
// -----------------------------------------------------------------------------
/// @file stringArguments/ProbeGen.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <Smp/Publication/IPublishOperation.h>
#include <Smp/Version.h>
#include <string>
#include <stringArguments/Probe.h>

namespace stringArguments
{
::TasMdk::Request::Handler<ProbeGen>::CollectionType ProbeGen::requestHandlers;

void ProbeGen::Configure(::Smp::Services::ILogger* logger, ::Smp::Services::ILinkRegistry* linkRegistry) {
    // Call base implementation first
    ::TasMdk::Model::Configure(logger, linkRegistry);
    if (Configure_Callback) {
        Configure_Callback(logger, linkRegistry);
    }
}

void ProbeGen::Connect(::Smp::ISimulator* simulator) {
    // Call mdk implementation first
    ::TasMdk::Model::Connect(simulator);
    if (Connect_Callback) {
        Connect_Callback(simulator);
    }
}

void ProbeGen::Disconnect() {
    if (Disconnect_Callback) {
        Disconnect_Callback();
    }
    // Call parent implementation last, to remove references to the Simulator and its services
    ::TasMdk::Model::Disconnect();
}

ProbeGen::ProbeGen(
    ::Smp::String8 name,
    ::Smp::String8 description,
    ::Smp::IObject* parent,
    ::Smp::Publication::ITypeRegistry* type_registry)
    : // Base class initialization
    ::TasMdk::Model(name, description, parent, type_registry)
{
}

ProbeGen::~ProbeGen() {
}

void ProbeGen::Publish(::Smp::IPublication* receiver) {
    // Call base class implementation first
    ::TasMdk::Model::Publish(receiver);

    if (Publish_Callback) {
        Publish_Callback(receiver);
    }

    // Populate the request handlers (only once)
    if (requestHandlers.empty()) {
        PopulateRequestHandlers<ProbeGen>(this, requestHandlers);
    }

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
}

void ProbeGen::Invoke(::Smp::IRequest* request) {
    if (request == nullptr) {
        return;
    }
    #if ECSS_SMP_VERSION < 202503L
    auto handler = requestHandlers.find(request->GetOperationName());
    #else
    const std::string key =
        (request->GetType() == ::Smp::RequestType::RT_Get ? "get_"
         : request->GetType() == ::Smp::RequestType::RT_Set ? "set_"
         : "") + std::string{request->GetName()};
    auto handler = requestHandlers.find(key);
    #endif
    if (handler != requestHandlers.end()) {
        handler->second(*this, request);
    } else {
        // pass the request down to the base model
        ::TasMdk::Model::Invoke(request);
    }
}

const ::Smp::Uuid& ProbeGen::GetUuid() const {
    return Uuid_Probe;
}
} // namespace stringArguments
