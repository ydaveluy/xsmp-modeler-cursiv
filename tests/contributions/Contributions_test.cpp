#include <gtest/gtest.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cursiv/utils/UriUtils.hpp>
#include <cursiv/workspace/DocumentBuilder.hpp>
#include <cursiv/workspace/Documents.hpp>
#include <filesystem>
#include <future>
#include <initializer_list>
#include <mutex>
#include <stdexcept>
#include <string>
#include <string_view>
#include <thread>
#include <tuple>
#include <vector>
#include <xsmp/CliWorkspace.hpp>
#include <xsmp/Contributions.hpp>
#include <xsmp/DocumentGenerator.hpp>
#include <xsmp/Json.hpp>
#include <xsmp/ast.hpp>
#include <xsmp/utils/FileWriter.hpp>

#include "support/DiagnosticTestSupport.hpp"
#include "support/Files.hpp"
#include "support/GeneratorTestSupport.hpp"

TEST(Contributions, AliasAndOtherKindAreNotIdempotentCanonicalRegistrations) {
  using namespace xsmp;
  auto shared = xsmp::createXsmpSharedServices();
  xsmp::registerLanguages(*shared);
  xsmp::ScratchDirectory directory;
  for (const auto& id : {std::string("canonical"), std::string("alias")}) {
    Registry registry;
    Contribution existing;
    existing.id = "canonical";
    existing.kind = "tool";
    existing.extensionId = "registry.extension";
    existing.aliases = {"alias"};
    registry.add(std::move(existing));
    xsmp::writeFileIfChanged(directory.path / "candidate.xsmpprofile",
                             "profile '" + id + "'\n");
    const auto result = registry.registerManifestEntries(
        *shared,
        JsonArray{JsonObject{{"extensionId", "registry.extension"},
                             {"extensionRoot", directory.path.string()},
                             {"descriptorPath", "candidate.xsmpprofile"},
                             {"handlerPath", "not-needed"},
                             {"apiVersion", "^2.0.0"}}});
    EXPECT_TRUE(result.object().get("registered").array().empty());
    ASSERT_EQ(result.object().get("failures").array().size(), 1);
    EXPECT_EQ(stringAt(result.object().get("failures").array().front().object(),
                       "phase"),
              "descriptor");
    EXPECT_EQ(registry.get("alias").kind, "tool");
  }
}

TEST(Contributions, OldNamesOfTheBuiltinsResolveAndWarn) {
  for (const auto* line : {"profile 'org.eclipse.xsmp.profile.xsmp-sdk'",
                           "profile 'org.eclipse.xsmp.profile.esa-cdk'",
                           "tool 'org.eclipse.xsmp.tool.python'",
                           "tool 'org.eclipse.xsmp.tool.adoc'",
                           "tool 'org.eclipse.xsmp.tool.smp'"}) {
    auto shared = xsmp::createXsmpSharedServices();
    xsmp::registerLanguages(*shared);
    auto document = shared->documents->createDocument(
        "file:///registry/xsmp.project",
        std::string("project 'Old'\n") + line + "\n", cursiv::kNoCancel);
    cursiv::Document* selected[]{document.get()};
    shared->documentBuilder->build(selected, cursiv::kNoCancel,
                                   {.validation = true});
    auto warned = false;
    for (const auto& diagnostic : document->diagnostics) {
      EXPECT_NE(diagnostic.severity, cursiv::DiagnosticSeverity::Error)
          << line << ": " << diagnostic.message;
      warned = warned || diagnostic.message.starts_with("Deprecated");
    }
    EXPECT_TRUE(warned) << line;
  }
}

TEST(Contributions, NonFileProjectDoesNotDereferenceAnEmptyOutputPath) {
  auto shared = xsmp::createXsmpSharedServices();
  xsmp::registerLanguages(*shared);
  auto document = shared->documents->createDocument(
      "untitled:///registry/xsmp.project", "project 'Virtual'\n",
      cursiv::kNoCancel);
  cursiv::Document* selected[]{document.get()};
  shared->documentBuilder->build(selected, cursiv::kNoCancel,
                                 {.validation = false});
  const auto* project =
      cursiv::ast_cast<xsmp::Project>(document->parseResult.value);
  ASSERT_NE(project, nullptr);
  const auto report =
      xsmp::generateProject(*shared, *project, cursiv::kNoCancel);
  EXPECT_TRUE(report.object().get("generatedProjects").array().empty());
  ASSERT_EQ(report.object().get("failures").array().size(), 1);
  EXPECT_NE(
      xsmp::stringAt(report.object().get("failures").array().front().object(),
                     "message")
          .find("local file URI"),
      std::string::npos);
}

