#include <gtest/gtest.h>

#include <algorithm>
#include <string>
#include <string_view>
#include <vector>
#include <xsmp/ast.hpp>
#include <xsmp/utils/TreeUtils.hpp>

#include "core/validation/DeploymentSemanticsFixture.hpp"

using DeploymentAssemblyValidatorTest = DeploymentSemantics;

// A name that is a C++ keyword still works in a simulator, so it only warns:
// as written, once expanded, and in the child of an instantiated assembly.
TEST_F(DeploymentAssemblyValidatorTest, ACppKeywordAsAnInstanceNameIsAWarning) {
  const auto warns = [](const cursiv::Document& document,
                        std::string_view message) {
    return std::ranges::any_of(document.diagnostics, [&](const auto& d) {
      return d.severity == cursiv::DiagnosticSeverity::Warning
             && d.message == message;
    });
  };
  auto written = build("xsmpasb", "assembly Written\nclass: demo.Root { }\n");
  EXPECT_TRUE(warns(*written, "A name shall not be an ISO/ANSI C++ keyword."));
  auto pattern = build(
      "xsmpasb", "assembly <P = \"class\"> Pattern\n{P}: demo.Root { }\n");
  EXPECT_TRUE(
      warns(*pattern,
            "The expanded name 'class' shall not be an ISO/ANSI C++ keyword."));
  auto child = build("xsmpasb", R"(assembly <P = "ok"> Inner
Root: demo.Root { child += {P}: demo.Child }
)");
  auto outer = build("xsmpasb", R"(assembly Outer
Root: demo.Root { child += I: Inner<P = "class"> }
)");
  EXPECT_FALSE(warns(*child,
                     "The expanded name 'class' shall not be an "
                     "ISO/ANSI C++ keyword."));
  EXPECT_TRUE(warns(*outer,
                    "The expanded child instance name 'class' shall not be an "
                    "ISO/ANSI C++ keyword."));
}

TEST_F(DeploymentAssemblyValidatorTest,
       AssemblyChecksSubscriptionsWritablePropertiesAndOperationParameters) {
  auto document = build("xsmpasb", R"(assembly Invocations
Root: demo.Root {
 subscribe writable -> "Boot"
 call apply(missing = 1i32, count = true)
 property readOnlyFlag = true
 property writable = 1i32
})");
  EXPECT_TRUE(
      has(*document, "selected entry point shall resolve to an EntryPoint"));
  EXPECT_TRUE(has(
      *document,
      "parameter 'missing' shall resolve to a Parameter of operation apply"));
  EXPECT_TRUE(has(*document, "compatible with type Smp.Int32"));
  EXPECT_TRUE(has(*document, "PropertyValue shall target a writable Property"));
  EXPECT_TRUE(has(*document, "compatible with type Smp.Bool"));
}

