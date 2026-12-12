#include <gtest/gtest.h>

#include <array>
#include <cursiv/workspace/Document.hpp>
#include <filesystem>
#include <memory>
#include <pugixml.hpp>
#include <regex>
#include <set>
#include <span>
#include <stdexcept>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>
#include <vector>
#include <xsmp/smp/SmpService.hpp>

#include "support/Files.hpp"
#include "tools/smp/SmpWorld.hpp"

#if defined(__linux__)
TEST(SmpExport, BufferedWriteFailuresAreReportedForImportAndBothExportFiles) {
  if (!std::filesystem::exists("/dev/full")) GTEST_SKIP();
  xsmp::ScratchDirectory dir;
  const auto input = dir.write(
      "input.smpcfg",
      R"(<Configuration xmlns="urn:custom/Configuration" Name="Demo"/>)");
  EXPECT_THROW(xsmp::importFile(input, "/dev/full", true), std::runtime_error);
  xsmp::SmpWorld world;
  auto document = world.parse(".xsmpcat", "catalogue Demo namespace n {}\n");
  std::filesystem::create_directory(dir.path / "smdl-gen");
  const auto output = dir.path / "smdl-gen/roundtrip.smpcat";
  std::filesystem::create_symlink("/dev/full", output);
  EXPECT_THROW(xsmp::generateDocument(*document, dir.path), std::runtime_error);
  std::filesystem::remove(output);
  std::filesystem::create_symlink("/dev/full",
                                  dir.path / "smdl-gen/roundtrip.smppkg");
  EXPECT_THROW(xsmp::generateDocument(*document, dir.path), std::runtime_error);
}
#endif

// Dropping a start index would move the values to other items.
TEST(SmpExport, AStartIndexThatTheSchemaCannotHoldIsRefused) {
  const auto write = [](std::string_view extension, std::string text,
                        std::string_view standard) {
    xsmp::SmpWorld world;
    return xsmp::exportDocument(
        *world.parse(std::string(extension), std::move(text)), standard);
  };
  const auto configuration = [](std::string_view value) {
    return "configuration C /Root { a = " + std::string(value) + " }";
  };
  for (const auto* refused : {"[2: 3, 4]", "[2: 3i32, 4.5f64]"})
    EXPECT_THROW(write(".xsmpcfg", configuration(refused), "ECSS_SMP_2025"),
                 std::runtime_error)
        << refused;
  EXPECT_THROW(write(".xsmpcfg", configuration("[2: 3i32]"), "ECSS_SMP_2020"),
               std::runtime_error);
  EXPECT_THROW(write(".xsmpasb", R"(assembly A Root: "n::M" { a = [2: 3i32] })",
                     "ECSS_SMP_2025"),
               std::runtime_error);
  EXPECT_NO_THROW(write(".xsmpasb",
                        R"(assembly A Root: "n::M" { a = [0: 3i32] })",
                        "ECSS_SMP_2025"));
}

TEST(SmpExport, OnlyDocumentedRootsEmitCreatorMetadata) {
  const auto write = [](std::string comment) {
    xsmp::SmpWorld world;
    return xsmp::exportDocument(
        *world.parse(".xsmpasb", comment + "\nassembly A Root: \"n::Model\""));
  };
  EXPECT_EQ(write("").find(" Creator="), std::string::npos);
  EXPECT_NE(write("/** An assembly. */").find(" Creator=\"\""),
            std::string::npos);
  EXPECT_NE(write("/** @creator Alice\n * @creator Bob */")
                .find(" Creator=\"Alice, Bob\""),
            std::string::npos);
}

TEST(SmpExport, UnresolvedEnumerationValuesCannotBeWritten) {
  xsmp::SmpWorld world;
  const auto document = world.parse(
      ".xsmpcfg", "configuration C /Root { unsafe mode = Missing.Literal }");
  for (const auto* standard : {"ECSS_SMP_2020", "ECSS_SMP_2025"})
    EXPECT_THROW(xsmp::exportDocument(*document, standard), std::runtime_error);
}

