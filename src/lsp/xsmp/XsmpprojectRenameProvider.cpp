#include <cursiv/references/References.hpp>
#include <cursiv/text/LspPosition.hpp>
#include <xsmp/XsmpprojectRenameProvider.hpp>
#include <xsmp/workspace/SourceUri.hpp>

namespace xsmp {

std::optional<::lsp::Range> XsmpprojectRenameProvider::prepareRename(
    const cursiv::Document& document, ::lsp::Position position,
    const cursiv::CancellationToken& token) const {
  if (isReadOnlyDocumentUri(document.uri)) return std::nullopt;
  const auto found = services.references->findDeclarations(
      document, document.textDocument().offsetAt(cursiv::fromLsp(position)),
      token);
  for (const auto* target : found.targets)
    if (const auto* home = target->getDocument();
        home && isReadOnlyDocumentUri(home->uri))
      return std::nullopt;

  auto range =
      cursiv::DefaultRenameProvider::prepareRename(document, position, token);
  if (range && found.span.end > found.span.begin + 1) {
    const auto text = document.textDocument().getText();
    if (text[found.span.begin] == '\'' || text[found.span.begin] == '"')
      range = cursiv::toLsp(document.textDocument().rangeAt(
          found.span.begin + 1, found.span.end - 1));
  }
  return range;
}

std::optional<::lsp::WorkspaceEdit> XsmpprojectRenameProvider::rename(
    const cursiv::Document& document, ::lsp::Position position,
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
