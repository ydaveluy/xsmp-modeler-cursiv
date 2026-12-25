#include <string_view>
#include <xsmp/XsmpNodeKindProvider.hpp>

namespace xsmp {

namespace {

cursiv::lsp::CompletionItemKind getCompletionItemKindOf(std::string_view type) {
  if (type == "Array") return cursiv::lsp::CompletionItemKind::Operator;
  if (type == "Assembly" || type == "Configuration" || type == "LinkBase"
      || type == "Schedule")
    return cursiv::lsp::CompletionItemKind::File;
  if (type == "Constant") return cursiv::lsp::CompletionItemKind::Constant;
  if (type == "Enumeration") return cursiv::lsp::CompletionItemKind::Enum;
  if (type == "EnumerationLiteral")
    return cursiv::lsp::CompletionItemKind::EnumMember;
  if (type == "EmitGlobalEvent" || type == "EpochEvent" || type == "EventLink"
      || type == "EventSink" || type == "EventSource" || type == "EventType"
      || type == "GlobalEventHandler" || type == "GlobalEventTriggeredEvent"
      || type == "MissionEvent" || type == "SimulationEvent"
      || type == "Trigger" || type == "ZuluEvent")
    return cursiv::lsp::CompletionItemKind::Event;
  if (type == "CallOperation" || type == "ExecuteTask" || type == "Operation"
      || type == "OperationCall" || type == "Task")
    return cursiv::lsp::CompletionItemKind::Method;
  if (type == "Interface") return cursiv::lsp::CompletionItemKind::Interface;
  if (type == "Integer" || type == "PrimitiveType" || type == "Float")
    return cursiv::lsp::CompletionItemKind::TypeParameter;
  if (type == "Project" || type == "Tool" || type == "Profile"
      || type == "Catalogue")
    return cursiv::lsp::CompletionItemKind::File;
  if (type == "String") return cursiv::lsp::CompletionItemKind::Text;
  if (type == "Structure") return cursiv::lsp::CompletionItemKind::Struct;
  if (type == "AssemblyComponentConfiguration" || type == "AssemblyInstance"
      || type == "Class" || type == "ComponentConfiguration"
      || type == "ComponentLinkBase" || type == "Exception" || type == "Model"
      || type == "ModelInstance" || type == "Service")
    return cursiv::lsp::CompletionItemKind::Class;
  if (type == "ConfigurationUsage")
    return cursiv::lsp::CompletionItemKind::Module;
  if (type == "PropertyValue" || type == "SetProperty")
    return cursiv::lsp::CompletionItemKind::Property;
  return cursiv::lsp::CompletionItemKind::Field;
}

cursiv::lsp::SymbolKind getSymbolKindOf(std::string_view type) {
  if (type == "Assembly" || type == "Configuration" || type == "LinkBase"
      || type == "Schedule")
    return cursiv::lsp::SymbolKind::Package;
  if (type == "Array") return cursiv::lsp::SymbolKind::Array;
  if (type == "CallOperation" || type == "ExecuteTask"
      || type == "OperationCall" || type == "Task" || type == "Operation")
    return cursiv::lsp::SymbolKind::Method;
  if (type == "Constant") return cursiv::lsp::SymbolKind::Constant;
  if (type == "Enumeration") return cursiv::lsp::SymbolKind::Enum;
  if (type == "EnumerationLiteral") return cursiv::lsp::SymbolKind::EnumMember;
  if (type == "EmitGlobalEvent" || type == "EpochEvent" || type == "EventLink"
      || type == "GlobalEventHandler" || type == "GlobalEventTriggeredEvent"
      || type == "MissionEvent" || type == "SimulationEvent"
      || type == "Trigger" || type == "EventSink" || type == "EventSource"
      || type == "EventType" || type == "ZuluEvent")
    return cursiv::lsp::SymbolKind::Event;
  if (type == "AssemblyInstance" || type == "ComponentConfiguration"
      || type == "ComponentLinkBase" || type == "EntryPoint"
      || type == "ModelInstance" || type == "AssemblyComponentConfiguration")
    return cursiv::lsp::SymbolKind::Object;
  if (type == "Interface") return cursiv::lsp::SymbolKind::Interface;
  if (type == "Integer" || type == "PrimitiveType" || type == "Float")
    return cursiv::lsp::SymbolKind::Number;
  if (type == "Project" || type == "Tool" || type == "Profile"
      || type == "Catalogue")
    return cursiv::lsp::SymbolKind::Package;
  if (type == "PropertyValue" || type == "SetProperty" || type == "Property")
    return cursiv::lsp::SymbolKind::Property;
  if (type == "ConfigurationUsage") return cursiv::lsp::SymbolKind::Module;
  if (type == "Parameter") return cursiv::lsp::SymbolKind::Variable;
  if (type == "String") return cursiv::lsp::SymbolKind::String;
  if (type == "Structure") return cursiv::lsp::SymbolKind::Struct;
  if (type == "Namespace") return cursiv::lsp::SymbolKind::Namespace;
  if (type == "Class" || type == "Exception" || type == "Model"
      || type == "Service")
    return cursiv::lsp::SymbolKind::Class;
  return cursiv::lsp::SymbolKind::Field;
}

}  // namespace

cursiv::lsp::CompletionItemKind XsmpNodeKindProvider::getCompletionItemKind(
    const cursiv::AstNode& node) const {
  return getCompletionItemKindOf(node.type ? node.type->name
                                           : std::string_view{});
}

cursiv::lsp::SymbolKind XsmpNodeKindProvider::getSymbolKind(
    const cursiv::AstNode& node) const {
  return getSymbolKindOf(node.type ? node.type->name : std::string_view{});
}

}  // namespace xsmp
