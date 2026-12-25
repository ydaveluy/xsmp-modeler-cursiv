#pragma once

#include <cursiv/navigation/DefaultRenameProvider.hpp>
#include <cursiv/text/Position.hpp>
#include <cursiv/text/Range.hpp>

namespace xsmp {

// Renames a project, profile or tool. Their names are quoted strings, so the
// editor edits the text between the quotes and the new name is quoted back. A
// name written or declared in a read-only document cannot be renamed.
class XsmpprojectRenameProvider final : public cursiv::DefaultRenameProvider {
 public:
  using cursiv::DefaultRenameProvider::DefaultRenameProvider;
  std::optional<cursiv::Range> prepareRename(
      const cursiv::Document&, cursiv::Position,
      const cursiv::CancellationToken&) const override;

  std::optional<cursiv::lsp::WorkspaceEdit> rename(
      const cursiv::Document&, cursiv::Position, std::string_view,
      const cursiv::CancellationToken&) const override;
};

}  // namespace xsmp
