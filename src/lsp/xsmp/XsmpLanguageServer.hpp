#pragma once

#include <cursiv/runtime/DefaultLanguageServer.hpp>
#include <mutex>
#include <xsmp/SharedLspServices.hpp>
#include <xsmp/SmpDiagnosticsPublisher.hpp>

namespace xsmp {

// The XSMP requests, and what workspace folders and watched files mean here.
class XsmpLanguageServer final : public cursiv::DefaultLanguageServer {
 public:
  explicit XsmpLanguageServer(XsmpSharedServices& shared);
  [[nodiscard]] cursiv::lsp::InitializeResult initialize(
      const cursiv::lsp::InitializeParams&) override;

  void didChangeWatchedFiles(
      const cursiv::lsp::DidChangeWatchedFilesParams&) override;

  void didChangeWorkspaceFolders(
      const cursiv::lsp::DidChangeWorkspaceFoldersParams&) override;

 private:
  void registerRequests();

  XsmpSharedServices& _shared;
  SmpDiagnosticsPublisher _diagnostics;

  // Requests run side by side; generation requests wait for each other here.
  mutable std::timed_mutex _generationMutex;
};

}  // namespace xsmp
