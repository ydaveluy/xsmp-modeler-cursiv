#pragma once

#include <cursiv/references/DefaultLinker.hpp>
#include <string>

namespace xsmp {

// The framework's linker, with the XSMP wording of a failed reference.
class XsmpLinker final : public cursiv::DefaultLinker {
 public:
  using DefaultLinker::DefaultLinker;

  [[nodiscard]] std::string buildErrorMessage(
      const cursiv::ReferenceInfo& reference,
      cursiv::LinkingErrorKind why) const override;
};

}  // namespace xsmp
