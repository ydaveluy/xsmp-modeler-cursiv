#include <gtest/gtest.h>

#include <cursiv/text/Position.hpp>
#include <cursiv/text/Range.hpp>
#include <cursiv/utils/JsonValue.hpp>
#include <filesystem>
#include <string>
#include <xsmp/Json.hpp>
#include <xsmp/XsmpprojectLspModule.hpp>

#include "support/Files.hpp"
#include "support/LspTestSupport.hpp"

// The cases of `formatting-options-contracts.json` give what xsmp-modeler
// gives, but for two deliberate differences. A selection formats every line it
// holds, also in a construction that starts before it (the xsmpasb and xsmpsed
// cases with a range). The margin of a comment is written like the code's, with
// tabs when the options ask for them.
TEST(XsmpcatFormatter, OptionsAndSelectionContracts) {
  using namespace xsmp;
  const auto fixture = cursiv::JsonValue::parse(
      xsmp::readFile(std::filesystem::path(XSMP_FIXTURES_DIR)
                     / "lsp/formatting-options-contracts.json"));
  ASSERT_EQ(fixture.object().at("cases").array().size(), 36U);
  for (const auto& value : fixture.object().at("cases").array()) {
    const auto& row = value.object();
    SCOPED_TRACE(stringAt(row, "name"));
    auto ws = xsmp::xsmpcatWorkspace();
    auto& shared = ws.shared();
    ws.registerLanguage(xsmp::createXsmpprojectServices(shared));
    ASSERT_TRUE(xsmp::registerXsmpasbServices(shared));
    ASSERT_TRUE(xsmp::registerXsmpcfgServices(shared));
    ASSERT_TRUE(xsmp::registerXsmplnkServices(shared));
    ASSERT_TRUE(xsmp::registerXsmpsedServices(shared));
    const auto language = stringAt(row, "language");
    cursiv::lsp::FormattingOptions options;
    options.tabSize = row.at("options").object().at("tabSize").integer();
    options.insertSpaces =
        row.at("options").object().at("insertSpaces").boolean();
    std::optional<cursiv::Range> range;
    if (const auto* selection = row.find("range")) {
      const auto position = [](const Json& value) {
        const auto& p = value.object();
        return cursiv::Position{
            .line = static_cast<std::uint32_t>(p.at("line").integer()),
            .character =
                static_cast<std::uint32_t>(p.at("character").integer())};
      };
      range = cursiv::Range{.start = position(selection->object().at("start")),
                            .end = position(selection->object().at("end"))};
    }
    // A project document is known by its file name.
    cursiv::test::expectFormatting(
        ws.language(language),
        {.before = stringAt(row, "before"),
         .after = stringAt(row, "after"),
         .parseOptions = xsmp::documentAt(
             language == "xsmpproject" ? "file:///format/xsmp.project"
                                       : "file:///format/case." + language),
         .range = range,
         .options = options});
  }
}

// Formatting `not-formatted.xsmpcat` must reproduce `formatted.xsmpcat` byte
// for byte.
TEST(XsmpcatFormatter, FormatsReferenceFileExactly) {
  auto ws = xsmp::xsmpcatWorkspace();
  const std::filesystem::path fixtures = XSMP_FIXTURES_DIR;
  cursiv::test::expectFormatting(
      ws.language("xsmpcat"),
      {.before = xsmp::readFile(fixtures / "lsp/not-formatted.xsmpcat"),
       .after = xsmp::readFile(fixtures / "lsp/formatted.xsmpcat")});
}

// Shorthand multiplicities collapse: `Sensor   *   sensors` becomes
// `Sensor* sensors` and `ILogger   +   loggers` becomes `ILogger+ loggers` (no
// space before the multiplicity marker, one space after).
TEST(XsmpcatFormatter, ShorthandMultiplicityNoExtraSpaces) {
  auto ws = xsmp::xsmpcatWorkspace();
  cursiv::test::expectFormatting(
      ws.language("xsmpcat"),
      {.before = "catalogue test\n"
                 "namespace demo\n"
                 "{\n"
                 "    model Platform\n"
                 "    {\n"
                 "        container    Sensor   *   sensors\n"
                 "        reference    ILogger   +   loggers\n"
                 "    }\n"
                 "}\n",
       .after = "catalogue test\n"
                "namespace demo\n"
                "{\n"
                "    model Platform\n"
                "    {\n"
                "        container Sensor* sensors\n"
                "        reference ILogger+ loggers\n"
                "    }\n"
                "}\n"});
}

TEST(XsmpcatFormatter, EntryPointBodyAndItsSections) {
  auto ws = xsmp::xsmpcatWorkspace();
  cursiv::test::expectFormatting(
      ws.language("xsmpcat"),
      {.before = "catalogue c\nnamespace n\n{\n    model M\n    {\n        "
                 "entrypoint go  {  in  a out   b }\n    }\n}\n",
       .after = "catalogue c\nnamespace n\n{\n    model M\n    {\n        "
                "entrypoint go\n        {\n            in a\n            out "
                "b\n        }\n    }\n}\n"});
  // What is already laid out stays so, with the comment on its section.
  const std::string laidOut =
      "catalogue c\nnamespace n\n{\n    model M\n    {\n        entrypoint "
      "go\n        {\n            /** The input. */\n            in a\n"
      "            out b\n        }\n    }\n}\n";
  cursiv::test::expectFormatting(ws.language("xsmpcat"),
                                 {.before = laidOut, .after = laidOut});
}

TEST(XsmpcatFormatter, AttributeStaysOnTheLineItWasWrittenOn) {
  auto ws = xsmp::xsmpcatWorkspace();
  const std::string head = "catalogue c\nnamespace n\n{\n    ";
  cursiv::test::expectFormatting(
      ws.language("xsmpcat"),
      {.before = head + "@Attr(1)   private primitive P\n}\n",
       .after = head + "@Attr(1) private primitive P\n}\n"});
  cursiv::test::expectFormatting(
      ws.language("xsmpcat"),
      {.before = head + "@Attr(1)\n  private primitive P\n}\n",
       .after = head + "@Attr(1)\n    private primitive P\n}\n"});
}

TEST(XsmpcatFormatter, BuiltInNamesFollowTheirDollar) {
  auto ws = xsmp::xsmpcatWorkspace();
  const std::string head =
      "catalogue c\nnamespace n\n{\n    struct S\n    {\n        constant "
      "Smp.Float64 ";
  cursiv::test::expectFormatting(ws.language("xsmpcat"),
                                 {.before = head + "a = $ PI\n    }\n}\n",
                                  .after = head + "a = $PI\n    }\n}\n"});
  cursiv::test::expectFormatting(
      ws.language("xsmpcat"), {.before = head + "a = $ sin ( 1 )\n    }\n}\n",
                               .after = head + "a = $sin(1)\n    }\n}\n"});
}
