#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cctype>
#include <cursiv/utils/UriUtils.hpp>
#include <cursiv/workspace/DocumentBuilder.hpp>
#include <filesystem>
#include <format>
#include <fstream>
#include <initializer_list>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <tuple>
#include <vector>
#include <xsmp/Contributions.hpp>
#include <xsmp/ast.hpp>
#include <xsmp/references/QualifiedName.hpp>
#include <xsmp/smp/SmpService.hpp>

#include "support/Files.hpp"
#include "support/GoldenTree.hpp"
#include "tools/smp/SmpWorld.hpp"

// A case of `tests/fixtures/generator/smp-import/<case>/` holds one of two
// forms:
//   input/*.smp*        Each XML document is imported to the same place in
//                       `expected`.
//   input/smdl/*.xsmp*  Both steps: each native document is exported to
//                       `smdl-gen`, and each XML is imported to `imported`.
//                       Exporting what was imported must give the same XML.
//
// A case also checks what a tree cannot show: the warnings of each import, and
// that the imported documents parse and validate.

namespace {

using std::filesystem::path;

const path& importCases() {
  static const auto folder =
      path(XSMP_FIXTURES_DIR) / "generator" / "smp-import";
  return folder;
}

// What each import warns of, by its path in `smp-import`. Any other import
// warns of nothing. `__ROOT__` stands for the input folder of the case.
const std::map<std::string, std::vector<std::string>>& expectedWarnings() {
  static const std::map<std::string, std::vector<std::string>> warnings{
      {"assemblies/invocations.smpasb",
       {"Unsupported assembly invocation type 'Assembly:CustomInvocation'.",
        "Missing model implementation; using placeholder string "
        "implementation.",
        "Could not resolve assembly reference 'missing/dep.smpasb'; using "
        "'dep'.",
        "Could not resolve assembly configuration 'configs/cfg.smpcfg'; using "
        "'cfg'.",
        "Could not resolve assembly link base 'links/demo.smplnk'; using "
        "'demo'."}},
      {"assemblies/unknown.smpasb",
       {"Unsupported assembly invocation type 'Assembly:CustomInvocation'.",
        "Missing model implementation; using placeholder string "
        "implementation."}},
      {"catalogue-members/parameters.smpcat",
       {"Parameter default 'new int(3)' is not representable in XSMP and was "
        "discarded."}},
      {"catalogue-members/realization.smpcat",
       {"Realization 'logger' of 'M' is not representable in XSMP and was "
        "discarded."}},
      {"catalogue-values/numbers.smpcat",
       {"The value '-INF' is not representable in XSMP and was replaced by "
        "0."}},
      {"catalogue-values/start_index.smpcat",
       {"Catalogue array default value StartIndex='1' is not representable in "
        "XSMP and was discarded."}},
      {"configuration-values/numbers.smpcfg",
       {"The value 'INF' is not representable in XSMP and was replaced by 0.",
        "The value 'NaN' is not representable in XSMP and was replaced by 0."}},
      {"dependency-ambiguous/main.smpcat",
       {"Multiple SMP files match external field type href "
        "'dependency.smpcat': '__ROOT__/a/dependency.smpcat', "
        "'__ROOT__/b/dependency.smpcat'. Not selecting one."}},
      // Several files match, in the order of their paths. `smdl-gen` is
      // ignored.
      {"dependency-walk/inbox/main.smpcat",
       {"Multiple SMP files match external field type href 'd.smpcat': "
        "'__ROOT__/deps/one/d.smpcat', '__ROOT__/deps/two/d.smpcat'. Not "
        "selecting one."}},
      {"links/demo.smplnk",
       {"Unsupported link type 'LinkBase:CustomLink'; importing as field "
        "link."}},
      {"missing-names/missing.smpasb",
       {"Missing model implementation; using placeholder string "
        "implementation."}},
      {"schedule-task-title/main.smpsed",
       {"Could not resolve external task reference id 'Hidden/MissingTask' "
        "from 'external.smpsed#Hidden/MissingTask'; falling back to title or "
        "fragment text."}},
      {"schedules/boot_flow.smpsed",
       {"Unsupported schedule activity type 'Schedule:CustomActivity'.",
        "Unsupported schedule event type 'Schedule:CustomEvent'."}},
      {"schedules/unknown.smpsed",
       {"Unsupported schedule activity type 'Schedule:CustomActivity'.",
        "Unsupported schedule event type 'Schedule:CustomEvent'."}},
  };
  return warnings;
}

// The imported documents that do not validate, by their path in `smp-import`,
// and why.
const std::map<std::string, std::string>& documentsWithErrors() {
  constexpr auto nothingBehindTheNames =
      "It names documents that this case leaves out, to show the warnings.";
  constexpr auto ambiguous =
      "Two documents have the same name, to show that none is selected.";
  constexpr auto placeholder =
      "The XML leaves out a name, which a placeholder stands for.";
  constexpr auto referenceDocument =
      "A reference document, written without the catalogue it refers to.";
  static const std::map<std::string, std::string> documents{
      {"assemblies/invocations.xsmpasb", nothingBehindTheNames},
      {"assemblies/unknown.xsmpasb",
       "The XML configures a root model whose implementation is missing."},
      {"catalogue-members/no_value.xsmpcat",
       "The XML has a constant without its value, and nothing is made up."},
      {"dependency-ambiguous/a/dependency.xsmpcat", ambiguous},
      {"dependency-ambiguous/b/dependency.xsmpcat", ambiguous},
      {"dependency-ambiguous/main.xsmpcat", ambiguous},
      {"dependency-walk/deps/one/d.xsmpcat", ambiguous},
      {"dependency-walk/deps/two/d.xsmpcat", ambiguous},
      {"dependency-walk/deps/two/e.xsmpcat", ambiguous},
      {"dependency-walk/inbox/main.xsmpcat", ambiguous},
      {"dependency-walk/smdl-gen/f.xsmpcat", ambiguous},
      {"missing-names/missing.xsmpasb", placeholder},
      {"missing-names/missing.xsmpcat", placeholder},
      {"missing-names/missing.xsmpcfg", placeholder},
      {"missing-names/missing.xsmplnk", placeholder},
      {"missing-names/missing.xsmpsed", placeholder},
      {"reference-documents/test.xsmpasb", referenceDocument},
      {"reference-documents/test.xsmpcat",
       "This catalogue holds invalid constructs on purpose."},
      {"reference-documents/test.xsmpcfg", referenceDocument},
      {"reference-documents/test.xsmplnk", referenceDocument},
      {"reference-documents/test.xsmpsed", referenceDocument},
      {"schedule-task-title/main.xsmpsed", nothingBehindTheNames},
  };
  return documents;
}

std::vector<std::string> goldenImportCases() {
  std::vector<std::string> cases;
  for (const auto& entry : std::filesystem::directory_iterator(importCases()))
    if (entry.is_directory()) cases.push_back(entry.path().filename().string());
  std::ranges::sort(cases);
  return cases;
}

bool isImportableXml(const path& file) {
  const auto extension = file.extension().string();
  return extension.starts_with(".smp") && extension != ".smppkg";
}

// Imports each XML document under `from` to the same place under `to`.
void importTree(const path& from, const path& to, std::string_view label,
                const path& root) {
  std::vector<path> documents;
  for (const auto& entry : std::filesystem::recursive_directory_iterator(from))
    if (entry.is_regular_file() && isImportableXml(entry.path()))
      documents.push_back(entry.path());
  std::ranges::sort(documents);
  for (const auto& document : documents) {
    const auto relative = document.lexically_relative(from);
    const auto name = std::string(label) + "/" + relative.generic_string();
    const auto imported =
        xsmp::renderImportedDocument(document, {.searchRoots = {from}});
    auto output = to / relative;
    output.replace_extension(imported.outputPath.extension());
    std::filesystem::create_directories(output.parent_path());
    std::ofstream(output, std::ios::binary) << imported.content;

    std::vector<std::string> expected;
    if (const auto found = expectedWarnings().find(name);
        found != expectedWarnings().end())
      expected = found->second;
    // A warning names a file by its path on the system, with its separators.
    for (auto& warning : expected)
      for (auto at = warning.find("__ROOT__/"); at != warning.npos;
           at = warning.find("__ROOT__/", at)) {
        const auto end = warning.find('\'', at);
        const auto file =
            (root / warning.substr(at + 9, end - at - 9)).make_preferred();
        warning.replace(at, end - at, file.string());
      }
    EXPECT_EQ(imported.warnings, expected) << name;
  }
}

// The errors that validation gives for `document`, one per line.
std::string errorsOf(const cursiv::Document& document) {
  std::string errors;
  for (const auto& diagnostic : document.diagnostics)
    if (diagnostic.severity == cursiv::DiagnosticSeverity::Error)
      errors += diagnostic.message + "\n";
  return errors;
}

// The project of an imported tree, with its documents validated.
struct ImportedProject {
  xsmp::ScratchDirectory scratch;
  path root = scratch.path / "imported";
  std::vector<cursiv::Document*> documents;
  std::unique_ptr<xsmp::GoldenWorkspace> workspace;