TEST(Contributions, AGenerationWithAnUnknownNameWritesNothing) {
  xsmp::ScratchDirectory directory;
  xsmp::Registry registry;
  xsmp::Contribution tool;
  tool.id = "valid";
  tool.generatedFolders = {"a-gen"};
  tool.generators = {[&](const cursiv::AstNode&, const std::filesystem::path&) {
    xsmp::writeFileIfChanged(directory.path / "a-gen" / "A.txt", "written");
  }};
  registry.add(std::move(tool));
  const xsmp::Catalogue catalogue;
  const xsmp::GenerationGroup group{.directory = directory.path,
                                    .identifiers = {"valid", "unknown"},
                                    .nodes = {&catalogue}};
  EXPECT_THROW(registry.generate(std::span(&group, 1)), std::invalid_argument);
  EXPECT_FALSE(std::filesystem::exists(directory.path / "a-gen"));
}

TEST(Contributions, AGeneratedOrTrackedFolderStaysInsideTheOutput) {
  for (const auto* folder : {"", ".", "./", "..", "../x", "a/../..", "a/..",
                             "/etc", "/", ".xsmp", ".XSMP/list"}) {
    for (const auto tracked : {false, true}) {
      xsmp::Registry registry;
      xsmp::Contribution tool;
      tool.id = "tool";
      if (tracked)
        tool.trackedFolders = {
            {.generator = "g", .output = "o", .folder = folder}};
      else
        tool.generatedFolders = {folder};
      EXPECT_THROW(registry.add(std::move(tool)), std::invalid_argument)
          << folder;
    }
  }
  xsmp::Registry registry;
  xsmp::Contribution tool;
  tool.id = "tool";
  tool.trackedFolders = {{.generator = "", .output = "o", .folder = "f"}};
  EXPECT_THROW(registry.add(std::move(tool)), std::invalid_argument);
}

namespace {

// A project on disk with one tool that this test defines, whose generator is
// `generate`.
struct GeneratingProject {
  xsmp::ScratchDirectory directory;
  std::unique_ptr<xsmp::XsmpSharedCoreServices> shared =
      xsmp::createXsmpSharedServices();
  const xsmp::Project* project = nullptr;

  explicit GeneratingProject(xsmp::Generator generate,
                             std::vector<xsmp::TrackedFolder> tracked = {}) {
    xsmp::registerLanguages(*shared);
    xsmp::Contribution tool;
    tool.id = "test-tool";
    tool.generatedFolders = {"test-gen"};
    tool.trackedFolders = std::move(tracked);
    tool.generators = {std::move(generate)};
    xsmp::registry(*shared).add(std::move(tool));
    (void)directory.write("xsmp.project",
                          "project 'Generating'\nsource 'src'\ntool "
                          "'test-tool'\n");
    (void)directory.write("src/model.xsmpcat", "catalogue Model\n");
    (void)directory.write("descriptor.xsmptool", "tool 'test-tool'\n");
    cursiv::initializeRoot(directory.path.string(), *shared);
    const auto document = shared->documents->getDocument(
        cursiv::pathToFileUri((directory.path / "xsmp.project").string()));
    project = cursiv::ast_cast<xsmp::Project>(document->parseResult.value);
  }

  // Generates, and returns the failure it reports, if any.
  [[nodiscard]] std::string generate() const {
    const auto report =
        xsmp::generateProject(*shared, *project, cursiv::kNoCancel);
    const auto& failures = report.object().get("failures").array();
    return failures.empty()
               ? std::string{}
               : xsmp::stringAt(failures.front().object(), "message");
  }

  [[nodiscard]] bool exists(std::string_view relative) const {
    return std::filesystem::exists(directory.path / relative);
  }
};

const xsmp::TrackedFolder python{
    .generator = "gen", .output = "out", .folder = "python"};

}  // namespace

