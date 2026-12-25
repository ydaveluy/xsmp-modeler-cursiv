#include <algorithm>
#include <cctype>
#include <chrono>
#include <cursiv/services/ServiceRegistry.hpp>
#include <cursiv/utils/UriUtils.hpp>
#include <cursiv/workspace/Document.hpp>
#include <cursiv/workspace/Documents.hpp>
#include <cursiv/workspace/WorkspaceLock.hpp>
#include <cursiv/workspace/WorkspaceManager.hpp>
#include <filesystem>
#include <stdexcept>
#include <xsmp/Contributions.hpp>
#include <xsmp/DocumentGenerator.hpp>
#include <xsmp/Json.hpp>
#include <xsmp/ProjectCreation.hpp>
#include <xsmp/XsmpLanguageServer.hpp>
#include <xsmp/XsmpTextDocumentContentProvider.hpp>
#include <xsmp/ast.hpp>
#include <xsmp/smp/SmpService.hpp>
#include <xsmp/workspace/SourceUri.hpp>

namespace xsmp {

namespace {

namespace fs = std::filesystem;

// Waits for the lock in short steps, so that a cancelled request stops waiting.
// Throws when cancelled, also once the lock is held.
auto generationLock(std::timed_mutex& mutex,
                    const cursiv::CancellationToken& token) {
  std::unique_lock lock(mutex, std::defer_lock);
  while (!lock.try_lock_for(std::chrono::milliseconds(10)))
    cursiv::throwIfCancelled(token);
  cursiv::throwIfCancelled(token);
  return lock;
}

// A local path from a `file:` URI or a plain path. Throws on a URI of another
// scheme; a single letter before the colon is a Windows drive, not a scheme.
fs::path pathOf(std::string_view uri) {
  if (auto path = cursiv::fileUriToPath(uri)) return *path;
  const auto colon = uri.find(':');
  const auto schemeCharacter = [](unsigned char c) {
    return std::isalnum(c) || c == '+' || c == '-' || c == '.';
  };
  if (colon != std::string_view::npos && colon > 1
      && std::isalpha(static_cast<unsigned char>(uri.front()))
      && std::all_of(uri.begin() + 1, uri.begin() + colon, schemeCharacter))
    throw std::invalid_argument("Expected a local file URI");
  return fs::path(uri);
}

bool isSmpFile(std::string_view uri) {
  const auto extension = cursiv::uriExtension(uri);
  return extension == ".smpcat" || extension == ".smpcfg"
         || extension == ".smpasb" || extension == ".smplnk"
         || extension == ".smpsed";
}

// The project a document declares, else the one it belongs to. Null if none.
const Project* projectOf(const XsmpSharedServices& shared,
                         const cursiv::Document& document) {
  if (const auto* project =
          cursiv::ast_cast<Project>(document.parseResult.value))
    return project;
  return shared.projectManager->getProject(document);
}

// Generates the project of the document at `uri`, or every project under `all`,
// and merges the reports: `generatedProjects`, `skippedProjects`, `failures`. A
// document in no project is no failure: the report is then empty.
Json generateProjects(XsmpSharedServices& shared, std::string_view uri,
                      bool all, const cursiv::CancellationToken& token) {
  // URIs and names only: an edit can replace the documents before their turn.
  // At the first state where the projects of an edit are known.
  using Targets = std::vector<std::pair<std::string, std::string>>;
  const auto targets = shared.workspaceLock->readAt(
      cursiv::DocumentState::ComputedScopes,
      [&] {
        std::vector<const Project*> projects;
        if (all) {
          projects = shared.projectManager->getProjects();
          std::ranges::sort(projects, {}, &Project::name);
        } else if (const auto selected =
                       uri.empty() ? nullptr
                                   : shared.documents->getDocument(uri)) {
          if (const auto* project = projectOf(shared, *selected))
            projects.push_back(project);
        }
        Targets found;
        for (const auto* project : projects)
          found.emplace_back(project->getDocument()->uri,
                             std::string(project->name));
        return found;
      },
      token);

  JsonArray generated, skipped, failures;
  for (const auto& [projectUri, projectName] : targets.value_or(Targets())) {
    // A read for each project, to let an edit in between two of them.
    const auto report = shared.workspaceLock->readAt(
        projectUri, cursiv::wholeWorkspace(cursiv::DocumentState::Validated),
        [&](const cursiv::Document& document) -> Json {
          const auto* project =
              cursiv::ast_cast<Project>(document.parseResult.value);
          return project ? generateProject(shared, *project, token) : Json();
        },
        token);
    if (!report || !report->isObject()) {
      skipped.emplace_back(
          JsonObject{{"projectName", projectName}, {"errorCount", 1}});
      continue;
    }
    const auto append = [&](std::string_view key, JsonArray& target) {
      for (const auto& value : report->object().at(key).array())
        target.push_back(value);
    };
    append("generatedProjects", generated);
    append("skippedProjects", skipped);
    append("failures", failures);
  }

  return JsonObject{{"generatedProjects", std::move(generated)},
                    {"skippedProjects", std::move(skipped)},
                    {"failures", std::move(failures)}};
}

// Writes the XSMP form of an SMP file; answers with path, kind and warnings.
Json importSmp(const XsmpSharedServices& shared, const Json& param,
               const cursiv::CancellationToken& token) {
  if (!param.isObject())
    throw std::invalid_argument(
        "xsmp/importSmpFile expects {uri, outputUri?, force?}");
  const auto& request = param.object();
  const auto input = stringAt(request, "uri");
  const auto output = stringAt(request, "outputUri");
  if (input.empty())
    throw std::invalid_argument("An SMP source URI is required");

  const auto options =
      shared.workspaceLock
          ->readAt(
              cursiv::DocumentState::Changed,
              [&] {
                ImportOptions found;
                for (const auto& folder :
                     shared.workspaceManager->workspaceFolders())
                  if (const auto path = cursiv::fileUriToPath(folder.uri))
                    found.searchRoots.emplace_back(*path);
                return found;
              },
              token)
          .value();

  const auto imported =
      importFile(pathOf(input), output.empty() ? fs::path{} : pathOf(output),
                 boolAt(request, "force"), options);

  JsonArray warnings;
  for (const auto& warning : imported.warnings) warnings.emplace_back(warning);
  JsonObject result;
  result["outputPath"] = imported.outputPath.string();
  result["kind"] = imported.kind;
  result["warnings"] = std::move(warnings);
  return result;
}

Json createProjectFrom(const XsmpSharedServices& shared, const Json& param,
                       const cursiv::CancellationToken& token) {
  if (!param.isObject())
    throw std::invalid_argument("A project request is required");
  const auto& request = param.object();
  ScaffoldContext context;
  context.projectName = stringAt(request, "projectName");
  context.projectDir = pathOf(stringAt(request, "projectDir"));
  context.selectedProfileId = stringAt(request, "selectedProfileId");
  context.selectedToolIds = stringsAt(request, "selectedToolIds");
  if (const auto* values = request.find("promptValues"))
    context.promptValues = *values;
  return shared.workspaceLock
      ->readAt(
          cursiv::DocumentState::Changed,
          [&]() -> Json {
            createProject(registry(shared), std::move(context));
            return nullptr;
          },
          token)
      .value();
}

}  // namespace

XsmpLanguageServer::XsmpLanguageServer(XsmpSharedServices& shared)
    : cursiv::DefaultLanguageServer(shared),
      _shared(shared),
      _diagnostics(shared) {
  registerRequests();
}

void XsmpLanguageServer::registerRequests() {
  const auto accept = [this](std::string method, auto operation) {
    onRequest(
        std::move(method),
        [operation = std::move(operation)](
            const Json& param, const cursiv::CancellationToken& token) -> Json {
          cursiv::throwIfCancelled(token);
          auto result = operation(param, token);
          cursiv::throwIfCancelled(token);
          return result;
        });
  };

  accept("xsmp/generateProject",
         [this](const Json& param, const cursiv::CancellationToken& token) {
           const auto serial = generationLock(_generationMutex, token);
           return generateProjects(
               _shared, param.isString() ? param.string() : std::string{},
               false, token);
         });

  accept("xsmp/generateAllProjects",
         [this](const Json&, const cursiv::CancellationToken& token) {
           const auto serial = generationLock(_generationMutex, token);
           return generateProjects(_shared, {}, true, token);
         });

  accept("xsmp/importSmpFile",
         [this](const Json& param, const cursiv::CancellationToken& token) {
           return importSmp(_shared, param, token);
         });

  accept("xsmp/createProject",
         [this](const Json& param, const cursiv::CancellationToken& token) {
           return createProjectFrom(_shared, param, token);
         });

  accept("xsmp/getContributionSummaries",
         [this](const Json& param, const cursiv::CancellationToken& token) {
           const auto kind = param.isString() ? param.string() : std::string{};
           return _shared.workspaceLock
               ->readAt(
                   cursiv::DocumentState::Changed,
                   [&] { return registry(_shared).summaries(kind); }, token)
               .value();
         });

  accept(
      "xsmp/getContributionWizardPrompts",
      [this](const Json& param, const cursiv::CancellationToken& token) {
        if (!param.isObject())
          throw std::invalid_argument("A wizard prompts request is required");
        const auto& request = param.object();
        const auto tools = stringsAt(request, "selectedToolIds");
        return _shared.workspaceLock
            ->readAt(
                cursiv::DocumentState::Changed,
                [&] {
                  return registry(_shared).wizardPrompts(
                      stringAt(request, "selectedProfileId"), tools);
                },
                token)
            .value();
      });

  accept(
      "xsmp/registerContributions",
      [this](const Json& param, const cursiv::CancellationToken& token) {
        // One entry alone reaches here without its array.
        const auto entries = param.isArray() ? param : Json(JsonArray{param});
        Json report;
        const auto placeholders =
            _shared.workspaceLock
                ->readAt(
                    cursiv::DocumentState::Changed,
                    [&] {
                      return registry(_shared).placeholders(_shared, entries);
                    },
                    token)
                .value();
        // A write of its own: requests read as soon as it builds, and the
        // registration resets every document.
        if (!placeholders.empty())
          _shared.workspaceLock->write([&](const cursiv::CancellationToken&) {
            const std::vector<std::string_view> deleted(placeholders.begin(),
                                                        placeholders.end());
            _shared.documentBuilder->update({}, deleted, cursiv::kNoCancel);
          });
        _shared.workspaceLock->write([&](const cursiv::CancellationToken&) {
          report = registry(_shared).registerManifestEntries(_shared, entries);
          // A registration that built nothing still ends the build this write
          // cut.
          if (_shared.workspaceLock->publishedState()
              < cursiv::DocumentState::Validated)
            _shared.documentBuilder->update({}, {}, cursiv::kNoCancel);
        });
        return report;
      });
}

cursiv::lsp::InitializeResult XsmpLanguageServer::initialize(
    const cursiv::lsp::InitializeParams& params) {
  _diagnostics.useContentRefresh(
      params.capabilities.workspace
      && params.capabilities.workspace->textDocumentContent);

  return cursiv::DefaultLanguageServer::initialize(params);
}

void XsmpLanguageServer::didChangeWorkspaceFolders(
    const cursiv::lsp::DidChangeWorkspaceFoldersParams& params) {
  _shared.workspaceLock->write([&](const cursiv::CancellationToken& token) {
    std::vector<cursiv::WorkspaceFolder> folders(
        _shared.workspaceManager->workspaceFolders().begin(),
        _shared.workspaceManager->workspaceFolders().end());

    for (const auto& removed : params.event.removed)
      std::erase_if(folders, [&](const auto& folder) {
        return folder.uri == removed.uri;
      });
    for (const auto& added : params.event.added)
      if (std::ranges::none_of(folders, [&](const auto& folder) {
            return folder.uri == added.uri;
          }))
        folders.push_back({.uri = added.uri, .name = added.name});

    // The XSMP workspace manager stages folder removals and mirror changes
    // before a single build, preserving buffers and the workspace lock
    // boundary.
    _shared.projectManager->contributionsChanged();
    _shared.workspaceManager->initializeWorkspace(folders, token);
  });
}

// The document builder refreshes the mirrors on any change that can move them.
// A deleted SMP file is the exception: no document stands for it, so the
// deletion would reach the builder empty. Its mirror does.
void XsmpLanguageServer::didChangeWatchedFiles(
    const cursiv::lsp::DidChangeWatchedFilesParams& params) {
  auto expanded = params;
  for (const auto& change : params.changes)
    if (const auto& uri = change.uri;
        change.type == cursiv::lsp::FileChangeType::Deleted && isSmpFile(uri))
      expanded.changes.push_back(
          {.uri = smpMirrorUri(uri), .type = change.type});

  cursiv::DefaultLanguageServer::didChangeWatchedFiles(expanded);
}

}  // namespace xsmp