TEST_F(DeploymentAssemblyValidatorTest,
       ExternalFactoryMembersRequireUnsafeReferences) {
  const auto checked = build("xsmpasb", R"(assembly Checked
Root: "Vendor::Device" {
  kids += Kid: "Vendor::Child"
  call go() subscribe step -> "Boot" property flag = true
}
configure . {}
configure Missing {}
)");
  for (const auto* message :
       {"selected container", "selected operation", "selected entry point",
        "selected property", "resolve to a typed Component",
        "path segment 'Missing'"})
    EXPECT_TRUE(has(*checked, message)) << message;

  auto self = build("xsmpasb", R"(assembly Self
Root: demo.Root { child += Kid: demo.Child }
configure . {} configure Kid {} configure Root {}
)");
  ASSERT_EQ(self->diagnostics.size(), 1u);
  EXPECT_TRUE(has(*self, "path segment 'Root' shall resolve to a child"));

  clean(*build("xsmpasb", R"(assembly External
Root: "Vendor::Device" {
  unsafe kids += Kid: "Vendor::Child"
  call unsafe go() subscribe unsafe step -> "Boot" property unsafe flag = true
}
configure unsafe . {}
)"));
}

namespace {

constexpr auto kLinkedTypes = R"(catalogue Linked namespace linked {
 public event EvA extends Smp.Int32
 public event EvB extends Smp.Float64
 public array Pair = Smp.Int32[2]
 public array OtherPair = Smp.Int32[2]
 public array Triple = Smp.Int32[3]
 public string Short[2]
 public string OtherShort[2]
 public string Long[3]
 public enum E { A = 0 }
 public enum OtherE { B = 0 }
 public struct S { output field Smp.Int32 i field Smp.Bool b }
 public struct OtherS { field Smp.Int32 j field Smp.Bool c }
 public struct Swapped { field Smp.Bool b field Smp.Int32 i }
 public class C { public field Smp.Int32 i }
 public class OtherC { public field Smp.Int32 i }
 public model M {
   eventsource EvA srcA
   eventsink EvA sinkA
   eventsink EvB sinkB
   output field Smp.Int32 oi input field Smp.Int32 ii
   input field Smp.Float64 if64 input field Smp.Int16 ii16
   input field Smp.UInt32 iu32
   output field Smp.Duration oDuration input field Smp.Int64 ii64
   input field Smp.DateTime iDateTime
   output field Pair oPair input field OtherPair iPair input field Triple iTriple
   output field Short oShort input field OtherShort iShort input field Long iLong
   output field E oE input field E iE input field OtherE iOtherE
   output field S oS input field OtherS iS input field Swapped iSwapped
   output field C oC input field C iC input field OtherC iOtherC
 }
})";

}  // namespace

// ECSS-E-ST-40-08 5.2.7.3 and 5.2.7.4f.
TEST_F(DeploymentAssemblyValidatorTest, LinksConnectCompatibleEnds) {
  add("src/linked.xsmpcat", kLinkedTypes);
  auto link = [&, index = 0](std::string_view text) mutable {
    return build("xsmpasb", "assembly Links" + std::to_string(index++)
                                + " R: linked.M { " + std::string(text)
                                + " }\n");
  };
  clean(*link("event link srcA -> sinkA"));
  EXPECT_TRUE(
      has(*link("event link srcA -> sinkB"), "shall have the same Event Type"));
  for (const auto* good :
       {"oi -> ii", "oPair -> iPair", "oPair[0] -> ii", "oShort -> iShort",
        "oShort -> iLong", "oE -> iE", "oE -> iOtherE", "oS -> iS", "oC -> iC",
        "oC -> iOtherC", "oS.i -> ii"})
    clean(*link("field link " + std::string(good)));
  for (const auto* bad :
       {"oi -> if64", "oi -> ii16", "oi -> iu32", "oDuration -> ii64",
        "oDuration -> iDateTime", "oPair -> iTriple", "oS -> iSwapped"})
    EXPECT_TRUE(has(*link("field link " + std::string(bad)),
                    "Connected fields shall have equivalent types."))
        << bad;
  // An unsafe path asks not to be checked.
  EXPECT_FALSE(has(*link("field link oi -> unsafe if64"),
                   "Connected fields shall have equivalent types."));
}

TEST_F(DeploymentAssemblyValidatorTest, TemplateArgumentsFitTheirParameters) {
  add("src/sub.xsmpasb",
      "assembly <A = \"x\", N: int32 = 1> SubAsm\nR{A}{N}: demo.Child\n");
  clean(*build("xsmpasb", R"(assembly GoodArguments
Root: demo.Root { child += S: SubAsm<A = "y", N = 2> })"));
  const auto bad = build("xsmpasb", R"(assembly BadArguments
Root: demo.Root { child += S: SubAsm<A = "y", A = "z", N = "text"> })");
  EXPECT_TRUE(has(*bad, "Duplicated template argument name."));
  EXPECT_TRUE(has(*bad, "The value shall have the type of the parameter N."));
}

TEST_F(DeploymentAssemblyValidatorTest, InstanceNamesAndImplementations) {
  add("src/shapes.xsmpcat", R"(catalogue Shapes namespace shapes {
 public abstract model Abstract {}
 public model Concrete { container Abstract[2] kids container Abstract["a"] text }
})");
  EXPECT_TRUE(
      has(*build("xsmpasb", "assembly OfAbstract\nR: shapes.Abstract\n"),
          "shall not be an instance of an abstract Component."));
  // A placeholder expands to a name, which starts with a letter.
  EXPECT_TRUE(has(*build("xsmpasb",
                         "assembly <Msg = \"hello\"> Underscored\n"
                         "_{Msg}: shapes.Concrete\n"),
                  "The expanded name '_hello' is not valid"));
  clean(*build("xsmpasb",
               "assembly <Msg = \"hello\"> Lettered\n"
               "R{Msg}: shapes.Concrete\n"));
  // A bound that is no number gives no upper limit to report.
  EXPECT_FALSE(has(*build("xsmpasb",
                          "assembly NoLimit\nR: shapes.Concrete { text += K: "
                          "shapes.Concrete }\n"),
                   "shall not contain more than"));
}