  ImportedProject(const path& tree, std::string_view standard) {
    std::filesystem::create_directories(root);
    std::filesystem::copy(tree, root / "smdl",
                          std::filesystem::copy_options::recursive);
    std::ofstream(root / "xsmp.project", std::ios::binary)
        << "project 'imported' using '" << standard << "'\nsource 'smdl'\n";
    workspace = std::make_unique<xsmp::GoldenWorkspace>(root);
    auto& shared = *workspace->shared;
    documents = xsmp::projectDocuments(shared, *workspace->project, true);
    for (auto* document : documents)
      if (document->state >= cursiv::DocumentState::IndexedReferences)
        shared.documentBuilder->resetToState(
            *document, cursiv::DocumentState::IndexedReferences);
    shared.documentBuilder->build(documents, cursiv::kNoCancel,
                                  {.validation = true});
  }

  // The path of `document` in the imported tree. URIs are compared, where a
  // drive letter has one case.
  std::string relative(const cursiv::Document& document) const {
    return cursiv::relativeUri(cursiv::pathToFileUri((root / "smdl").string()),
                               document.uri);
  }
};

// Each imported document parses, and validates unless it is listed.
void expectValidDocuments(const ImportedProject& project,
                          std::string_view label, std::string_view folder) {
  for (const auto* document : project.documents) {
    if (!cursiv::ast_cast<const xsmp::Document>(document->parseResult.value))
      continue;
    const auto name = std::string(label) + "/" + std::string(folder)
                      + project.relative(*document);
    EXPECT_TRUE(document->parseResult.accepted) << name;
    const auto errors = errorsOf(*document);
    if (documentsWithErrors().contains(name))
      EXPECT_FALSE(errors.empty()) << name
                                   << " validates: remove it from the "
                                      "list";
    else
      EXPECT_EQ(errors, "") << name;
  }
}

// The standard that the XML of a case is written for. A custom namespace says
// nothing, and gets the latest.
std::string standardOfXml(const path& input) {
  for (const auto& entry : std::filesystem::recursive_directory_iterator(input))
    if (entry.is_regular_file()
        && xsmp::readFile(entry.path()).find("smp/2019/Smdl/")
               != std::string::npos)
      return "ECSS_SMP_2020";
  return "ECSS_SMP_2025";
}

// Text to XML, and XML back to text, with the same XML from what was imported.
void expectRoundTrip(const std::string& name) {
  xsmp::expectGoldenCase(
      importCases() / name,
      [&](xsmp::GoldenWorkspace& workspace, const path& output) {
        const std::vector<std::string> smp{"smp"};
        xsmp::registry(*workspace.shared)
            .generateBatch(workspace.nodes(), output, smp);
        importTree(output / "smdl-gen", output / "imported", name + "/smdl-gen",
                   output / "smdl-gen");
        const ImportedProject back(output / "imported", workspace.standard);
        expectValidDocuments(back, name, "imported/");
        for (const auto* document : back.documents) {
          if (!cursiv::ast_cast<const xsmp::Document>(
                  document->parseResult.value))
            continue;
          auto xml = output / "smdl-gen" / back.relative(*document);
          xml.replace_extension(".smp" + xml.extension().string().substr(5));
          const auto difference = xsmp::describeDifference(
              {{xml.filename().string(), xsmp::readFile(xml)}},
              {{xml.filename().string(), xsmp::exportDocument(*document)}});
          EXPECT_EQ(difference, "")
              << "Exporting what was imported, " << workspace.standard;
        }
      });
}

class SmpImportGolden : public ::testing::TestWithParam<std::string> {};

}  // namespace

