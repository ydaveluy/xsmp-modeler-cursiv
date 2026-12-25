#include <gtest/gtest.h>

#include <chrono>
#include <cursiv/protocol/Types.hpp>
#include <cursiv/utils/JsonValue.hpp>
#include <cursiv/utils/UriUtils.hpp>
#include <cursiv/workspace/DocumentBuilder.hpp>
#include <cursiv/workspace/WorkspaceLock.hpp>
#include <filesystem>
#include <latch>
#include <string>
#include <string_view>
#include <thread>
#include <xsmp/Builtins.hpp>
#include <xsmp/CliWorkspace.hpp>
#include <xsmp/Contributions.hpp>
#include <xsmp/SharedLspServices.hpp>
#include <xsmp/XsmpLanguageServer.hpp>
#include <xsmp/smp/SmpService.hpp>
#include <xsmp/validation/IssueCodes.hpp>
#include <xsmp/workspace/ProjectManager.hpp>
#include <xsmp/workspace/SourceUri.hpp>

#include "support/Files.hpp"
#include "support/GeneratorTestSupport.hpp"
#include "support/LspTestSupport.hpp"

namespace {

xsmp::TestWorkspace makeWorkspace() {
  auto ws = xsmp::TestWorkspace::withShared<xsmp::XsmpSharedServices>();
  auto& shared = ws.shared<xsmp::XsmpSharedServices>();
  shared.projectManager = std::make_unique<xsmp::ProjectManager>(shared);
  ws.registerLanguage(xsmp::createXsmpcatServices(shared));
  xsmp::loadXsmpcatBuiltins(shared);
  return ws;
}

// A document in no project is nothing to generate, and no error to warn about.
void expectEmptyReport(const cursiv::JsonValue& report) {
  ASSERT_TRUE(report.isObject());
  EXPECT_TRUE(report.object().at("generatedProjects").array().empty());
  EXPECT_TRUE(report.object().at("skippedProjects").array().empty());
  EXPECT_TRUE(report.object().at("failures").array().empty());
}

}  // namespace

TEST(XsmpLanguageServer, GeneratesNothingForADocumentOutsideAnyProject) {
  auto ws = makeWorkspace();
  xsmp::XsmpLanguageServer server(ws.shared<xsmp::XsmpSharedServices>());
  auto document =
      xsmp::parse(ws, "xsmpcat", "catalogue demo\n", "file:///test.xsmpcat");
  ASSERT_TRUE(document->parseResult.accepted);
  expectEmptyReport(xsmp::customRequest(server, "xsmp/generateProject",
                                        std::string("file:///test.xsmpcat")));
}

TEST(XsmpLanguageServer, GeneratesNothingForAnUnknownDocument) {
  auto ws = makeWorkspace();
  xsmp::XsmpLanguageServer server(ws.shared<xsmp::XsmpSharedServices>());
  expectEmptyReport(xsmp::customRequest(
      server, "xsmp/generateProject", std::string("file:///unknown.xsmpcat")));
}

TEST(XsmpLanguageServer, GeneratesNothingWithoutAUri) {
  auto ws = makeWorkspace();
  xsmp::XsmpLanguageServer server(ws.shared<xsmp::XsmpSharedServices>());
  expectEmptyReport(
      xsmp::customRequest(server, "xsmp/generateProject", nullptr));
}

TEST(XsmpLanguageServer, GeneratesSelectedProjectWithItsProfile) {
  auto world = xsmp::generatorWorkspace();
  xsmp::ScratchDirectory project;
  const auto uri = cursiv::pathToFileUri(
      project
          .write("xsmp.project",
                 "project 'Demo'\nsource 'smdl'\nprofile 'esa-cdk'\n")
          .string());
  project.write("smdl/Demo.xsmpcat",
                "catalogue Demo\nnamespace n { /** @uuid "
                "11111111-2222-4333-8444-555555555555 */ string Label[8] }\n");
  cursiv::initializeRoot(project.path.string(), world.shared());
  xsmp::XsmpLanguageServer server(world.shared());
  const auto report = xsmp::customRequest(server, "xsmp/generateProject",
                                          cursiv::JsonValue(uri));
  ASSERT_TRUE(report.isObject());
  ASSERT_EQ(report.object().at("generatedProjects").array().size(), 1u);
  EXPECT_NE(xsmp::readFile(project.path / "src-gen/n/Label.h")
                .find("::esa::ecss::smp::cdk::String<8>"),
            std::string::npos);
}