TEST_F(DeploymentAssemblyValidatorTest,
       AssemblyChecksContainerUpperBoundsAndSiblingNames) {
  auto document = build(
      "xsmpasb",
      "assembly Instances\nRoot: demo.Root { child += Same child += Same }\n");
  EXPECT_TRUE(
      has(*document, "names shall be unique at the same hierarchy level"));
  EXPECT_TRUE(
      has(*document,
          "Container 'child' shall not contain more than 1 sub-instance(s)"));
  EXPECT_FALSE(has(*document, "without an explicit implementation"));
}

TEST_F(DeploymentAssemblyValidatorTest,
       MissingAndInvalidTemplateBindingsAreDiagnosed) {
  auto document =
      build("xsmpsed",
            "schedule <Root = \"root\", Target = \"bad-name\"> Patterns\ntask "
            "Main on DemoAsm { trig {Missing}.step trig {Target}.step }\n");
  EXPECT_TRUE(
      has(*document,
          "placeholder '{Missing}' shall resolve to a Template Argument"));
  EXPECT_TRUE(
      has(*document,
          "expanded path segment 'bad-name' is not valid for SMP Level 2"));
}

TEST_F(DeploymentAssemblyValidatorTest,
       NestedAssemblyOccurrenceReferenceBoundsIncludeImportedConnections) {
  add("src/nested.xsmpasb",
      "assembly NestedAsm\nNestedRoot: demo.Root { child += Child: demo.Child "
      "interface link logger -> Child }\n");
  auto document = build("xsmpasb",
                        "assembly Connections\nRoot: demo.System { bus += Bus: "
                        "NestedAsm interface link Bus.logger -> Bus.Child }\n");
  const auto* assembly =
      cursiv::ast_cast<xsmp::Assembly>(document->parseResult.value);
  ASSERT_NE(assembly, nullptr);
  const auto* child =
      cursiv::ast_cast<xsmp::SubInstance>(assembly->model->elements[0]);
  ASSERT_NE(child, nullptr);
  ASSERT_NE(cursiv::ast_cast<xsmp::AssemblyInstance>(child->instance), nullptr);
  EXPECT_TRUE(has(*document,
                  "The Reference 'logger' of instance '/Bus' shall not be "
                  "connected more than 1 time(s)."));
}

TEST_F(DeploymentAssemblyValidatorTest,
       ReusedNestedAssemblyOccurrencesHaveIndependentReferenceCounts) {
  add("src/nested.xsmpasb",
      "assembly NestedAsm\nNestedRoot: demo.Root { child += Child: demo.Child "
      "interface link logger -> Child }\n");
  auto document = build("xsmpasb",
                        "assembly Independent\nRoot: demo.System { bus += "
                        "Left: NestedAsm bus += Right: NestedAsm }\n");
  clean(*document);
}

TEST_F(DeploymentAssemblyValidatorTest,
       RecursiveAssemblyInstancesAreRejectedWithoutUnboundedExpansion) {
  auto document = build(
      "xsmpasb",
      "assembly Recursive\nRoot: demo.System { bus += Inner: Recursive }\n");
  EXPECT_TRUE(
      has(*document, "Recursive Assembly instantiation is not allowed."));
}