TEST_P(SmpImportGolden, MatchesItsTree) {
  const auto& name = GetParam();
  const auto input = importCases() / name / "input";
  if (std::filesystem::exists(input / "smdl")) {
    expectRoundTrip(name);
    return;
  }
  const xsmp::ScratchDirectory output;
  importTree(input, output.path, name, input);
  xsmp::expectMatchesGolden(output.path, importCases() / name / "expected");
  const ImportedProject project(output.path, standardOfXml(input));
  expectValidDocuments(project, name, "");
}

INSTANTIATE_TEST_SUITE_P(
    Cases, SmpImportGolden, ::testing::ValuesIn(goldenImportCases()),
    [](const ::testing::TestParamInfo<std::string>& info) {
      auto name = info.param;
      std::ranges::replace_if(
          name,
          [](char c) { return !std::isalnum(static_cast<unsigned char>(c)); },
          '_');
      return name;
    });

// Rendering says what the document is, and writes nothing.
TEST(SmpImport, RenderingNamesTheKindAndWritesNothing) {
  for (const auto& [extension, kind] :
       {std::pair{".smpcat", "catalogue"},
        std::pair{".smpcfg", "configuration"}, std::pair{".smpasb", "assembly"},
        std::pair{".smplnk", "linkbase"}, std::pair{".smpsed", "schedule"}}) {
    SCOPED_TRACE(extension);
    const xsmp::ScratchDirectory dir;
    const auto input = dir.path / (std::string("test") + extension);
    std::filesystem::copy_file(
        importCases() / "reference-documents/input" / input.filename(), input);
    const auto imported = xsmp::renderImportedDocument(input);
    EXPECT_EQ(imported.kind, kind);
    EXPECT_EQ(imported.outputPath.extension(),
              std::string(".x") + (extension + 1));
    EXPECT_EQ(xsmp::readTree(dir.path).size(), 1);
  }
}

