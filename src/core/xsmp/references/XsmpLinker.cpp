#include <xsmp/references/XsmpLinker.hpp>

namespace xsmp {

std::string XsmpLinker::buildErrorMessage(
    const cursiv::ReferenceInfo& reference,
    cursiv::LinkingErrorKind why) const {
  // A name found nowhere is reported without the kind its site accepts.
  auto plain = reference;
  plain.narrow = nullptr;
  return DefaultLinker::buildErrorMessage(plain, why);
}

}  // namespace xsmp