// An edit made while every project is generated goes between two of them, and
// its build goes to its end.
TEST(XsmpLanguageServer, AnEditDuringAGenerationIsAnalysedToItsEnd) {
  auto world = xsmp::generatorWorkspace();
  auto& shared = world.shared();
  xsmp::ScratchDirectory root;
  std::string edited;
  std::jthread editor;
  auto cut = false;
  xsmp::Contribution tool;
  tool.id = "test-tool";
  tool.generators = {[&](const cursiv::AstNode&, const std::filesystem::path&) {
    if (editor.joinable()) return;
    editor = std::jthread([&] {
      shared.workspaceLock->write([&](const cursiv::CancellationToken& token) {
        const std::string_view changed[] = {edited};
        cut = true;  // unless the update returns
        shared.documentBuilder->update(changed, {}, token);
        // Leaves the generation the time to ask for its next turn.
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
        cut = token.stop_requested();
      });
    });
    // Leaves the edit the time to ask for its turn.
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
  }};
  xsmp::registry(shared).add(std::move(tool));
  root.write("test.xsmptool", "tool 'test-tool'\n");
  for (const std::string name : {"First", "Second"}) {
    root.write(name + "/xsmp.project", "project '" + name
                                           + "'\nsource 'smdl'\ntool "
                                             "'test-tool'\n");
    edited =
        cursiv::pathToFileUri(root.write(name + "/smdl/" + name + ".xsmpcat",
                                         "catalogue " + name + "\n")
                                  .string());
  }
  cursiv::initializeRoot(root.path.string(), shared);

  xsmp::XsmpLanguageServer server(shared);
  const auto report =
      xsmp::customRequest(server, "xsmp/generateAllProjects", nullptr);
  ASSERT_TRUE(editor.joinable());
  editor.join();
  EXPECT_EQ(report.object().at("generatedProjects").array().size(), 2u);
  EXPECT_FALSE(cut);
}

// A project just edited has its generation wait for the analysis, even while
// the build stops at its first state.
TEST(XsmpLanguageServer, AProjectJustEditedIsStillFound) {
  auto world = xsmp::generatorWorkspace();
  auto& shared = world.shared();
  xsmp::ScratchDirectory root;
  const auto project = cursiv::pathToFileUri(
      root.write("xsmp.project", "project 'Demo'\nsource 'smdl'\n").string());
  const auto catalogue = cursiv::pathToFileUri(
      root.write("smdl/Demo.xsmpcat", "catalogue Demo\n").string());
  cursiv::initializeRoot(root.path.string(), shared);
  xsmp::XsmpLanguageServer server(shared);

  std::latch parsed(1);
  const auto slow = shared.documentBuilder->onBuildPhase(
      cursiv::DocumentState::Parsed, [&](auto, const auto&) {
        parsed.count_down();
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
      });
  const std::jthread edit([&] {
    shared.workspaceLock->write([&](const cursiv::CancellationToken& token) {
      const std::string_view changed[] = {project};
      shared.documentBuilder->update(changed, {}, token);
    });
  });
  parsed.wait();
  const auto report = xsmp::customRequest(server, "xsmp/generateProject",
                                          cursiv::JsonValue(catalogue));
  EXPECT_EQ(report.object().at("generatedProjects").array().size(), 1u);
}

// A contribution registered again changes nothing, and still finishes the
// build its write cut.
TEST(XsmpLanguageServer, ARepeatedRegistrationLeavesABuiltWorkspace) {
  auto world = xsmp::generatorWorkspace();
  auto& shared = world.shared();
  xsmp::ScratchDirectory root;
  root.write("test.xsmptool", "tool 'test-tool'\n");
  xsmp::Contribution tool;
  tool.id = "test-tool";
  tool.kind = "tool";
  tool.extensionId = "extension";
  xsmp::registry(shared).add(std::move(tool));
  cursiv::initializeRoot(root.path.string(), shared);
  xsmp::XsmpLanguageServer server(shared);

  shared.workspaceLock->write([&](const cursiv::CancellationToken& token) {
    shared.workspaceLock->cancelWrite();
    shared.documentBuilder->update({}, {}, token);
  });
  const auto report = xsmp::customRequest(
      server, "xsmp/registerContributions",
      xsmp::JsonObject{{"extensionId", "extension"},
                       {"extensionRoot", root.path.string()},
                       {"descriptorPath", "test.xsmptool"},
                       {"handlerPath", "unused"},
                       {"apiVersion", "^2.0.0"}});
  EXPECT_EQ(report.object().at("registered").array().size(), 1u);
  EXPECT_EQ(shared.workspaceLock->publishedState(),
            cursiv::DocumentState::Validated);
}

