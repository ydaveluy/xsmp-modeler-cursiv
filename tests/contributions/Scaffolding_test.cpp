#include <cursiv/utils/UriUtils.hpp>
#include <cursiv/workspace/Documents.hpp>
#include <filesystem>
#include <string>
#include <tuple>
#include <vector>
#include <xsmp/CliWorkspace.hpp>
#include <xsmp/Contributions.hpp>
#include <xsmp/DocumentGenerator.hpp>
#include <xsmp/Json.hpp>
#include <xsmp/ProjectCreation.hpp>
#include <xsmp/ast.hpp>
#include <xsmp/utils/FileWriter.hpp>

#include "support/GeneratorTestSupport.hpp"
#include "support/GoldenTree.hpp"

namespace {

struct ScaffoldCase {
  std::string folder, projectName, profile;
  std::vector<std::string> tools;
};

class ScaffoldGolden : public ::testing::TestWithParam<ScaffoldCase> {};

}  // namespace

// A new project, whole, from each selection.
TEST_P(ScaffoldGolden, MatchesItsTree) {
  const auto& scaffold = GetParam();
  const xsmp::PinnedGenerationStamp pinned;
  const auto shared = xsmp::createXsmpSharedServices();
  xsmp::registerLanguages(*shared);
  xsmp::registerTasMdk(*shared);
  const xsmp::ScratchDirectory directory;
  const auto project = directory.path / scaffold.projectName;
  xsmp::createProject(xsmp::registry(*shared),
                      {.projectName = scaffold.projectName,
                       .projectDir = project,
                       .selectedProfileId = scaffold.profile,
                       .selectedToolIds = scaffold.tools});
  xsmp::expectMatchesGolden(project, std::filesystem::path(XSMP_FIXTURES_DIR)
                                         / "generator/scaffolds"
                                         / scaffold.folder / "expected");
}

INSTANTIATE_TEST_SUITE_P(
    Selections, ScaffoldGolden,
    ::testing::Values(
        ScaffoldCase{"no-profile", "Plain", "", {}},
        ScaffoldCase{"esa-cdk", "Mission", "esa-cdk", {}},
        // The name of the library, and of the Python test, are its identifier.
        ScaffoldCase{"tas-mdk", "My-Proj.1", "tas-mdk", {}},
        ScaffoldCase{
            "xsmp-sdk", "project-name", "xsmp-sdk", {"python", "adoc", "smp"}}),
    [](const ::testing::TestParamInfo<ScaffoldCase>& info) {
      auto name = info.param.folder;
      std::ranges::replace(name, '-', '_');
      return name;
    });

// The Python test goes in the package the Python tool writes, whose name keeps
// clear of the keywords of Python, and loads the library of the project.
TEST(Scaffolding, PythonTestsGoInTheGeneratedPackage) {
  for (const auto& [name, library, package] :
       {std::tuple{"None", "None", "_None"},
        std::tuple{"from", "from", "_from"},
        std::tuple{"mission-demo", "mission_demo", "mission_demo"},
        std::tuple{"class", "class_", "class_"}}) {
    SCOPED_TRACE(name);
    const xsmp::ScratchDirectory directory;
    const auto project = directory.path / name;
    const auto shared = xsmp::createXsmpSharedServices();
    xsmp::registerLanguages(*shared);
    xsmp::createProject(xsmp::registry(*shared),
                        {.projectName = name,
                         .projectDir = project,
                         .selectedToolIds = {"python"}});
    cursiv::initializeRoot(project.string(), *shared);
    const auto document = shared->documents->getDocument(
        cursiv::pathToFileUri((project / "xsmp.project").string()));
    ASSERT_TRUE(document);
    const auto report = xsmp::generateProject(
        *shared, *cursiv::ast_cast<xsmp::Project>(document->parseResult.value),
        cursiv::kNoCancel);
    EXPECT_TRUE(report.object().get("failures").array().empty());
    const auto folder = project / "python" / package;
    EXPECT_TRUE(std::filesystem::exists(folder / "__init__.py"));
    const auto test =
        xsmp::readFile(folder / ("test_" + std::string(library) + ".py"));
    EXPECT_NE(test.find("import " + std::string(package) + "\n"),
              std::string::npos);
    EXPECT_NE(test.find("sim.LoadLibrary(\"" + std::string(library) + "\")"),
              std::string::npos);
  }
}

TEST(Scaffolding, ScaffoldsPreserveUserFiles) {
  xsmp::ToolFixture fixture;
  xsmp::writeFileIfChanged(fixture.directory / "CMakeLists.txt", "user code\n");
  xsmp::scaffoldXsmpSdkProject(fixture.directory, "project-name");
  EXPECT_EQ(fixture.read("CMakeLists.txt"), "user code\n");
}