TEST_F(DeploymentAssemblyValidatorTest,
       UnusedAssemblyAndScheduleParametersWarn) {
  auto assembly = build(
      "xsmpasb", R"(assembly <Used = "Left", Unused = "Right"> UsedAssembly
configure {Used}Receiver { inValue = 1i32 }
Root: demo.Root { child += {Used}Receiver: demo.Child }
)");
  EXPECT_TRUE(has(*assembly, "The Template Parameter 'Unused' is not used."));
  EXPECT_FALSE(has(*assembly, "The Template Parameter 'Used' is not used."));
  auto schedule = build("xsmpsed",
                        "schedule <Root = \"root\", Unused = 2> "
                        "UsedSchedule\ntask Main { emit \"Boot\" }\n");
  EXPECT_TRUE(has(*schedule, "The Template Parameter 'Unused' is not used."));
  EXPECT_FALSE(has(*schedule, "The Template Parameter 'Root' is not used."));
}

TEST_F(
    DeploymentAssemblyValidatorTest,
    InvalidExpandedInstanceNamesAreDiagnosedAndDeclaredMissingValuesRemainKnown) {
  auto document =
      build("xsmpasb", R"(assembly <Missing: string, Bad = "1bad"> InvalidNames
Root: demo.Root { child += {Bad}: demo.Child }
)");
  EXPECT_TRUE(
      has(*document, "The expanded name '1bad' is not valid for SMP Level 2."));
  EXPECT_TRUE(has(*document, "A template parameter needs a value."));
  EXPECT_FALSE(has(*document, "placeholder '{Missing}'"));
}

TEST_F(DeploymentAssemblyValidatorTest, AnEmptyTemplateValueIsAWrittenValue) {
  auto document = build("xsmpasb", R"(assembly <Empty = ""> EmptyValue
Root: demo.Root { child += {Empty}Child: demo.Child }
)");
  EXPECT_FALSE(has(*document, "A template parameter needs a value."));
}

TEST_F(DeploymentAssemblyValidatorTest,
       ImportedOccurrenceBindingsSurviveMultipleDescendants) {
  add("src/nested-types.xsmpcat", R"(catalogue NestedTypes namespace nested {
 public model Child { field Smp.Int32 count }
 public model Group { container Child child }
 public model Root { container Group group }
 public model System { container Root[*] bus }
})");
  add("src/imported.xsmpasb", R"(assembly <Target="default"> Imported
Root: nested.Root { group += Group: nested.Group { child += {Target}: nested.Child } }
)");
  auto document = build("xsmpasb", R"(assembly ImportedPaths
configure Left.Group.leaf { count = 1 }
configure Right.Group.other { count = 2 }
Root: nested.System {
 bus += Left: Imported<Target="leaf">
 bus += Right: Imported<Target="other">
}
)");
  clean(*document);
  for (const auto* node : xsmp::descendantsOf(*document->parseResult.value))
    if (const auto* segment =
            cursiv::ast_cast<xsmp::ConcretePathNamedSegment>(node))
      EXPECT_NE(segment->reference.get(), nullptr)
          << segment->reference.refText;
}

// An Int32 template parameter or argument holds a value of 32 bits, reported on
// the value itself.
TEST_F(DeploymentAssemblyValidatorTest, Int32TemplateValuesHold32Bits) {
  for (const auto& [value, valid] :
       std::initializer_list<std::pair<std::string_view, bool>>{
           {"-2147483649", false},
           {"-2147483648", true},
           {"-1", true},
           {"0", true},
           {"1", true},
           {"2147483647", true},
           {"2147483648", false},
           {"9007199254740993", false}}) {
    const std::string v(value);
    const auto suffix = std::to_string(documents.size());
    const auto templ = add(
        "src/template" + suffix + ".xsmpasb",
        "assembly <Count=" + v + "> Template" + suffix + " Child: demo.Root");
    const auto assembly =
        add("src/runtime" + suffix + ".xsmpasb",
            "assembly Runtime" + suffix
                + " Root: demo.Root { child += Child: Template" + suffix
                + "<Count=" + v + "> }");
    const auto schedule = build(
        "xsmpsed", "schedule <Root=\"root\", Count=" + v + "> Tasks" + suffix
                       + " task Worker {} task Main { execute Worker<Count=" + v
                       + "> }");
    for (const auto& [document, count] :
         {std::pair{templ, 1}, std::pair{assembly, 1},
          std::pair{schedule, 2}}) {
      std::vector<std::string_view> found;
      for (const auto& diagnostic : document->diagnostics)
        if (diagnostic.message.starts_with("An Int32 template value")) {
          EXPECT_EQ(diagnostic.message,
                    "An Int32 template value shall be between -2147483648 and "
                    "2147483647.");
          found.push_back(document->textDocument().getText().substr(
              diagnostic.range.begin,
              diagnostic.range.end - diagnostic.range.begin));
        }
      EXPECT_EQ(found, std::vector<std::string_view>(valid ? 0 : count, value))
          << document->uri << ' ' << value;
    }
  }
}