// The list is written as the other XSMP tools write it, and a renamed file
// leaves: only what generation listed, never the files of the user.
TEST(Contributions, ATrackedFolderRemovesWhatGenerationNoLongerWrites) {
  std::string name = "first";
  GeneratingProject state(
      [&](const cursiv::AstNode&, const std::filesystem::path& output) {
        xsmp::writeFileIfChanged(output / "python" / name / "__init__.py",
                                 "generated");
        xsmp::writeFileIfMissing(output / "python" / "stub.py", "stub");
      },
      {python});
  (void)state.directory.write("python/user.py", "user code");
  (void)state.directory.write("python/older/__init__.py", "not listed");
  ASSERT_EQ(state.generate(), "");
  EXPECT_EQ(
      xsmp::readFile(state.directory.path / ".xsmp/generated-files.json"),
      R"({"version":1,"outputs":[{"owner":"test-tool/gen","output":"out",)"
      R"("directory":"python","files":["first/__init__.py"]}]})"
      "\n");

  name = "second";
  ASSERT_EQ(state.generate(), "");
  EXPECT_FALSE(state.exists("python/first/__init__.py"));
  EXPECT_TRUE(state.exists("python/second/__init__.py"));
  EXPECT_TRUE(state.exists("python/user.py"));
  EXPECT_TRUE(state.exists("python/stub.py"));
  EXPECT_TRUE(state.exists("python/older/__init__.py"));
  EXPECT_NE(xsmp::readFile(state.directory.path / ".xsmp/generated-files.json")
                .find(R"("files":["second/__init__.py"])"),
            std::string::npos);
}

// A listed file that the user now owns stays, and leaves the list.
TEST(Contributions, AFileOfTheUserLeavesTheList) {
  auto mine = false;
  GeneratingProject state(
      [&](const cursiv::AstNode&, const std::filesystem::path& output) {
        const auto path = output / "python" / "shared.py";
        if (mine)
          xsmp::writeFileIfMissing(path, "stub");
        else
          xsmp::writeFileIfChanged(path, "generated");
      },
      {python});
  ASSERT_EQ(state.generate(), "");
  mine = true;
  ASSERT_EQ(state.generate(), "");
  EXPECT_TRUE(state.exists("python/shared.py"));
  EXPECT_EQ(xsmp::readFile(state.directory.path / ".xsmp/generated-files.json"),
            "{\"version\":1,\"outputs\":[]}\n");
}

// A list that cannot be read removes nothing, and is written anew.
TEST(Contributions, AnUnreadableListRemovesNothing) {
  GeneratingProject state(
      [&](const cursiv::AstNode&, const std::filesystem::path& output) {
        xsmp::writeFileIfChanged(output / "python" / "new.py", "generated");
      },
      {python});
  (void)state.directory.write(
      ".xsmp/generated-files.json",
      R"({"version":2,"outputs":[{"owner":"test-tool/gen","output":"out",)"
      R"("directory":"python","files":["old.py"]}]})");
  (void)state.directory.write("python/old.py", "listed in an unknown version");
  ASSERT_EQ(state.generate(), "");
  EXPECT_TRUE(state.exists("python/old.py"));
  EXPECT_NE(xsmp::readFile(state.directory.path / ".xsmp/generated-files.json")
                .find(R"("version":1)"),
            std::string::npos);
}

// As the other XSMP tools do.
TEST(Contributions, NothingTrackedWritesNoList) {
  GeneratingProject state(
      [&](const cursiv::AstNode&, const std::filesystem::path&) {}, {python});
  ASSERT_EQ(state.generate(), "");
  EXPECT_FALSE(state.exists(".xsmp"));
}

TEST(Contributions, ATrackedFolderInAGeneratedFolderIsRefused) {
  GeneratingProject state(
      [&](const cursiv::AstNode&, const std::filesystem::path&) {},
      {{.generator = "gen", .output = "out", .folder = "test-gen/python"}});
  EXPECT_NE(state.generate().find("is in a generated folder"),
            std::string::npos);
}

TEST(Contributions, AFailedGenerationKeepsThePreviousFiles) {
  GeneratingProject state(
      [](const cursiv::AstNode&, const std::filesystem::path&) {
        throw std::runtime_error("generation failure");
      });
  (void)state.directory.write("test-gen/previous.txt", "previous");
  const auto report =
      xsmp::generateProject(*state.shared, *state.project, cursiv::kNoCancel);
  ASSERT_EQ(report.object().get("failures").array().size(), 1);
  EXPECT_EQ(xsmp::readFile(state.directory.path / "test-gen/previous.txt"),
            "previous");
}

