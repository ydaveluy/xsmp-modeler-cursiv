#include "SmpDiagnosticsPublisher.hpp"

#include <algorithm>
#include <cursiv/protocol/Messages.hpp>
#include <cursiv/protocol/Types.hpp>
#include <cursiv/runtime/LanguageClient.hpp>
#include <cursiv/validation/Diagnostic.hpp>
#include <xsmp/Json.hpp>
#include <xsmp/smp/SmpService.hpp>

namespace xsmp {

void SmpDiagnosticsPublisher::publish() {
  if (!_shared.languageClient) return;

  // Taken in any case, so that the changes do not stay queued.
  if (const auto changes = takeMirrorChanges(_shared); _contentRefresh) {
    const auto refresh = [&](const std::string& uri) {
      _shared.languageClient
          ->sendRequest<cursiv::lsp::TextDocumentContentRefreshRequest>(
              {.uri = uri});
    };
    std::ranges::for_each(changes.changed, refresh);
    std::ranges::for_each(changes.deleted, refresh);
  }

  std::map<std::string, std::vector<Finding>> current;
  for (const auto& [uri, message] : sourceErrors(_shared))
    current[uri].emplace_back(message, 1);
  for (const auto& [uri, message] : sourceWarnings(_shared))
    current[uri].emplace_back(message, 2);

  // Only a URI whose findings changed is published again.
  for (const auto& [uri, findings] : current) {
    if (const auto old = _published.find(uri);
        old != _published.end() && old->second == findings)
      continue;
    cursiv::lsp::PublishDiagnosticsParams params;
    params.uri = uri;
    for (const auto& [message, severity] : findings) {
      cursiv::lsp::Diagnostic diagnostic;
      // An import finding has no position in the XML file.
      diagnostic.range.start = {.line = 0, .character = 0};
      diagnostic.range.end = {.line = 0, .character = 0};
      diagnostic.message = message;
      diagnostic.severity = severity == 1 ? cursiv::DiagnosticSeverity::Error
                                          : cursiv::DiagnosticSeverity::Warning;
      diagnostic.source = "xsmp-smp";
      params.diagnostics.push_back(std::move(diagnostic));
    }
    _shared.languageClient
        ->sendNotification<cursiv::lsp::PublishDiagnosticsNotification>(params);
  }

  // A URI with no finding left gets an empty list, which clears it.
  for (const auto& [uri, findings] : _published)
    if (!current.contains(uri)) {
      cursiv::lsp::PublishDiagnosticsParams params;
      params.uri = uri;
      _shared.languageClient
          ->sendNotification<cursiv::lsp::PublishDiagnosticsNotification>(
              params);
    }

  _published = std::move(current);
}

}  // namespace xsmp