// A runtime DateTime or Duration is written to SMP as it stands, so it shall
// have the lexical form of XML Schema and be a real date.
TEST_F(DeploymentAssemblyValidatorTest,
       RuntimeTemporalValuesAreXmlSchemaForms) {
  add("src/temporal.xsmpcat", R"(catalogue Temporal namespace temporal {
    /** @uuid 9436123a-301a-4ab1-ac97-123679609451 */
    public model DateTimeRoot { field Smp.DateTime value public property Smp.DateTime setting }
    /** @uuid 9436123a-301a-4ab1-ac97-123679609452 */
    public model DurationRoot { field Smp.Duration value public property Smp.Duration setting }
})");

  struct Case {
    std::string_view kind;
    std::string_view text;
    bool valid;
  };

  const Case cases[] = {
      {"DateTime", "2024-02-29T12:34:56.123456789Z", true},
      {"DateTime", "2000-02-29T00:00:00", true},
      {"DateTime", "2024-12-31T24:00:00Z", true},
      {"DateTime", "2024-01-01T00:00:00+14:00", true},
      {"DateTime", "2024-01-01T00:00:00-05:30", true},
      {"DateTime", "2024-02-31T00:00:00Z", false},
      {"DateTime", "1900-02-29T00:00:00Z", false},
      {"DateTime", "2024-01-01T24:00:00.1Z", false},
      {"DateTime", "2024-01-01T00:00:00+14:01", false},
      {"DateTime", "2024-01-01T00:00:00,1Z", false},
      {"DateTime", "2024-01-01", false},
      {"DateTime", "0000-01-01T00:00:00Z", false},
      {"DateTime", "not-a-date", false},
      {"DateTime", "", false},
      {"Duration", "PT0S", true},
      {"Duration", "-P1DT2H3M4.123456789S", true},
      {"Duration", "P2D", true},
      {"Duration", "not-a-duration", false},
      {"Duration", "", false},
      {"Duration", "PT", false},
      {"Duration", "+P1D", false},
      {"Duration", "P-1D", false},
      {"Duration", "pt1s", false},
      {"Duration", "PT1,5S", false},
  };
  for (const auto& [kind, text, valid] : cases) {
    const auto isDateTime = kind == "DateTime";
    const auto root = "temporal." + std::string(kind) + "Root";
    const auto literal =
        "\"" + std::string(text) + "\"" + (isDateTime ? "dt" : "d");
    const auto n = std::to_string(documents.size());
    const auto assembly =
        build("xsmpasb", "assembly Runtime" + n + " Root: " + root
                             + " { value = " + literal + " }");
    const auto config =
        build("xsmpcfg", "configuration Config" + n + " /Root: " + root
                             + " { value = " + literal + " }");
    const auto when = "\"" + std::string(text) + "\"";
    const auto schedule = build(
        "xsmpsed", "schedule <Root=\"root\"> Tasks" + n + " "
                       + (isDateTime ? "epoch " + when : "") + " task Main on "
                       + root + " { property setting = " + literal + " } "
                       + (isDateTime ? "" : "event Main simulation " + when));
    for (const auto& [document, count] :
         {std::pair{assembly, 1}, std::pair{config, 1},
          std::pair{schedule, 2}}) {
      std::vector<std::string> errors;
      for (const auto& diagnostic : document->diagnostics)
        if (diagnostic.severity == cursiv::DiagnosticSeverity::Error)
          errors.push_back(diagnostic.message);
      EXPECT_EQ(errors.size(), valid ? 0u : static_cast<std::size_t>(count))
          << document->uri << ' ' << kind << " \"" << text << '"';
      for (const auto& error : errors)
        EXPECT_NE(error.find("valid " + std::string(kind)), std::string::npos)
            << error;
    }
  }
}