// A `*/` in a description or in metadata would end the doc comment early.
TEST(SmpImport, CommentTerminatorsStayInsideTheComment) {
  const xsmp::ScratchDirectory dir;
  const auto imported = xsmp::renderImportedDocument(dir.write(
      "descriptions.smpcat",
      R"(<Catalogue:Catalogue xmlns:Catalogue="http://www.ecss.nl/smp/2025/Smdl/Catalogue" xmlns:Types="http://www.ecss.nl/smp/2025/Core/Types" xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance" Id="Descriptions" Name="Descriptions" Title="Title */ text" Creator="Author */ text" Version="Version */ text">
  <Description>First */ line
Second /* note */ line</Description>
  <Namespace Id="demo" Name="demo"><Description>Namespace */ continues.</Description>
    <Type xsi:type="Types:String" Id="Text" Name="Text" Uuid="11111111-1111-1111-1111-111111111111" Length="8"><Description>Type */ continues.</Description></Type>
  </Namespace>
</Catalogue:Catalogue>)"));
  EXPECT_TRUE(imported.warnings.empty());
  for (const auto* text :
       {"First * / line", "Second /* note * / line", "@title Title * / text",
        "@creator Author * / text", "@version Version * / text",
        "Namespace * / continues.", "Type * / continues.", "namespace demo",
        "string Text"})
    EXPECT_NE(imported.content.find(text), std::string::npos) << text;
}

// Entities and character references are read once, and text and CDATA
// sections of one element join up.
TEST(SmpImport, XmlValuesAreDecodedOnce) {
  const xsmp::ScratchDirectory dir;
  for (const auto& [root, extension, body] :
       {std::tuple{"Catalogue", "smpcat", ""},
        std::tuple{"Configuration", "smpcfg", ""},
        std::tuple{"LinkBase", "smplnk", ""},
        std::tuple{"Assembly", "smpasb",
                   R"(<Model Name="Root" Implementation="demo::Root"/>)"},
        std::tuple{"Schedule", "smpsed", ""}}) {
    SCOPED_TRACE(root);
    const auto imported = xsmp::renderImportedDocument(dir.write(
        std::string("input.") + extension,
        std::format(
            R"(<{0}:{0} xmlns:{0}="http://www.ecss.nl/smp/2025/Smdl/{0}" Id="Demo" Name="Demo" Title="A &amp; B">
  <Description>literal &amp;lt; and <![CDATA[less-than <]]> then &#x1F642;</Description>{1}</{0}:{0}>)",
            root, body)));
    EXPECT_TRUE(imported.warnings.empty());
    EXPECT_NE(imported.content.find("literal &lt; and less-than < then 🙂"),
              std::string::npos)
        << imported.content;
    EXPECT_NE(imported.content.find("@title A & B"), std::string::npos);
  }
  const auto values = xsmp::renderImportedDocument(dir.write(
      "values.smpcat",
      R"(<Catalogue:Catalogue xmlns:Catalogue="http://www.ecss.nl/smp/2025/Smdl/Catalogue" xmlns:Types="http://www.ecss.nl/smp/2025/Core/Types" xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance" xmlns:xlink="http://www.w3.org/1999/xlink" Id="Demo" Name="Demo">
  <Namespace Id="demo" Name="demo">
    <Type xsi:type="Types:String" Id="Text" Name="Text" Uuid="11111111-1111-1111-1111-111111111111" Length="100" Visibility="public"/>
    <Type xsi:type="Types:Structure" Id="Data" Name="Data" Uuid="22222222-2222-2222-2222-222222222222" Visibility="public">
      <Constant Id="TextValue" Name="TextValue"><Type xlink:href="#Text"/><Value xsi:type="Types:String8Value" Value="a \&quot;quoted\&quot; &amp; b &amp;lt;"/></Constant>
      <Constant Id="CharValue" Name="CharValue"><Type xlink:href="http://www.ecss.nl/smp/2025/Smdl#Smp.Char8" xlink:title="Char8"/><Value xsi:type="Types:Char8Value" Value="&amp;"/></Constant>
    </Type>
  </Namespace>
</Catalogue:Catalogue>)"));
  // An SMP String8 value is the text itself, so its backslashes stay.
  EXPECT_NE(values.content.find(R"("a \\\"quoted\\\" & b &lt;")"),
            std::string::npos)
      << values.content;
  EXPECT_NE(values.content.find("'&'"), std::string::npos);
}

// The items of a typed array take its item type unless they name their own.
TEST(SmpImport, TypedArrayItemsTakeTheItemType) {
  const xsmp::ScratchDirectory dir;
  const auto render = [&](std::string_view field) {
    const auto imported = xsmp::renderImportedDocument(dir.write(
        "values.smpcfg",
        std::format(
            R"(<Configuration:Configuration xmlns:Configuration="http://www.ecss.nl/smp/2025/Smdl/Configuration" xmlns:Types="http://www.ecss.nl/smp/2025/Core/Types" xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance" Id="Values" Name="Values"><Component Path=".">{}</Component></Configuration:Configuration>)",
            field)));
    EXPECT_TRUE(imported.warnings.empty());
    return imported.content;
  };
  for (const auto& [type, first, second, expected] :
       std::initializer_list<std::array<std::string_view, 4>>{
           {"Bool", "true", "false", "true, false"},
           {"Char8", "a", "b", "'a', 'b'"},
           {"String8", "first", "second", R"("first", "second")"},
           {"DateTime", "2000-01-01T12:00:00Z", "2024-01-01T00:00:00Z",
            R"("2000-01-01T12:00:00Z"dt, "2024-01-01T00:00:00Z"dt)"},
           {"Duration", "PT1S", "PT2S", R"("PT1S"d, "PT2S"d)"},
           {"Enumeration", "5", "6", "5lit, 6lit"},
           {"Int8", "-5", "6", "-5i8, 6i8"},
           {"Int16", "-500", "600", "-500i16, 600i16"},
           {"Int32", "-50000", "60000", "-50000i32, 60000i32"},
           {"Int64", "-5000000000", "6000000000",
            "-5000000000i64, 6000000000i64"},
           {"UInt8", "250", "255", "250u8, 255u8"},
           {"UInt16", "50000", "60000", "50000u16, 60000u16"},
           {"UInt32", "3000000000", "4000000000",
            "3000000000u32, 4000000000u32"},
           {"UInt64", "18446744073709551614", "18446744073709551615",
            "18446744073709551614u64, 18446744073709551615u64"},
           {"Float32", "5", "6.5", "5.f32, 6.5f32"},
           {"Float64", "5e10", "6.5", "5e10f64, 6.5f64"}}) {
    SCOPED_TRACE(type);
    const auto content = render(std::format(
        R"(<FieldValue xsi:type="Types:{0}ArrayValue" Field="values"><StartIndex>2</StartIndex><ItemValue Value="{1}"/><ItemValue xsi:type="Types:{0}Value" Value="{2}"/></FieldValue>)",
        type, first, second));
    EXPECT_NE(content.find(std::format("values = [2: {}]", expected)),
              std::string::npos)
        << content;
  }
  const auto nested = render(
      R"(<FieldValue xsi:type="Types:ArrayValue" Field="matrix"><ItemValue xsi:type="Types:Int32ArrayValue"><ItemValue Value="5"/><ItemValue Value="6"/></ItemValue><ItemValue xsi:type="Types:Int32ArrayValue"><StartIndex>2</StartIndex></ItemValue></FieldValue>)");
  EXPECT_NE(nested.find("matrix = [[5i32, 6i32], [2:]]"), std::string::npos)
      << nested;
  const auto explicitItem = render(
      R"(<FieldValue xsi:type="Types:Int32ArrayValue" Field="v"><ItemValue xsi:type="Types:UInt32Value" Value="7"/></FieldValue>)");
  EXPECT_NE(explicitItem.find("v = [7u32]"), std::string::npos) << explicitItem;
}

// XML that is not well formed imports nothing; an external DTD is not read.
TEST(SmpImport, MalformedXmlIsRefused) {
  const xsmp::ScratchDirectory dir;
  const auto catalogue = [](std::string_view attributes,
                            std::string_view body) {
    return std::format(
        R"(<Catalogue:Catalogue xmlns:Catalogue="http://www.ecss.nl/smp/2025/Smdl/Catalogue" Id="Demo" Name="Demo"{}>{}</Catalogue:Catalogue>)",
        attributes, body);
  };
  for (const auto& xml :
       {catalogue("", "<Description>"), catalogue("", "") + "<Other/>"}) {
    SCOPED_TRACE(xml);
    EXPECT_THROW(xsmp::renderImportedDocument(dir.write("bad.smpcat", xml)),
                 std::runtime_error);
  }
  EXPECT_NO_THROW(xsmp::renderImportedDocument(dir.write(
      "external.smpcat",
      R"(<!DOCTYPE Catalogue:Catalogue SYSTEM "file:///does-not-exist.dtd">)"
          + catalogue("", ""))));
}

// A link finds its target by `Id` first, then by qualified name, in this
// catalogue or in another one.
TEST(SmpImport, ExplicitIdsComeBeforeQualifiedNames) {
  const auto catalogue = [](std::string_view name, std::string_view space,
                            std::string_view types) {
    return std::format(
        R"(<Catalogue:Catalogue xmlns:Catalogue="http://www.ecss.nl/smp/2025/Smdl/Catalogue" xmlns:Types="http://www.ecss.nl/smp/2025/Core/Types" xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance" xmlns:xlink="http://www.w3.org/1999/xlink" Id="{0}" Name="{0}"><Namespace Id="{1}" Name="{1}">{2}</Namespace></Catalogue:Catalogue>)",
        name, space, types);
  };
  const auto field = [](std::string_view name, std::string_view href,
                        std::string_view value = {}) {
    return std::format(
        R"(<Field Id="local.Device.{0}" Name="{0}"><Type xlink:href="{1}"/>{2}</Field>)",
        name, href, value);
  };
  const auto model = [](const std::string& fields) {
    return R"(<Type xsi:type="Catalogue:Model" Id="local.Device" Name="Device" Uuid="33333333-3333-3333-3333-333333333333">)"
           + fields + "</Type>";
  };
  for (const std::string location : {"local", "external"}) {
    SCOPED_TRACE(location);
    const xsmp::ScratchDirectory dir;
    const auto local = location == "local";
    const auto types = std::format(
        R"(<Type xsi:type="Types:String" Id="{0}.Target" Name="IdentifierTarget" Uuid="11111111-1111-1111-1111-111111111111" Length="32"/><Type xsi:type="Types:String" Id="other-id" Name="Target" Uuid="22222222-2222-2222-2222-222222222222" Length="2"/>)",
        location);
    if (!local)
      dir.write("foreign.smpcat", catalogue("Foreign", location, types));
    const std::string prefix = local ? "#" : "foreign.smpcat#";
    const auto imported = xsmp::renderImportedDocument(dir.write(
        "owner.smpcat",
        catalogue(
            "Owner", "local",
            (local ? types : "")
                + model(field("byId", prefix + location + ".Target")
                        + field("byQualifiedName",
                                prefix + location + ".IdentifierTarget")))));
    const auto* expected =
        local ? "IdentifierTarget" : "external.IdentifierTarget";
    EXPECT_EQ(imported.warnings, std::vector<std::string>{});
    for (const auto* name : {"byId", "byQualifiedName"})
      EXPECT_NE(
          imported.content.find(std::format("field {} {}", expected, name)),
          std::string::npos)
          << imported.content;
  }
  for (const auto* fragment : {"Shared", "external.Mode"}) {
    SCOPED_TRACE(fragment);
    const xsmp::ScratchDirectory dir;
    dir.write(
        "foreign.smpcat",
        catalogue(
            "Foreign", "external",
            R"(<Type xsi:type="Types:Enumeration" Id="Shared" Name="Mode" Uuid="11111111-1111-1111-1111-111111111111"><Literal Id="external.Mode.ExternalValue" Name="ExternalValue" Value="1"/></Type>)"));
    const auto* value =
        R"(<Default xsi:type="Types:EnumerationValue" Value="1"/>)";
    const auto imported = xsmp::renderImportedDocument(dir.write(
        "owner.smpcat",
        catalogue(
            "Owner", "local",
            R"(<Type xsi:type="Types:Enumeration" Id="Shared" Name="Mode" Uuid="22222222-2222-2222-2222-222222222222"><Literal Id="local.Mode.LocalValue" Name="LocalValue" Value="1"/></Type>)"
                + model(field("externalValue",
                              std::string("foreign.smpcat#") + fragment, value)
                        + field("localValue", "#Shared", value)))));
    EXPECT_EQ(imported.warnings, std::vector<std::string>{});
    for (const auto* text :
         {"field external.Mode externalValue = external.Mode.ExternalValue",
          "field Mode localValue = Mode.LocalValue"})
      EXPECT_NE(imported.content.find(text), std::string::npos)
          << imported.content;
  }
}

// A link is resolved in the document that it names, which can be this one.
TEST(SmpImport, LinksResolveInTheDocumentTheyName) {
  const xsmp::ScratchDirectory dir;
  const auto catalogue = [](std::string_view name, std::string_view space,
                            std::string_view types) {
    return std::format(
        R"(<Catalogue:Catalogue xmlns:Catalogue="http://www.ecss.nl/smp/2025/Smdl/Catalogue" xmlns:Types="http://www.ecss.nl/smp/2025/Core/Types" xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance" xmlns:xlink="http://www.w3.org/1999/xlink" Id="{0}" Name="{0}"><Namespace Id="{1}" Name="{1}">{2}</Namespace></Catalogue:Catalogue>)",
        name, space, types);
  };
  dir.write(
      "foreign.smpcat",
      catalogue(
          "Foreign", "external",
          R"(<Type xsi:type="Types:String" Id="Shared" Name="LongText" Uuid="11111111-1111-1111-1111-111111111111" Length="32"/>)"));
  const auto imported = xsmp::renderImportedDocument(dir.write(
      "owner.smpcat",
      catalogue(
          "Owner", "local",
          R"(<Type xsi:type="Types:String" Id="Shared" Name="ShortText" Uuid="22222222-2222-2222-2222-222222222222" Length="2"/><Type xsi:type="Catalogue:Model" Id="local.Device" Name="Device" Uuid="33333333-3333-3333-3333-333333333333"><Field Id="local.Device.externalValue" Name="externalValue"><Type xlink:href="foreign.smpcat#Shared"/></Field><Field Id="local.Device.localValue" Name="localValue"><Type xlink:href="#Shared"/></Field><Field Id="local.Device.selfValue" Name="selfValue"><Type xlink:href="owner.smpcat#Shared"/></Field></Type>)")));
  EXPECT_EQ(imported.warnings, std::vector<std::string>{});
  for (const auto* text :
       {"field external.LongText externalValue", "field ShortText localValue",
        "field local.ShortText selfValue"})
    EXPECT_NE(imported.content.find(text), std::string::npos)
        << imported.content;
}

// A relative link can be percent encoded, or be a `file:` URI. A link that
// does not decode keeps its text, and another URI scheme names no file.
TEST(SmpImport, LinksCanBeEncodedOrFileUris) {
  const auto configuration = [](std::string_view name, std::string_view id,
                                std::string_view content = {}) {
    return std::format(
        R"(<Configuration:Configuration xmlns:Configuration="http://www.ecss.nl/smp/2025/Smdl/Configuration" xmlns:xlink="http://www.w3.org/1999/xlink" Id="{}" Name="{}">{}</Configuration:Configuration>)",
        id, name, content);
  };
  const auto render = [&](const xsmp::ScratchDirectory& dir,
                          std::string_view href,
                          std::string_view owner = "owner.smpcfg",
                          std::set<std::string>* references = nullptr) {
    return xsmp::renderImportedDocument(
               dir.write(
                   owner,
                   configuration(
                       "Owner", "OwnerId",
                       std::format(
                           R"(<Include><Configuration xlink:href="{}"/></Include>)",
                           href))),
               {.references = references})
        .content;
  };
  const auto encoded = [](std::string_view file) {
    std::string result;
    for (const unsigned char c : file)
      if (std::isalnum(c) || c == '/' || c == '.' || c == '-' || c == '_')
        result += static_cast<char>(c);
      else
        result += std::format("%{:02X}", c);
    return result;
  };
  for (const std::string file :
       {"external config.smpcfg", "external#config.smpcfg",
        "external%config.smpcfg", "éxternal.smpcfg", "external%20config.smpcfg",
        "nested/external config.smpcfg"}) {
    SCOPED_TRACE(file);
    const xsmp::ScratchDirectory dir;
    const auto target =
        dir.write(file, configuration("ExternalConfig", "ConfigId"));
    std::set<std::string> references;
    EXPECT_NE(
        render(dir, encoded(file) + "#ConfigId", "owner.smpcfg", &references)
            .find("include ExternalConfig"),
        std::string::npos);
    EXPECT_TRUE(references.contains(target.filename().string()));
    EXPECT_NE(render(dir, cursiv::pathToFileUri(target.string()) + "#ConfigId")
                  .find("include ExternalConfig"),
              std::string::npos);
  }
  for (const auto& [file, href] :
       {std::pair{"external config.smpcfg", "external config.smpcfg"},
        std::pair{"nested/external.smpcfg", "nested\\external.smpcfg"},
        std::pair{"external%config.smpcfg", "external%config.smpcfg"},
        std::pair{"elsewhere/external config.smpcfg",
                  "external%20config.smpcfg"}}) {
    SCOPED_TRACE(href);
    const xsmp::ScratchDirectory dir;
    dir.write(file, configuration("ExternalConfig", "ConfigId"));
    EXPECT_NE(render(dir, std::string(href) + "#ConfigId")
                  .find("include ExternalConfig"),
              std::string::npos);
  }
  const xsmp::ScratchDirectory dir;
  EXPECT_NE(render(dir, "owner%20source.smpcfg#OwnerId", "owner source.smpcfg")
                .find("include Owner"),
            std::string::npos);
  dir.write("external.smpcfg", configuration("ExternalConfig", "ConfigId"));
  for (const auto* href :
       {"https://example.org/external.smpcfg",
        "ftp://example.org/external.smpcfg", "custom:external.smpcfg",
        "file:///external%ZZ.smpcfg"}) {
    SCOPED_TRACE(href);
    EXPECT_EQ(render(dir, href).find("include ExternalConfig"),
              std::string::npos);
  }
}

// An `Id` is written only when the export would not give it anyway.
TEST(SmpImport, DefaultIdsAreLeftOut) {
  const xsmp::ScratchDirectory dir;
  const auto imported = xsmp::renderImportedDocument(dir.write(
      "ids.smpcat",
      R"(<Catalogue:Catalogue xmlns:Catalogue="http://www.ecss.nl/smp/2025/Smdl/Catalogue" xmlns:Types="http://www.ecss.nl/smp/2025/Core/Types" xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance" xmlns:xlink="http://www.w3.org/1999/xlink" Id="_Ids" Name="Ids"><Namespace Id="n" Name="n"><Type xsi:type="Catalogue:Model" Id="n.M" Name="M" Uuid="11111111-1111-1111-1111-111111111111"><Field Id="n.M.kept" Name="field"><Type xlink:href="http://www.ecss.nl/smp/2019/Smdl#Smp.Int32"/></Field><Operation Id="n.M.plain" Name="plain"/><Operation Id="n.M.read" Name="read"><Metadata xsi:type="Types:Attribute"><Type xlink:href="http://www.ecss.nl/smp/2019/Smdl#Smp.Attributes.Const"/></Metadata></Operation><Operation Id="n.M.call-Smp.Int32" Name="call"><Parameter Id="n.M.call-Smp.Int32.a" Name="a"><Type xlink:href="http://www.ecss.nl/smp/2019/Smdl#Smp.Int32"/></Parameter></Operation></Type></Namespace></Catalogue:Catalogue>)"));
  for (const auto* id :
       {"@id n.M.kept", "@id n.M.read", "@id n.M.call-Smp.Int32"})
    EXPECT_NE(imported.content.find(id), std::string::npos) << id << '\n'
                                                            << imported.content;
  for (const auto* id : {"@id _Ids", "@id n\n", "@id n.M\n", "@id n.M.plain",
                         "@id n.M.call-Smp.Int32.a"})
    EXPECT_EQ(imported.content.find(id), std::string::npos) << id << '\n'
                                                            << imported.content;
}

// In another schedule, a task `Id` comes before a qualified task name.
TEST(SmpImport, ExplicitTaskIdsComeBeforeQualifiedNames) {
  const xsmp::ScratchDirectory dir;
  dir.write(
      "flow.smpsed",
      R"(<Schedule:Schedule xmlns:Schedule="http://www.ecss.nl/smp/2025/Smdl/Schedule" Id="Flow" Name="Flow"><Task Id="Flow.Second" Name="First"/><Task Id="id2" Name="Second"/></Schedule:Schedule>)");
  for (const auto& [fragment, expected] :
       {std::pair{"Flow.Second", "Flow.First"},
        std::pair{"Flow.First", "Flow.First"},
        std::pair{"id2", "Flow.Second"}}) {
    SCOPED_TRACE(fragment);
    const auto imported = xsmp::renderImportedDocument(dir.write(
        "owner.smpsed",
        std::format(
            R"(<Schedule:Schedule xmlns:Schedule="http://www.ecss.nl/smp/2025/Smdl/Schedule" xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance" xmlns:xlink="http://www.w3.org/1999/xlink" Id="Owner" Name="Owner"><Task Id="Root" Name="Root"><Activity Id="Root.Run" Name="Run" xsi:type="Schedule:ExecuteTask"><Task xlink:href="flow.smpsed#{}"/></Activity></Task></Schedule:Schedule>)",
            fragment)));
    EXPECT_EQ(imported.warnings, std::vector<std::string>{});
    EXPECT_NE(imported.content.find(std::string("execute ") + expected + "\n"),
              std::string::npos)
        << imported.content;
  }
}

// A link to a builtin type goes by its `Id` or its qualified name, whatever
// its title, and never to a local type of the same name.
TEST(SmpImport, BuiltinFragmentsDoNotDependOnTheTitle) {
  for (const auto& [standard, fragment, title] :
       std::initializer_list<std::array<std::string_view, 3>>{
           {"ECSS_SMP_2020", "Smp.Services.IEventManager", "IEventManager"},
           {"ECSS_SMP_2020", "Smp.Services.IEventManager", ""},
           {"ECSS_SMP_2020", "Smp.Services.IEventManager", "WrongTitle"},
           {"ECSS_SMP_2025", "Smp.Services.IEventManager", "IEventManager"},
           {"ECSS_SMP_2025", "_smp2_Smp.xml_Smp.Services.IEventManager",
            "WrongTitle"},
           {"ECSS_SMP_2025", "_smp2_Smp.xml_Smp.Services.IEventManager", ""}}) {
    SCOPED_TRACE(std::format("{} {} {}", standard, fragment, title));
    const xsmp::ScratchDirectory dir;
    const auto imported = xsmp::renderImportedDocument(dir.write(
        "demo.smpcat",
        std::format(
            R"(<Catalogue:Catalogue xmlns:Catalogue="http://www.ecss.nl/smp/2019/Smdl/Catalogue" xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance" xmlns:xlink="http://www.w3.org/1999/xlink" Id="Demo" Name="Demo"><Namespace Name="demo"><Type xsi:type="Catalogue:Interface" Id="demo.IEventManager" Name="IEventManager" Uuid="22222222-2222-2222-2222-222222222222"/><Type xsi:type="Catalogue:Interface" Id="demo.IEvents" Name="IEvents" Uuid="11111111-1111-1111-1111-111111111111"><Base {} xlink:href="http://www.ecss.nl/smp/2019/Smdl#{}"/></Type></Namespace></Catalogue:Catalogue>)",
            title.empty() ? "" : std::format(R"(xlink:title="{}")", title),
            fragment)));
    EXPECT_EQ(imported.warnings, std::vector<std::string>{});

    xsmp::SmpProject project(standard);
    const auto document = project.add("demo.xsmpcat", imported.content);
    project.build(true);
    EXPECT_EQ(errorsOf(*document), "");
    const xsmp::Interface* derived = nullptr;
    for (const auto* node : document->parseResult.nodes())
      if (const auto* type = cursiv::ast_cast<xsmp::Interface>(node);
          type && type->name == "IEvents")
        derived = type;
    ASSERT_NE(derived, nullptr) << imported.content;
    ASSERT_EQ(derived->base.size(), 1);
    const auto* target = derived->base.front().get();
    ASSERT_NE(target, nullptr) << imported.content;
    EXPECT_EQ(xsmp::qualifiedName(*target), "Smp.Services.IEventManager");
    EXPECT_TRUE(std::string_view(target->getDocument()->uri)
                    .ends_with(standard == "ECSS_SMP_2020"
                                   ? "/ecss.smp%40ECSS_SMP_2020.xsmpcat"
                                   : "/ecss.smp.l1%40ECSS_SMP_2025.xsmpcat"))
        << target->getDocument()->uri;
  }
}

TEST(SmpImport, AnAssemblyWithoutARootModelIsRefused) {
  const xsmp::ScratchDirectory dir;
  EXPECT_THROW(
      xsmp::renderImportedDocument(dir.write(
          "broken.smpasb",
          R"(<Assembly xmlns="urn:custom/Assembly" Name="Broken"><ComponentConfiguration InstancePath="."/></Assembly>)")),
      std::runtime_error);
}

TEST(SmpImport, DocumentDetectionRequiresMatchingRootNamespace) {
  xsmp::ScratchDirectory dir;
  for (const auto* xml :
       {R"(<Catalogue Name="Foreign"/>)",
        R"(<Catalogue xmlns="urn:foreign" Name="Foreign"/>)",
        R"(<c:Catalogue xmlns:c="urn:any/Configuration" Name="Foreign"/>)"})
    EXPECT_THROW(xsmp::renderImportedDocument(dir.write("foreign.smpcat", xml)),
                 std::runtime_error);
  EXPECT_EQ(
      xsmp::renderImportedDocument(
          dir.write(
              "valid.smpcat",
              R"(<c:Catalogue xmlns:c="urn:custom/Catalogue" Name="Valid"/>)"))
          .kind,
      "catalogue");
}

TEST(SmpImport, XmlBooleansRejectInvalidAndEmptyLexicalValues) {
  xsmp::ScratchDirectory dir;
  for (const auto* value : {"invalid", "TRUE", "", "2"}) {
    SCOPED_TRACE(value);
    const auto prefix = std::string(
        R"(<Catalogue xmlns="urn:custom/Catalogue" Name="Demo" xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance"><Namespace Name="n"><Type xsi:type="Catalogue:Model" Name="M" Abstract=")");
    EXPECT_THROW(
        xsmp::renderImportedDocument(dir.write(
            "bool.smpcat", prefix + value + R"("/></Namespace></Catalogue>)")),
        std::runtime_error);
    EXPECT_THROW(
        xsmp::renderImportedDocument(dir.write(
            "bool.smpcfg",
            std::string(
                R"(<Configuration xmlns="urn:custom/Configuration" Name="Demo" xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance"><Component Path="/Root"><FieldValue xsi:type="Types:BoolValue" Field="flag" Value=")")
                + value + R"("/></Component></Configuration>)")),
        std::runtime_error);
    EXPECT_THROW(
        xsmp::renderImportedDocument(dir.write(
            "bool.smpsed",
            std::string(
                R"(<Schedule xmlns="urn:custom/Schedule" Name="Demo" xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance"><Task Name="Main"><Activity xsi:type="Schedule:EmitGlobalEvent" synchronous=")")
                + value + R"("/></Task></Schedule>)")),
        std::runtime_error);
  }
}

TEST(SmpImport, RefusesOverwriteMalformedXmlAndUnsupportedRoots) {
  xsmp::ScratchDirectory dir;
  auto input = dir.write(
      "demo.smpcfg",
      R"(<Configuration xmlns="http://www.ecss.nl/smp/2025/Smdl/Configuration" Name="Demo"/>)");
  auto output = dir.write("demo.xsmpcfg", "existing source\n");
  EXPECT_THROW(xsmp::importFile(input, output), std::runtime_error);
  std::ifstream existing(output);
  std::string content{std::istreambuf_iterator<char>(existing), {}};
  EXPECT_EQ(content, "existing source\n");
  auto result = xsmp::importFile(input, output, true);
  EXPECT_EQ(result.outputPath, output);
  EXPECT_THROW(
      xsmp::renderImportedDocument(dir.write(
          "bad.smpcfg",
          "<Configuration "
          "xmlns=\"http://www.ecss.nl/smp/2025/Smdl/Configuration\">")),
      std::runtime_error);
  EXPECT_THROW(xsmp::renderImportedDocument(dir.write(
                   "package.smppkg", "<Package Name=\"Unsupported\"/>")),
               std::runtime_error);
  EXPECT_THROW(
      xsmp::renderImportedDocument(dir.write(
          "roots.smpcfg",
          R"(<Configuration xmlns="urn:custom/Configuration" Name="One"/><Configuration xmlns="urn:custom/Configuration" Name="Two"/>)")),
      std::runtime_error);
}