TEST(SmpExport, ModelImplementationsAreFactoryNamesOrUuids) {
  const auto write = [](std::string value) {
    xsmp::SmpWorld world;
    return xsmp::exportDocument(
        *world.parse(".xsmpasb", "assembly A Root: \"" + value + "\""));
  };
  for (const auto* invalid : {R"(n.\x01)", "a:b", "a-b", "a/b", ""})
    EXPECT_THROW(write(invalid), std::runtime_error) << invalid;
  for (const auto* valid : {"n.M", "n::M"})
    EXPECT_NE(write(valid).find("Implementation=\"n::M\""), std::string::npos);
  const std::string uuid = "e415bb79-a9a8-43b1-aef5-6be3cc5417bc";
  EXPECT_NE(write(uuid).find("Implementation=\"" + uuid + "\""),
            std::string::npos);
}

// A Duration is written in its canonical form, whatever its spelling.
TEST(SmpExport, DurationsAreWrittenInTheirCanonicalForm) {
  xsmp::SmpProject project("ECSS_SMP_2025");
  const auto catalogue = project.add("D.xsmpcat", R"(catalogue D
namespace n {
  public interface V {
    constant Smp.Duration a = "-PT0.000000001S"
    constant Smp.Duration b = "P1D"
    constant Smp.Duration c = "-P1D"
    constant Smp.Duration d = "PT0S"
    constant Smp.Duration e = "PT60S"
    constant Smp.Duration f = 172860000000001
    constant Smp.Duration g = -9223372036854775807 - 1
  }
})");
  project.build();
  const auto xml = xsmp::exportDocument(*catalogue);
  for (const auto* value :
       {"-PT0.000000001S", "P1D", "-P1D", "PT0S", "PT1M", "P2DT1M0.000000001S",
        "-P106751DT23H47M16.854775808S"})
    EXPECT_NE(xml.find("Value=\"" + std::string(value) + "\""),
              std::string::npos)
        << value;
}

// Overloads, their parameters and their metadata each get an `Id` of their own,
// and the `Id` of a parameter or a metadata starts with the `Id` of its owner.
TEST(SmpExport, OverloadedOperationsHaveUniqueIds) {
  for (const auto* standard : {"ECSS_SMP_2020", "ECSS_SMP_2025"}) {
    SCOPED_TRACE(standard);
    xsmp::SmpProject project(standard);
    const auto catalogue =
        project.add("identities.xsmpcat", R"(catalogue Identities
namespace a {
    /** @uuid 55000000-0000-4000-8000-000000000001 */
    public integer T extends Int32
}
namespace b {
    /** @uuid 55000000-0000-4000-8000-000000000002 */
    public integer T extends Int32
}
namespace demo {
    /** @uuid 55000000-0000-4000-8000-000000000003
     * @usage Operation */
    public attribute Bool Tag = true
    /** @uuid 55000000-0000-4000-8000-000000000004 */
    public interface I {
        @Tag def void dispatch(in a.T p)
        @Tag def void dispatch(in b.T p)
        @Tag def void dispatch(in Int32 p)
        @Tag def void dispatch(@ByPointer in Int32 p)
        @Tag def void dispatch(@ByReference in Int32 p)
        @Tag def void dispatch(@Const @ByPointer in Int32 p)
        @Tag def void dispatch(@Const @ByReference in Int32 p)
        def void first(@ByPointer in Int32 p)
        def void second(@ByPointer in Int32 p)
        def @ByPointer Int32 getFirst()
        def @ByPointer Int32 getSecond()
        /** @id custom.operation */
        @Tag def void custom(@ByPointer in Int32 p)
        @Const def void constMethod()
    }
})");
    project.build(true);
    for (const auto& diagnostic : catalogue->diagnostics)
      EXPECT_NE(diagnostic.severity, cursiv::DiagnosticSeverity::Error)
          << diagnostic.message;
    pugi::xml_document xml;
    ASSERT_TRUE(xml.load_string(xsmp::exportDocument(*catalogue).c_str()));
    std::set<std::string> ids;
    for (const auto& node : xml.select_nodes("//*[@Id]")) {
      const auto element = node.node();
      const std::string id = element.attribute("Id").value();
      EXPECT_TRUE(ids.insert(id).second) << id;
      const std::string_view tag = element.name();
      if (tag == "Metadata" || tag == "Parameter")
        EXPECT_TRUE(id.starts_with(
            std::string(element.parent().attribute("Id").value()) + "."))
            << id;
    }
    for (const auto* id :
         {"custom.operation", "custom.operation.p",
          "demo.I.constMethod--const-method", "demo.I.dispatch-a.T",
          "demo.I.dispatch-b.T", "demo.I.dispatch-Smp.Int32--ptr",
          "demo.I.dispatch-Smp.Int32--const--ref",
          "demo.I.dispatch-Smp.Int32--ptr.Tag.0"})
      EXPECT_TRUE(ids.contains(id)) << id;
  }
}