// Field links and transfers connect fields of equivalent types: same primitive
// kind, an Enumeration as an Int32, arrays and structures shape by shape.
TEST_F(DeploymentAssemblyValidatorTest, ConnectedFieldsHaveEquivalentTypes) {
  struct Case {
    std::string_view from;
    std::string_view to;
    bool compatible;
  };

  const Case cases[] = {
      {"Smp.Int32", "Smp.Bool", false},
      {"Smp.Int32", "Smp.Int32", true},
      {"Smp.Int32", "Count", true},
      {"Mode", "Smp.Int32", true},
      {"Smp.Int64", "Smp.Duration", false},
      {"Pair", "OtherPair", true},
      {"Pair", "Triple", false},
      {"Pair", "Flags", false},
      {"Pair", "SimplePair", false},
      {"Payload", "Equivalent", true},
      {"Payload", "WrongShape", false},
      {"Payload", "WrongKind", false},
      {"Payload", "Pair", false},
      {"Cycle", "OtherCycle", true},
  };
  std::string fields;
  for (std::size_t i = 0; i < std::size(cases); ++i)
    fields += " output field " + std::string(cases[i].from) + " o"
              + std::to_string(i) + " input field " + std::string(cases[i].to)
              + " i" + std::to_string(i) + "\n";
  add("src/connected.xsmpcat", R"(catalogue Connected namespace connected {
 public integer Count extends Smp.Int32 in 0 ... 10
 public enum Mode { Off = 0 }
 public array Pair = Smp.Int32[2]
 public array OtherPair = Count[2]
 public array Triple = Smp.Int32[3]
 public array Flags = Smp.Bool[2]
 @SimpleArray public array SimplePair = Smp.Int32[2]
 public struct Payload { field Pair values field Smp.Bool flag }
 public struct Equivalent { field OtherPair renamed field Smp.Bool other }
 public struct WrongShape { field Pair values }
 public struct WrongKind { field Pair values field Smp.Int32 flag }
 public array Cycle = Cycle[1]
 public array OtherCycle = OtherCycle[1]
 public model Root {
)" + fields + " }\n}\n");
  build("xsmpasb", "assembly Connected\nRoot: connected.Root\n");
  for (std::size_t i = 0; i < std::size(cases); ++i) {
    for (const auto unsafe : {false, true}) {
      const auto n = std::to_string(i);
      const auto connection =
          std::string(unsafe ? "unsafe " : "") + "o" + n + " -> i" + n;
      const auto id = n + (unsafe ? "u" : "");
      const auto assembly =
          build("xsmpasb", "assembly Runtime" + id
                               + " Root: connected.Root { field link "
                               + connection + " }");
      const auto links = build("xsmplnk", "link Connections" + id
                                              + " for Connected . { field link "
                                              + connection + " }");
      const auto schedule =
          build("xsmpsed", "schedule <Root=\"root\"> Tasks" + id
                               + " task Main on connected.Root { transfer "
                               + connection + " }");
      for (const auto* document : {&assembly, &links, &schedule}) {
        std::vector<std::string> errors;
        for (const auto& diagnostic : (*document)->diagnostics)
          if (diagnostic.severity == cursiv::DiagnosticSeverity::Error)
            errors.push_back(diagnostic.message);
        const auto expected =
            cases[i].compatible || unsafe
                ? std::vector<std::string>{}
                : std::vector<std::string>{
                      "Connected fields shall have equivalent types."};
        EXPECT_EQ(errors, expected) << (*document)->uri << ' ' << cases[i].from
                                    << " -> " << cases[i].to;
      }
    }
  }
}