TEST(XsmpLanguageServer, WatchedFilesKeepAnSmpMirrorInStep) {
  auto world = xsmp::TestWorkspace::withShared<xsmp::XsmpSharedServices>();
  auto& shared = world.shared();
  shared.projectManager = std::make_unique<xsmp::ProjectManager>(shared);
  ASSERT_TRUE(xsmp::registerXsmpServices(shared));
  xsmp::installSmpWorkspaceManager(shared);
  xsmp::ScratchDirectory dir;
  dir.write("xsmp.project", "project 'Mirror' source '.'\n");
  const auto xml = [](std::string_view name) {
    return R"(<Configuration xmlns="http://www.ecss.nl/smp/2025/Smdl/Configuration" Name=")"
           + std::string(name) + R"("/>)";
  };
  const auto source = dir.write("model.smpcfg", xml("First"));
  const auto mirror =
      xsmp::smpMirrorUri(cursiv::pathToFileUri(source.string()));
  cursiv::initializeRoot(dir.path.string(), shared);
  ASSERT_TRUE(shared.documents->hasDocument(mirror));

  xsmp::XsmpLanguageServer server(shared);
  const auto watched = [&](const std::filesystem::path& file,
                           cursiv::lsp::FileChangeType type) {
    cursiv::lsp::DidChangeWatchedFilesParams params;
    params.changes.push_back(
        {.uri = cursiv::pathToFileUri(file.string()), .type = type});
    server.didChangeWatchedFiles(params);
    // Served behind the write the notification queued.
    shared.workspaceLock->read([] {}, cursiv::kNoCancel);
  };
  const auto mirrored = [&] {
    const auto document = shared.documents->getDocument(mirror);
    return document ? std::string(document->textDocument().getText())
                    : std::string{};
  };

  // Its XML source changes.
  EXPECT_NE(mirrored().find("First"), std::string::npos);
  dir.write("model.smpcfg", xml("Second"));
  watched(source, cursiv::lsp::FileChangeType::Changed);
  EXPECT_NE(mirrored().find("Second"), std::string::npos);

  // A native file beside it takes its place, and gives it back when it goes.
  const auto native = dir.write("model.xsmpcfg", "configuration Native\n");
  watched(native, cursiv::lsp::FileChangeType::Created);
  EXPECT_FALSE(shared.documents->hasDocument(mirror));
  std::filesystem::remove(native);
  watched(native, cursiv::lsp::FileChangeType::Deleted);
  EXPECT_TRUE(shared.documents->hasDocument(mirror));

  // Its XML source goes, then comes back.
  std::filesystem::remove(source);
  watched(source, cursiv::lsp::FileChangeType::Deleted);
  EXPECT_FALSE(shared.documents->hasDocument(mirror));
  dir.write("model.smpcfg", xml("Third"));
  watched(source, cursiv::lsp::FileChangeType::Created);
  EXPECT_NE(mirrored().find("Third"), std::string::npos);

  // Something else that goes changes nothing.
  std::filesystem::remove(dir.path / "other.txt");
  watched(dir.path / "other.txt", cursiv::lsp::FileChangeType::Deleted);
  EXPECT_TRUE(shared.documents->hasDocument(mirror));
}

TEST(XsmpLanguageServer, ListsProfilesAndTools) {
  auto world = xsmp::generatorWorkspace();
  xsmp::XsmpLanguageServer server(world.shared());
  const auto report =
      xsmp::customRequest(server, "xsmp/getContributionSummaries", nullptr);
  ASSERT_TRUE(report.isArray());
  EXPECT_EQ(report.array().size(), 6);
}

TEST(XsmpLanguageServer, IssuesKeepTheirCodeInTheirDataAlone) {
  auto world = xsmp::xsmpcatWorkspace();
  const auto result = cursiv::test::validationHelper(
      world.language("xsmpcat"),
      "catalogue c\nnamespace n { struct S {} field Missing x }\n");
  auto missingUuid = false;
  for (const auto& diagnostic : result.diagnostics) {
    if (cursiv::dataCode(diagnostic).empty()) continue;
    missingUuid |= cursiv::dataCode(diagnostic) == xsmp::MissingUuid;
    EXPECT_FALSE(diagnostic.code) << diagnostic.message;
  }
  EXPECT_TRUE(missingUuid);
}