// An attribute type without a default is written without one, and an explicit
// default is kept, even a false or zero one.
TEST(SmpExport, AttributeTypesKeepTheDefaultTheyHave) {
  for (const auto* standard : {"ECSS_SMP_2020", "ECSS_SMP_2025"}) {
    for (const auto& [type, value, written] :
         {std::tuple{"Bool", "", ""},
          std::tuple{"Bool", " = false",
                     R"(<Default xsi:type="Types:BoolValue" Value="false" />)"},
          std::tuple{"Int32", " = 0",
                     R"(<Default xsi:type="Types:Int32Value" Value="0" />)"}}) {
      SCOPED_TRACE(std::string(standard) + " " + type + value);
      xsmp::SmpProject project(standard);
      const auto catalogue = project.add(
          "Attributes.xsmpcat",
          std::string("catalogue Attributes namespace ns {\n"
                      "/** @uuid 33000000-0000-4000-8000-000000000001\n"
                      " * @usage Model */ public attribute ")
              + type + " Tag" + value
              + "\n/** @uuid 33000000-0000-4000-8000-000000000002 */ @Tag("
              + (std::string_view(type) == "Bool" ? "true" : "7")
              + ") public model Model {} }");
      project.build();
      const auto xml = xsmp::exportDocument(*catalogue);
      EXPECT_NE(xml.find(R"(Name="Tag")"), std::string::npos);
      if (*written == '\0')
        EXPECT_EQ(xml.find("<Default"), std::string::npos) << xml;
      else
        EXPECT_NE(xml.find(written), std::string::npos) << xml;
    }
  }
}

// Text that looks like an XML entity is written so that it reads back as is.
TEST(SmpExport, LiteralEntitiesStayLiteral) {
  const std::string literal =
      R"(&lt; &amp; &quot; &#65; &#x41; &unknown; < > " ' &)";
  for (const auto& [extension, source] :
       {std::pair{".xsmpcat", "catalogue Demo namespace ns {}"},
        std::pair{".xsmpcfg", "configuration Demo /Root: ns.Model {}"},
        std::pair{".xsmplnk", "link Demo / {}"},
        std::pair{".xsmpasb", "assembly Demo Root: ns.Model {}"},
        std::pair{".xsmpsed",
                  R"(schedule <Root = "root"> Demo task Main {})"}}) {
    SCOPED_TRACE(extension);
    xsmp::SmpWorld world;
    const auto document =
        world.parse(extension, "/**\n * " + literal + "\n * @title " + literal
                                   + "\n */\n" + source);
    pugi::xml_document xml;
    ASSERT_TRUE(xml.load_string(xsmp::exportDocument(*document).c_str()));
    const auto root = xml.document_element();
    EXPECT_EQ(std::string(root.attribute("Title").value()), literal);
    EXPECT_EQ(std::string(root.child("Description").text().get()), literal);
  }
}

