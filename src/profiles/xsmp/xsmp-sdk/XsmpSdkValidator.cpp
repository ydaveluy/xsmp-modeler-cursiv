#include <cursiv/validation/ValidationRegistry.hpp>
#include <xsmp/AttributeHelper.hpp>
#include <xsmp/utils/XsmpUtils.hpp>
#include <xsmp/xsmp-sdk/XsmpSdkGenerator.hpp>
#include <xsmp/xsmp-sdk/XsmpSdkValidator.hpp>

namespace xsmp {

// An `Xsmp::Field` of a simple type or a simple array gives a const reference
// to its value; any other converts to a value.
void XsmpSdkValidator::checkProperty(const Property& property,
                                     cursiv::ValidationAcceptor& accept) const {
  const auto* field =
      property.attachedField ? property.attachedField->get() : nullptr;
  const auto* type = field ? field->type.get() : nullptr;
  if (!type || !isByReference(property) || hasModifier(property, "writeOnly")
      || !isXsmpSdkField(*field))
    return;
  const auto simpleArray =
      cursiv::ast_cast<const Array>(type) && isSimpleArrayAttribute(*type);
  if (!cursiv::ast_cast<const SimpleType>(type) && !simpleArray)
    accept
        .error(property,
               "The XSMP SDK field wrapper converts to a value; an attached "
               "Property getter cannot return a reference to it.")
        .property<&Property::attachedField>();
  else if (!isConst(property)
           && (isOutput(*field)
               || (!simpleArray
                   && attributeBoolValue(*field, "Attributes.Forcible")
                          .value_or(false))))
    accept
        .error(property,
               "The XSMP SDK field wrapper provides only a const reference; "
               "the attached Property getter cannot return a non-const "
               "reference.")
        .property<&Property::attachedField>();
}

void registerXsmpSdkValidationChecks(
    XsmpcatCoreServices& services, const cursiv::ValidationCategory& category) {
  using Registry = cursiv::ValidationRegistry;
  // It holds nothing, so one serves every workspace.
  static const XsmpSdkValidator validator;
  services.validationRegistry->registerChecks(
      {Registry::makeValidationCheck<&XsmpSdkValidator::checkProperty>(
          validator)},
      &category);
}

}  // namespace xsmp