TEST(Contributions, AGenerationCancelledBeforeItStartsKeepsThePreviousFiles) {
  auto generated = false;
  GeneratingProject state(
      [&](const cursiv::AstNode&, const std::filesystem::path&) {
        generated = true;
      });
  (void)state.directory.write("test-gen/previous.txt", "previous");
  std::stop_source source;
  source.request_stop();
  EXPECT_THROW((void)xsmp::generateProject(*state.shared, *state.project,
                                           source.get_token()),
               cursiv::OperationCancelled);
  EXPECT_FALSE(generated);
  EXPECT_EQ(xsmp::readFile(state.directory.path / "test-gen/previous.txt"),
            "previous");
}

TEST(Contributions, AGenerationThatHasStartedGoesToItsEnd) {
  std::stop_source source;
  GeneratingProject state(
      [&](const cursiv::AstNode&, const std::filesystem::path&) {
        source.request_stop();
      });
  (void)state.directory.write("test-gen/previous.txt", "previous");
  const auto report =
      xsmp::generateProject(*state.shared, *state.project, source.get_token());
  EXPECT_EQ(report.object().get("generatedProjects").array().size(), 1u);
  EXPECT_FALSE(
      std::filesystem::exists(state.directory.path / "test-gen/previous.txt"));
}

TEST(Contributions, ASuccessfulGenerationRemovesOnlyWhatItDidNotProduce) {
  GeneratingProject state([](const cursiv::AstNode& node,
                             const std::filesystem::path& output) {
    if (cursiv::ast_cast<const xsmp::Catalogue>(&node))
      xsmp::writeFileIfChanged(output / "test-gen/kept/produced.txt", "new");
  });
  const auto folder = state.directory.path / "test-gen";
  (void)state.directory.write("test-gen/stale.txt", "stale");
  (void)state.directory.write("test-gen/old/deep/stale.txt", "stale");
  (void)state.directory.write("outside/stale.txt", "user file");
  const auto report =
      xsmp::generateProject(*state.shared, *state.project, cursiv::kNoCancel);
  ASSERT_EQ(report.object().get("generatedProjects").array().size(), 1);
  EXPECT_EQ(xsmp::readFile(folder / "kept/produced.txt"), "new");
  EXPECT_FALSE(std::filesystem::exists(folder / "stale.txt"));
  EXPECT_FALSE(std::filesystem::exists(folder / "old"));
  EXPECT_EQ(xsmp::readFile(state.directory.path / "outside/stale.txt"),
            "user file");
}

TEST(Contributions, NestedSmpErrorsFollowProjectDependencies) {
  xsmp::ScratchDirectory directory;
  xsmp::writeFileIfChanged(directory.path / "nested" / "xsmp.project",
                           "project 'Inner' source 'smdl'\n");
  const auto broken = directory.path / "nested" / "smdl" / "broken.smpcat";
  xsmp::writeFileIfChanged(broken, "<Catalogue>");
  for (const bool dependsOnInner : {false, true}) {
    SCOPED_TRACE(dependsOnInner);
    auto shared = xsmp::createXsmpSharedServices();
    xsmp::registerLanguages(*shared);
    const auto descriptor = directory.path / "xsmp.project";
    xsmp::writeFileIfChanged(
        descriptor, dependsOnInner
                        ? "project 'Outer' source '.' dependency 'Inner'\n"
                        : "project 'Outer' source '.'\n");
    cursiv::initializeRoot(directory.path.string(), *shared);
    const auto document = shared->documents->getDocument(
        cursiv::pathToFileUri(descriptor.string()));
    ASSERT_NE(document, nullptr);
    const auto* project =
        cursiv::ast_cast<xsmp::Project>(document->parseResult.value);
    ASSERT_NE(project, nullptr);
    const auto errors = xsmp::projectSourceErrors(*shared, *project);
    ASSERT_EQ(errors.size(), dependsOnInner ? 1u : 0u);
    if (dependsOnInner)
      EXPECT_EQ(errors.front().first, cursiv::pathToFileUri(broken.string()));
    const auto report =
        xsmp::generateProject(*shared, *project, cursiv::kNoCancel);
    EXPECT_EQ(report.object().get("generatedProjects").array().size(),
              dependsOnInner ? 0u : 1u);
    EXPECT_EQ(report.object().get("skippedProjects").array().size(),
              dependsOnInner ? 1u : 0u);
  }
}