// An attribute with neither a value nor a default has nothing to write.
TEST(SmpExport, AnAttributeWithoutValueIsRefusedInsteadOfWrittenInvalid) {
  xsmp::SmpWorld world;
  const auto type = world.parse(
      ".xsmpcat",
      "catalogue C namespace n { public attribute Smp.Bool X /** @uuid "
      "33000000-0000-4000-8000-000000000002 */ @X public model M {} }");
  EXPECT_THROW(xsmp::exportDocument(*type), std::runtime_error);
}

namespace {

// The errors of `document`, after a build with validation.
std::vector<std::string> errorsOf(const cursiv::Document& document) {
  std::vector<std::string> errors;
  for (const auto& diagnostic : document.diagnostics)
    if (diagnostic.severity == cursiv::DiagnosticSeverity::Error)
      errors.push_back(diagnostic.message);
  return errors;
}

// A project whose `format` document gives `values` to two Float64 fields and a
// Float32 field, or to the matching properties and call parameter.
struct RuntimeFloats {
  xsmp::SmpProject project{"ECSS_SMP_2025"};
  std::shared_ptr<cursiv::Document> values;

  RuntimeFloats(std::string_view format, std::span<const char* const> source,
                bool bounded = false) {
    const std::string type = bounded ? "Limited" : "Float64";
    const auto types = project.add("types.xsmpcat", R"(catalogue Types
namespace demo {
    /** @uuid 53000000-0000-4000-8000-000000000001 */
    public float Limited extends Float64 in 0.0 ... 100.0
    /** @uuid 53000000-0000-4000-8000-000000000002 */
    public model Root {
        field )" + type + R"( a
        field Float32 b
        field Float64 c
        public property )" + type + R"( pa
        public property Float32 pb
        public def void apply(in Float64 c)
    }
})");
    const auto assignments = "a = " + std::string(source[0])
                             + " b = " + source[1] + " c = " + source[2];
    const auto text =
        format == "xsmpcfg"
            ? "configuration Values /Root: demo.Root { " + assignments + " }"
        : format == "xsmpasb"
            ? "assembly Values Root: demo.Root { " + assignments + " }"
            : "schedule <Root = \"root\"> Values task Main on demo.Root {\n"
              "    property pa = " + std::string(source[0]) + "\n"
              "    property pb = " + source[1] + "\n"
              "    call apply(c = " + source[2] + ")\n}";
    values = project.add("values." + std::string(format), text);
    project.build(true);
    EXPECT_EQ(errorsOf(*types), std::vector<std::string>{});
  }
};

// The values of the floating elements of `xml`.
std::vector<std::string> floatValues(const std::string& xml) {
  static const std::regex value(
      R"re(xsi:type="Types:Float(?:32|64)Value" Value="([^"]+)")re");
  std::vector<std::string> found;
  for (auto it = std::sregex_iterator(xml.begin(), xml.end(), value);
       it != std::sregex_iterator(); ++it)
    found.push_back((*it)[1]);
  return found;
}

}  // namespace

// A runtime floating value may have a sign and group its digits: its XML value
// has neither the `+` nor the groups, and imports back as the same number.
TEST(SmpExport, SignedAndGroupedRuntimeFloatsAreWrittenAsNumbers) {
  struct Case {
    std::array<const char*, 3> source;
    std::array<const char*, 3> expected;
  };

  const Case cases[] = {
      {{"-1.5", "-2.5f32", "-3.0e-2f64"}, {"-1.5", "-2.5", "-0.03"}},
      {{"+1.5", "+2.5f32", "+3e+2f64"}, {"1.5", "2.5", "300"}},
      {{"-.5", "-2.f32", "-3e2f64"}, {"-0.5", "-2", "-300"}},
      {{"1.5", "2.5f32", "3e-2f64"}, {"1.5", "2.5", "0.03"}},
      {{"1'234.5", "12.3'4f32", "1.0e1'0f64"},
       {"1234.5", "12.34", "10000000000"}},
      {{"1234.5", "12.34f32", "1.0e10f64"}, {"1234.5", "12.34", "10000000000"}},
      {{"1e21", "0.000001f32", "1.5e-7f64"}, {"1e+21", "0.000001", "1.5e-7"}},
      {{"-0.0", "1.25e30f32", "123456789012345680000.0f64"},
       {"0", "1.25e+30", "123456789012345680000"}},
  };
  static const std::regex imported(
      R"re(([+-]?(?:\d+\.\d*|\.\d+|\d+)(?:[eE][+-]?\d+)?)(f32|f64))re");
  for (const auto* format : {"xsmpcfg", "xsmpasb", "xsmpsed"}) {
    for (const auto& [source, expected] : cases) {
      SCOPED_TRACE(std::string(format) + ' ' + source[0] + ' ' + source[1] + ' '
                   + source[2]);
      const RuntimeFloats floats(format, source);
      EXPECT_EQ(errorsOf(*floats.values), std::vector<std::string>{});
      const auto xml = xsmp::exportDocument(*floats.values);
      EXPECT_EQ(floatValues(xml),
                std::vector<std::string>(expected.begin(), expected.end()));
      const xsmp::ScratchDirectory dir;
      const auto content =
          xsmp::renderImportedDocument(
              dir.write(std::string("values.") + (format + 1), xml))
              .content;
      std::vector<std::pair<double, std::string>> read;
      for (auto it =
               std::sregex_iterator(content.begin(), content.end(), imported);
           it != std::sregex_iterator(); ++it)
        read.emplace_back(std::stod((*it)[1]), (*it)[2]);
      std::vector<std::pair<double, std::string>> written;
      for (std::size_t i = 0; i < expected.size(); ++i)
        written.emplace_back(std::stod(expected[i]), i == 1 ? "f32" : "f64");
      EXPECT_EQ(read, written);
    }
  }
}

// The range of a floating type applies to the whole grouped value.
TEST(SmpExport, GroupedRuntimeFloatsAreCheckedWholeAgainstTheirRange) {
  const std::array source{"1'234.5", "2.0f32", "3.0f64"};
  for (const auto* format : {"xsmpcfg", "xsmpasb", "xsmpsed"}) {
    const RuntimeFloats floats(format, source, true);
    EXPECT_EQ(errorsOf(*floats.values),
              std::vector<std::string>{
                  "Float value shall be less than or equal to 100."})
        << format;
  }
}

TEST(SmpExport, ScheduleNamesCountEachKindWithinItsTaskOrSchedule) {
  xsmp::SmpProject project("ECSS_SMP_2025");
  auto doc = project.add("plan.xsmpsed", R"(schedule Plan
task First { emit "One" trig unsafe step emit "Two" trig unsafe step }
event First simulation "PT1S"
task Second { emit "Three" }
event First mission "PT2S"
event Second simulation "PT3S"
event Second mission "PT4S")");
  project.build();
  ASSERT_TRUE(doc->parseResult.accepted);
  pugi::xml_document xml;
  ASSERT_TRUE(xml.load_string(xsmp::exportDocument(*doc).c_str()));
  const auto root = xml.document_element();
  const auto names = [](pugi::xml_node parent, const char* tag) {
    std::vector<std::string> result;
    for (auto node : parent.children(tag))
      result.emplace_back(node.attribute("Name").value());
    return result;
  };
  const auto first = root.child("Task");
  EXPECT_EQ(names(first, "Activity"),
            (std::vector<std::string>{"EmitGlobalEvent1", "Trigger1",
                                      "EmitGlobalEvent2", "Trigger2"}));
  EXPECT_EQ(names(first.next_sibling("Task"), "Activity"),
            (std::vector<std::string>{"EmitGlobalEvent1"}));
  EXPECT_EQ(names(root, "Event"),
            (std::vector<std::string>{"SimulationEvent1", "MissionEvent1",
                                      "SimulationEvent2", "MissionEvent2"}));
}
