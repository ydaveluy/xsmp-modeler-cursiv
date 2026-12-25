#include <cursiv/text/Position.hpp>
#include <cursiv/text/Range.hpp>
#include <xsmp/XsmpprojectRenameProvider.hpp>

namespace xsmp {

std::optional<cursiv::Range> XsmpprojectRenameProvider::prepareRename(
    const cursiv::Document& document, cursiv::Position position,
    const cursiv::CancellationToken& token) const {
  auto range =
      cursiv::DefaultRenameProvider::prepareRename(document, position, token);
  if (!range) return range;
  // The quotes of a string stay outside the edited part.
  const auto& text = document.textDocument();
  const auto begin = text.offsetAt(range->start, token);
  const auto end = text.offsetAt(range->end, token);
  if (const char first = text.getText()[begin];
      end > begin + 1 && (first == '\'' || first == '"'))
    range = text.rangeAt(begin + 1, end - 1, token);
  return range;
}

std::optional<cursiv::lsp::WorkspaceEdit> XsmpprojectRenameProvider::rename(
    const cursiv::Document& document, cursiv::Position position,
    std::string_view newName, const cursiv::CancellationToken& token) const {
  const char quote = newName.find('\'') == newName.npos ? '\'' : '"';
  if (newName.empty() || newName.find(quote) != newName.npos
      || newName.find_first_of("\r\n") != newName.npos
      || !prepareRename(document, position, token))
    return std::nullopt;
  return cursiv::DefaultRenameProvider::rename(
      document, position, quote + std::string(newName) + quote, token);
}

}  // namespace xsmp