TEST(Contributions, ReportsSmpWarningsOfVisibleSourcesOnly) {
  auto shared = xsmp::createXsmpSharedServices();
  xsmp::registerLanguages(*shared);
  xsmp::ScratchDirectory directory;
  xsmp::writeFileIfChanged(directory.path / "App/xsmp.project",
                           "project 'App' source 'smdl'\n");
  xsmp::writeFileIfChanged(directory.path / "Other/xsmp.project",
                           "project 'Other' source 'smdl'\n");
  xsmp::writeFileIfChanged(
      directory.path / "Other/smdl/plan.smpsed",
      R"(<Schedule xmlns="http://www.ecss.nl/smp/2025/Smdl/Schedule" Name="Plan" xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance"><Task Name="Main"><Activity xsi:type="Schedule:Unknown"/></Task></Schedule>)");
  cursiv::initializeRoot(directory.path.string(), *shared);
  const auto project = [&](const char* name) {
    const auto document = shared->documents->getDocument(cursiv::pathToFileUri(
        (directory.path / name / "xsmp.project").string()));
    return cursiv::ast_cast<xsmp::Project>(document->parseResult.value);
  };
  EXPECT_TRUE(xsmp::projectSourceWarnings(*shared, *project("App")).empty());
  EXPECT_EQ(xsmp::projectSourceWarnings(*shared, *project("Other")).size(), 1);
}

using namespace xsmp;

TEST(Contributions, RepeatedNamesWithinOneContributionAreIdempotent) {
  Registry registry;
  Contribution tool;
  tool.id = "aliased";
  tool.aliases = {"same-alias", "same-alias", "aliased", ""};
  tool.deprecatedAliases = {"legacy", "legacy"};
  registry.add(std::move(tool));
  EXPECT_EQ(registry.get("same-alias").id, "aliased");
  EXPECT_EQ(registry.get("legacy").id, "aliased");
  EXPECT_EQ(registry.resolve(""), nullptr);
  Contribution collision;
  collision.id = "other";
  collision.aliases = {"same-alias"};
  EXPECT_THROW(registry.add(std::move(collision)), std::invalid_argument);
}

TEST(Contributions, RegistryResolvesAliasesAndRejectsDuplicateIds) {
  xsmp::Registry registry;
  registry.add({.id = "native",
                .label = "Native",
                .aliases = {"legacy"},
                .generators = {},
                .kind = {}});
  EXPECT_EQ(registry.get("legacy").id, "native");
  EXPECT_THROW(registry.get("missing"), std::invalid_argument);
  EXPECT_THROW(registry.add({"other", "Other", {"legacy"}, {}, {}}),
               std::invalid_argument);
  EXPECT_THROW(registry.add({"legacy", "Alias collision", {}, {}, {}}),
               std::invalid_argument);
  EXPECT_THROW(
      registry.add({"third", "Canonical collision", {"native"}, {}, {}}),
      std::invalid_argument);
  EXPECT_THROW(registry.add({"native", "Duplicate", {}, {}, {}}),
               std::invalid_argument);
}

// A host on Windows names a folder in its own spelling, which a WASI worker
// would read as one relative name.

namespace {

// The errors of a catalogue whose `Probe` attaches `property` to a field, in a
// project that selects `profile`, each with the text it underlines.
std::vector<std::string> wrapperErrors(std::string_view profile,
                                       std::string_view type,
                                       std::string_view field,
                                       std::string_view property,
                                       std::string_view extra = {}) {
  auto world = xsmp::generatorWorkspace();
  auto& shared = world.shared();
  const auto name = field.find("output") != field.npos  ? "out_storage"
                    : field.find("input") != field.npos ? "inp_storage"
                                                        : "fea_storage";
  auto project = shared.documents->createDocument(
      "file:///wrappers/xsmp.project",
      "project 'Wrappers' using 'ECSS_SMP_2025' source 'model'"
          + (profile.empty() ? std::string()
                             : " profile '" + std::string(profile) + "'"),
      cursiv::kNoCancel);
  const auto text =
      "catalogue Wrappers namespace wrappers {\n"
      "/** @uuid 86000000-0000-4000-8000-000000000602 */ public struct Pair "
      "{ field Int32 value }\n"
      "/** @uuid 86000000-0000-4000-8000-000000000603 */ public array Values "
      "= Int32[2]\n"
      "/** @uuid 86000000-0000-4000-8000-000000000604 */ @SimpleArray public "
      "array Flat = Int32[2]\n"
      + std::string(extra)
      + "\n/** @uuid 86000000-0000-4000-8000-000000000605 */ public model "
        "Probe"
      + (profile == "tas-mdk" ? " extends TasMdk.Model" : "") + " {\n"
      + "/** Backing storage. */ " + std::string(field) + " field "
      + (type.empty() ? std::string(",") : std::string(type)) + " " + name
      + "\n" + std::string(property) + " property "
      + (type.empty() ? std::string("Int32") : std::string(type))
      + " value -> " + name + "\n} }";
  auto catalogue = shared.documents->createDocument(
      "file:///wrappers/model/Wrappers.xsmpcat", text, cursiv::kNoCancel);
  xsmp::buildDocuments(*shared.documentBuilder, std::vector{project, catalogue},
                       {.validation = true});
  std::vector<std::string> errors;
  for (const auto& diagnostic : catalogue->diagnostics)
    if (diagnostic.severity == cursiv::DiagnosticSeverity::Error)
      errors.push_back(
          diagnostic.message + " @ "
          + text.substr(diagnostic.range.begin,
                        diagnostic.range.end - diagnostic.range.begin));
  return errors;
}

bool aboutWrappers(const std::string& error) {
  return error.find("field wrapper") != std::string::npos;
}

}  // namespace

// A field wrapper of a profile gives its value or a const reference to it, so
// a getter by reference cannot always return it.
TEST(Contributions, AttachedReferencesFitTheFieldWrapper) {
  const std::string temporary =
      "The XSMP SDK field wrapper converts to a value; an attached Property "
      "getter cannot return a reference to it.";
  const std::string readOnly =
      "The XSMP SDK field wrapper provides only a const reference; the "
      "attached Property getter cannot return a non-const reference.";
  const std::string tasTemporary =
      "The TAS MDK field wrapper converts to a value; an attached Property "
      "getter cannot return a reference to it.";

  struct Case {
    std::string_view profile, type, field, property;
    std::string issue;
  };

  for (const auto& [profile, type, field, property, issue] :
       std::initializer_list<Case>{
           {"xsmp-sdk", "Int32", "output", "@ByReference", readOnly},
           {"xsmp-sdk", "Int32", "@Mutable output", "@ByReference", readOnly},
           {"xsmp-sdk", "Int32", "output", "@ByReference @Const(false)",
            readOnly},
           {"xsmp-sdk", "Int32", "output", "@ByReference @Const @ConstGetter",
            ""},
           {"xsmp-sdk", "Int32", "@Forcible", "@ByReference", readOnly},
           {"xsmp-sdk", "Int32", "@Forcible", "@ByReference @Const", ""},
           {"xsmp-sdk", "Int32", "@Failure", "@ByReference", ""},
           {"xsmp-sdk", "Int32", "@Mutable @Failure",
            "@ByReference @ConstGetter", ""},
           {"xsmp-sdk", "Int32", "input", "@ByReference", ""},
           {"xsmp-sdk", "Int32", "@Forcible(false) @Failure(false)",
            "@ByReference", ""},
           {"xsmp-sdk", "Flat", "output", "@ByReference", readOnly},
           {"xsmp-sdk", "Flat", "output", "@ByReference @Const @ConstGetter",
            ""},
           {"xsmp-sdk", "Flat", "@Failure", "@ByReference", ""},
           {"xsmp-sdk", "Values", "output", "@ByReference @Const", temporary},
           {"xsmp-sdk", "Values", "@Mutable output",
            "@ByReference @Const @ConstGetter", temporary},
           {"xsmp-sdk", "Pair", "output", "@ByReference @Const", temporary},
           {"xsmp-sdk", "Pair", "output", "@ByReference", temporary},
           {"xsmp-sdk", "Pair", "@Static output", "@ByReference", ""},
           {"xsmp-sdk", "Values", "", "@ByReference @Const", ""},
           {"xsmp-sdk", "Values", "output", "@ByReference writeOnly", ""},
           {"xsmp-sdk", "Pair", "output", "@ByReference(false)", ""},
           {"tas-mdk", "Int32", "output", "@ByReference", tasTemporary},
           {"tas-mdk", "Int32", "output", "@ByReference @Const", tasTemporary},
           {"tas-mdk", "Int32", "input", "@ByReference @Const @ConstGetter",
            tasTemporary},
           {"tas-mdk", "Values", "output", "@ByReference @Const", tasTemporary},
           {"tas-mdk", "Flat", "output", "@ByReference @Const", tasTemporary},
           {"tas-mdk", "Pair", "@Mutable input",
            "@ByReference @Const @ConstGetter", tasTemporary},
           {"tas-mdk", "Int32", "@Static output", "@ByReference", ""},
           {"tas-mdk", "Pair", "", "@ByReference @Const", ""},
           {"tas-mdk", "Values", "output", "@ByReference writeOnly", ""},
           {"tas-mdk", "Int32", "output", "@ByReference(false)", ""},
           {"", "Values", "output", "@ByReference @Const", ""},
           {"esa-cdk", "Values", "output", "@ByReference @Const", ""}}) {
    SCOPED_TRACE(std::string(profile) + ": " + std::string(type) + " "
                 + std::string(field) + " / " + std::string(property));
    auto errors = wrapperErrors(profile, type, field, property);
    std::erase_if(errors,
                  [](const auto& error) { return !aboutWrappers(error); });
    if (issue.empty()) {
      EXPECT_EQ(errors, std::vector<std::string>{});
    } else {
      ASSERT_EQ(errors.size(), 1u);
      EXPECT_TRUE(errors.front().starts_with(issue + " @ "));
      EXPECT_TRUE(errors.front().ends_with("_storage"));
    }
  }
  // While editing, the field type is cyclic, missing or unresolved.
  for (const auto* profile : {"xsmp-sdk", "tas-mdk"}) {
    SCOPED_TRACE(profile);
    const auto cyclic =
        wrapperErrors(profile, "Cycle", "", "@ByReference @Const",
                      "/** @uuid 86000000-0000-4000-8000-000000000606 */ "
                      "public array Cycle = Cycle[1]");
    EXPECT_TRUE(std::ranges::any_of(cyclic, [](const auto& error) {
      return error.starts_with("Recursive Array Type.");
    }));
    EXPECT_FALSE(std::ranges::any_of(cyclic, aboutWrappers));
    for (const auto* type : {"", "UnknownType"}) {
      const auto errors =
          wrapperErrors(profile, type, "output", "@ByReference");
      EXPECT_FALSE(errors.empty());
      EXPECT_FALSE(std::ranges::any_of(errors, aboutWrappers));
    }
  }
}

// SMP XML gives each attribute type a default, which the smp tool asks for.
TEST(Contributions, SmpToolAsksForAttributeDefaults) {
  for (const auto& [tool, value, warned] :
       {std::tuple{true, "", true}, std::tuple{false, "", false},
        std::tuple{true, " = false", false}}) {
    SCOPED_TRACE(std::string(tool ? "smp" : "none") + value);
    auto world = xsmp::generatorWorkspace();
    auto& shared = world.shared();
    auto project = shared.documents->createDocument(
        "file:///attributes/xsmp.project",
        std::string("project 'Attributes' using 'ECSS_SMP_2025' source 'src'")
            + (tool ? " tool 'smp'" : ""),
        cursiv::kNoCancel);
    auto catalogue = shared.documents->createDocument(
        "file:///attributes/src/Attributes.xsmpcat",
        std::string("catalogue Attributes namespace ns {\n"
                    "/** @uuid 33000000-0000-4000-8000-000000000001\n"
                    " * @usage Model */ public attribute Bool Tag")
            + value
            + "\n/** @uuid 33000000-0000-4000-8000-000000000002 */ @Tag(true) "
              "public model Model {} }", cursiv::kNoCancel);
    xsmp::buildDocuments(*shared.documentBuilder,
                         std::vector{project, catalogue}, {.validation = true});
    for (const auto& d : catalogue->diagnostics)
      EXPECT_NE(d.severity, cursiv::DiagnosticSeverity::Error) << d.message;
    EXPECT_EQ(std::ranges::count_if(catalogue->diagnostics,
                                    [](const auto& d) {
                                      return d.severity
                                                 == cursiv::DiagnosticSeverity::
                                                     Warning
                                             && d.message
                                                    == "SMP export requires a "
                                                       "default value for "
                                                       "attribute types.";
                                    }),
              warned ? 1 : 0);
  }
}
