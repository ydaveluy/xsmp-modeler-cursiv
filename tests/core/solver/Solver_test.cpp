#include <gtest/gtest.h>

#include <cmath>
#include <cstdint>
#include <cursiv/validation/ValidationAcceptor.hpp>
#include <cursiv/workspace/Document.hpp>
#include <limits>
#include <map>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
#include <xsmp/Builtins.hpp>
#include <xsmp/CliWorkspace.hpp>
#include <xsmp/LspModule.hpp>
#include <xsmp/ast.hpp>
#include <xsmp/solver/Solver.hpp>
#include <xsmp/utils/XsmpDocumentation.hpp>

#include "support/DiagnosticTestSupport.hpp"

namespace {

const xsmp::Expression* constantValue(const xsmp::Catalogue& catalogue,
                                      std::string_view name) {
  for (const auto* node : xsmp::descendantsOf(catalogue)) {
    if (const auto* constant = cursiv::ast_cast<const xsmp::Constant>(node);
        constant != nullptr && constant->name == name) {
      return constant->value;
    }
  }
  return nullptr;
}

std::int64_t asInt(const xsmp::SolverValue& value) {
  return static_cast<std::int64_t>(value.integral);
}

}  // namespace

class SolverTest : public ::testing::Test {
 protected:
  void SetUp() override {
    _ws = xsmp::TestWorkspace::withShared<xsmp::XsmpSharedServices>();
    auto& shared = _ws.shared<xsmp::XsmpSharedServices>();
    shared.projectManager = std::make_unique<xsmp::ProjectManager>(shared);
    _ws.registerLanguage(xsmp::createXsmpcatServices(shared));
    _document = xsmp::parse(_ws, "xsmpcat",
                            "catalogue test\n"
                            "namespace demo\n"
                            "{\n"
                            "  primitive I32\n"
                            "  enum Color { Red = 0, Green = 1, Blue = 2 }\n"
                            "  struct K\n"
                            "  {\n"
                            "    constant I32 hex = 0xFF\n"
                            "    constant I32 micros = 42us\n"
                            "    constant I32 oct = 017\n"
                            "    constant I32 grouped = 1'000\n"
                            "    constant I32 arith = 1 + 2 * 3\n"
                            "    constant I32 division = 10 / 3\n"
                            "    constant I32 remainder = 7 % 3\n"
                            "    constant I32 shift = 1 << 4\n"
                            "    constant I32 bitor = 240 | 15\n"
                            "    constant I32 negative = 0 - 5\n"
                            "    constant I32 complement = ~ 0\n"
                            "    constant I32 compare = 5 > 3\n"
                            "    constant I32 logical = true && false\n"
                            "    constant I32 ratio = 3.0 / 2.0\n"
                            "    constant I32 single = 2.5f\n"
                            "    constant I32 piConst = $PI\n"
                            "    constant I32 root = $sqrt(16.0)\n"
                            "    constant I32 colorRef = Color.Green\n"
                            "  }\n"
                            "}\n");
    _catalogue =
        cursiv::ast_cast<xsmp::Catalogue>(_document->parseResult.value);
  }

  std::optional<xsmp::SolverValue> eval(std::string_view constant) {
    return xsmp::getValue(constantValue(*_catalogue, constant));
  }

  xsmp::TestWorkspace _ws;
  std::shared_ptr<cursiv::Document> _document;
  const xsmp::Catalogue* _catalogue = nullptr;
};

TEST_F(SolverTest, IntegerLiterals) {
  ASSERT_TRUE(_catalogue);
  EXPECT_EQ(asInt(*eval("hex")), 255);
  EXPECT_EQ(asInt(*eval("micros")), 42'000);  // 42 * 1000 ns
  EXPECT_EQ(asInt(*eval("oct")), 15);         // 017 octal
  EXPECT_EQ(asInt(*eval("grouped")), 1'000);  // digit separators stripped
  EXPECT_EQ(eval("hex")->type, xsmp::PTK::Int32);
}

TEST_F(SolverTest, Arithmetic) {
  EXPECT_EQ(asInt(*eval("arith")), 7);        // 1 + 2 * 3
  EXPECT_EQ(asInt(*eval("division")), 3);     // 10 / 3
  EXPECT_EQ(asInt(*eval("remainder")), 1);    // 7 % 3
  EXPECT_EQ(asInt(*eval("shift")), 16);       // 1 << 4
  EXPECT_EQ(asInt(*eval("bitor")), 255);      // 240 | 15
  EXPECT_EQ(asInt(*eval("negative")), -5);    // 0 - 5
  EXPECT_EQ(asInt(*eval("complement")), -1);  // ~0
}

TEST_F(SolverTest, BooleanResults) {
  auto compare = eval("compare");
  ASSERT_TRUE(compare);
  EXPECT_EQ(compare->type, xsmp::PTK::Bool);
  EXPECT_TRUE(compare->boolean);  // 5 > 3

  auto logical = eval("logical");
  ASSERT_TRUE(logical);
  EXPECT_EQ(logical->type, xsmp::PTK::Bool);
  EXPECT_FALSE(logical->boolean);  // true && false
}

TEST_F(SolverTest, Floats) {
  auto ratio = eval("ratio");
  ASSERT_TRUE(ratio);
  EXPECT_EQ(ratio->type, xsmp::PTK::Float64);
  EXPECT_DOUBLE_EQ(ratio->floating, 1.5);

  auto single = eval("single");
  ASSERT_TRUE(single);
  EXPECT_EQ(single->type, xsmp::PTK::Float32);
  EXPECT_FLOAT_EQ(static_cast<float>(single->floating), 2.5F);
}

TEST_F(SolverTest, BuiltIns) {
  auto pi = eval("piConst");
  ASSERT_TRUE(pi);
  EXPECT_EQ(pi->type, xsmp::PTK::Float64);
  EXPECT_NEAR(pi->floating, 3.14159265358979, 1e-9);

  auto root = eval("root");
  ASSERT_TRUE(root);
  EXPECT_DOUBLE_EQ(root->floating, 4.0);  // sqrt(16.0)
}

TEST_F(SolverTest, EnumerationReference) {
  auto color = eval("colorRef");
  ASSERT_TRUE(color);
  EXPECT_EQ(color->type, xsmp::PTK::Enum);
  ASSERT_NE(color->literal, nullptr);
  EXPECT_EQ(color->literal->name, "Green");
}

TEST(Solver, IsoDateTimesRetainNanosecondsAndOffsets) {
  auto ws = xsmp::TestWorkspace::withShared<xsmp::XsmpSharedServices>();
  auto& shared = ws.shared<xsmp::XsmpSharedServices>();
  shared.projectManager = std::make_unique<xsmp::ProjectManager>(shared);
  ws.registerLanguage(xsmp::createXsmpcatServices(shared));
  auto document = xsmp::parse(ws, "xsmpcat", R"(catalogue Dates namespace n {
   struct K {
    constant Smp.String8 utc = "2022-10-22T09:07:44.101010101Z"
    constant Smp.String8 offset = "2022-10-22T11:07:44.101010101+02:00"
    constant Smp.String8 before = "1969-12-31T23:59:59.5Z"
    constant Smp.String8 invalid = "2022-10-22T09:07:60Z"
   }
  })");
  const auto* catalogue =
      cursiv::ast_cast<xsmp::Catalogue>(document->parseResult.value);
  ASSERT_NE(catalogue, nullptr);
  for (auto name : {"utc", "offset"}) {
    const auto value =
        xsmp::getValueAs(constantValue(*catalogue, name), xsmp::PTK::DateTime);
    ASSERT_TRUE(value);
    EXPECT_EQ(asInt(*value), 719701664101010101LL);
  }
  const auto before = xsmp::getValueAs(constantValue(*catalogue, "before"),
                                       xsmp::PTK::DateTime);
  ASSERT_TRUE(before);
  EXPECT_EQ(asInt(*before), -946728000500000000LL);
  EXPECT_FALSE(xsmp::getValueAs(constantValue(*catalogue, "invalid"),
                                xsmp::PTK::DateTime));
}

TEST(Solver, UnsignedProductsAndLeftShiftsWrapAndHugeDurationsAreInvalid) {
  auto ws = xsmp::TestWorkspace::withShared<xsmp::XsmpSharedServices>();
  auto& shared = ws.shared<xsmp::XsmpSharedServices>();
  shared.projectManager = std::make_unique<xsmp::ProjectManager>(shared);
  ws.registerLanguage(xsmp::createXsmpcatServices(shared));
  auto document =
      xsmp::parse(ws, "xsmpcat", R"(catalogue Arithmetic namespace n {
   struct K {
    constant Smp.UInt64 product = 0xffffffffffffffffUL * 0xffffffffffffffffUL
    constant Smp.Int64 signedShift = -1L << 63
    constant Smp.String8 largeDuration = "P999999999999999999999999999999999D"
    constant Smp.String8 outsideInt64 = "P106752D"
    constant Smp.String8 insideInt64 = "P106751D"
   }
  })");
  const auto* catalogue =
      cursiv::ast_cast<xsmp::Catalogue>(document->parseResult.value);
  ASSERT_NE(catalogue, nullptr);
  const auto product = xsmp::getValue(constantValue(*catalogue, "product"));
  const auto signedShift =
      xsmp::getValue(constantValue(*catalogue, "signedShift"));
  ASSERT_TRUE(product);
  EXPECT_EQ(product->integral, 1u);
  ASSERT_TRUE(signedShift);
  EXPECT_EQ(asInt(*signedShift), std::numeric_limits<std::int64_t>::min());
  // A Duration of more than 64 bits, or whose total in nanoseconds does not
  // fit an Int64, is invalid.
  EXPECT_FALSE(xsmp::getValueAs(constantValue(*catalogue, "largeDuration"),
                                xsmp::PTK::Duration));
  EXPECT_FALSE(xsmp::getValueAs(constantValue(*catalogue, "outsideInt64"),
                                xsmp::PTK::Duration));
  const auto inside = xsmp::getValueAs(constantValue(*catalogue, "insideInt64"),
                                       xsmp::PTK::Duration);
  ASSERT_TRUE(inside);
  EXPECT_EQ(asInt(*inside), 9223286400000000000LL);
}

TEST(Solver, DurationValidationFollowsTheDayTimeDurationOfTheStandard) {
  for (auto text : {"P0D", "PT0S", "PT0.000000001S", "PT0.1S", "PT1S", "-PT1S",
                    "P2DT1M", "-P2DT1M0.000000001S", "PT1.1234567891S"})
    EXPECT_TRUE(xsmp::isValidDuration(text)) << text;
  for (auto text : {"P2", "PT", "garbagePT1Sgarbage", "PT1H30", "pt1s", "+PT1S",
                    "PT+1S", "PT-1S", "P-2D", "PT1,5S", "PT1.S", "P106752D"})
    EXPECT_FALSE(xsmp::isValidDuration(text)) << text;
  EXPECT_EQ(xsmp::durationNanoseconds("-PT1.5S"), -1'500'000'000);
  EXPECT_FALSE(xsmp::durationNanoseconds("PT"));
  EXPECT_EQ(xsmp::durationNanoseconds("PT9223372036.854775807S"),
            std::numeric_limits<std::int64_t>::max());
  EXPECT_FALSE(xsmp::durationNanoseconds("PT9223372036.854775808S"));
  EXPECT_EQ(xsmp::durationNanoseconds("-PT9223372036.854775808S"),
            std::numeric_limits<std::int64_t>::min());
  EXPECT_FALSE(xsmp::durationNanoseconds("-PT9223372036.854775809S"));
  EXPECT_EQ(xsmp::durationNanoseconds("PT0S"), 0);
  EXPECT_EQ(xsmp::durationNanoseconds("-PT0.000000001S"), -1);
}

// A DateTime counts nanoseconds from 2000-01-01T12:00:00Z and holds 64 bits of
// them, roughly from 1710 to 2290.
TEST(Solver, DateTimeCountsFromTheStandardReferenceTime) {
  auto ws = xsmp::TestWorkspace::withShared<xsmp::XsmpSharedServices>();
  auto& shared = ws.shared<xsmp::XsmpSharedServices>();
  shared.projectManager = std::make_unique<xsmp::ProjectManager>(shared);
  ws.registerLanguage(xsmp::createXsmpcatServices(shared));
  auto document =
      xsmp::parse(ws, "xsmpcat", R"(catalogue Reference namespace n {
   struct K {
    constant Smp.String8 origin = "2000-01-01T12:00:00Z"
    constant Smp.String8 before = "2000-01-01T11:59:59Z"
   }
  })");
  const auto* catalogue =
      cursiv::ast_cast<xsmp::Catalogue>(document->parseResult.value);
  ASSERT_NE(catalogue, nullptr);
  const auto origin = xsmp::getValueAs(constantValue(*catalogue, "origin"),
                                       xsmp::PTK::DateTime);
  ASSERT_TRUE(origin);
  EXPECT_EQ(asInt(*origin), 0);
  const auto before = xsmp::getValueAs(constantValue(*catalogue, "before"),
                                       xsmp::PTK::DateTime);
  ASSERT_TRUE(before);
  EXPECT_EQ(asInt(*before), -1'000'000'000);
  EXPECT_TRUE(xsmp::isValidDateTime("2270-01-01T00:00:00Z"));
  EXPECT_FALSE(xsmp::isValidDateTime("1690-01-01T00:00:00Z"));
}

namespace {

class SolverExpressions : public ::testing::Test {
 protected:
  xsmp::TestWorkspace ws =
      xsmp::TestWorkspace::withShared<xsmp::XsmpSharedServices>();

  std::shared_ptr<cursiv::Document> document;

  // With `builtins`, constants have their `Smp` types, which a read of a
  // Constant needs.
  void parse(std::string_view body, bool builtins = false) {
    auto& shared = ws.shared<xsmp::XsmpSharedServices>();
    shared.projectManager = std::make_unique<xsmp::ProjectManager>(shared);
    ws.registerLanguage(xsmp::createXsmpcatServices(shared));
    if (builtins) xsmp::loadXsmpcatBuiltins(shared);
    document =
        xsmp::parse(ws, "xsmpcat",
                    "catalogue test namespace demo { public interface I { "
                        + std::string(body) + " } }");
    ASSERT_TRUE(document->parseResult.accepted);
  }

  const xsmp::Expression* expression(std::string_view name) const {
    const auto* catalogue =
        cursiv::ast_cast<xsmp::Catalogue>(document->parseResult.value);
    return catalogue ? constantValue(*catalogue, name) : nullptr;
  }

  // The value of the constant `name`, in the type of its expression, and what
  // its evaluation reports.
  std::pair<std::optional<xsmp::SolverValue>, std::vector<std::string>>
  evaluated(std::string_view name) const {
    std::vector<std::string> messages;
    auto sink = [&](cursiv::Diagnostic&& diagnostic) {
      messages.push_back(std::move(diagnostic.message));
    };
    cursiv::ValidationAcceptor accept(sink, *document, "xsmp");
    auto value = xsmp::getValue(expression(name), &accept);
    return {std::move(value), std::move(messages)};
  }
};

// An expression with its expected value and type, checked one by one under
// the constants `declarations`.
struct Evaluation {
  const char* text;
  std::int64_t value;
  xsmp::PTK type;
};

}  // namespace

TEST_F(SolverExpressions, EveryComparisonOperator) {
  parse(R"(
    constant Bool intLess = 1 < 2
    constant Bool intLessFalse = 2 < 1
    constant Bool intGreater = 2 > 1
    constant Bool intLessEqual = 2 <= 2
    constant Bool intGreaterEqual = 2 >= 3
    constant Bool intEqual = 2 == 2
    constant Bool intNotEqual = 2 != 3
    constant Bool floatLess = 1.5 < 2.5
    constant Bool floatGreaterEqual = 2.5 >= 2.5
    constant Bool boolEqual = true == false
    constant Bool boolNotEqual = true != false
  )");
  for (const auto& [name, expected] :
       std::initializer_list<std::pair<std::string_view, bool>>{
           {"intLess", true},
           {"intLessFalse", false},
           {"intGreater", true},
           {"intLessEqual", true},
           {"intGreaterEqual", false},
           {"intEqual", true},
           {"intNotEqual", true},
           {"floatLess", true},
           {"floatGreaterEqual", true},
           {"boolEqual", false},
           {"boolNotEqual", true}}) {
    const auto value = xsmp::getValue(expression(name));
    ASSERT_TRUE(value) << name;
    EXPECT_EQ(value->type, xsmp::PTK::Bool) << name;
    EXPECT_EQ(value->boolean, expected) << name;
  }
}

TEST_F(SolverExpressions, CircularConstantReferencesAreLinkedAndReturnNoValue) {
  parse("constant Int32 A = B constant Int32 B = A constant Int32 Self = Self");
  const auto* reference =
      cursiv::ast_cast<xsmp::NamedElementReference>(expression("A"));
  ASSERT_NE(reference, nullptr);
  ASSERT_TRUE(reference->value);
  ASSERT_NE(reference->value.get<xsmp::Constant>(), nullptr);
  EXPECT_EQ(reference->value.get<xsmp::Constant>()->name, "B");
  for (auto name : {"A", "B", "Self"})
    EXPECT_FALSE(xsmp::getValue(expression(name))) << name;
}

TEST_F(SolverExpressions, OctalLiteralUsesBaseEight) {
  parse("constant Int32 oct = 017");
  const auto value = xsmp::getValue(expression("oct"));
  ASSERT_TRUE(value);
  EXPECT_EQ(value->integral, 15u);
}

TEST_F(SolverExpressions, OutOfRangeChar8ConversionReturnsNoValue) {
  parse("constant Char8 c = 0x110000");
  EXPECT_FALSE(xsmp::getValueAs(expression("c"), xsmp::PTK::Char8));
}

TEST_F(SolverExpressions, DivisionByZeroDiagnostic) {
  parse("constant Int32 z = 1 / 0");
  std::vector<cursiv::Diagnostic> diagnostics;
  auto sink = [&](cursiv::Diagnostic&& diagnostic) {
    diagnostics.push_back(std::move(diagnostic));
  };
  cursiv::ValidationAcceptor accept(sink, *document, "xsmp");
  EXPECT_FALSE(xsmp::getValue(expression("z"), &accept));
  ASSERT_EQ(diagnostics.size(), 1u);
  EXPECT_EQ(diagnostics.front().message, "Division by zero.");
}

namespace {

std::vector<std::string> messagesOf(const cursiv::Document& document,
                                    const xsmp::Expression* expression) {
  std::vector<std::string> messages;
  auto sink = [&](cursiv::Diagnostic&& diagnostic) {
    messages.push_back(std::move(diagnostic.message));
  };
  cursiv::ValidationAcceptor accept(sink, document, "xsmp");
  const auto* constant = cursiv::ast_cast<xsmp::Constant>(expression->parent);
  if (!constant || !constant->type.get()) {
    ADD_FAILURE() << "A constant with a resolved type is expected.";
    return messages;
  }
  (void)xsmp::getValueAs(expression, *constant->type.get(), &accept);
  return messages;
}

}  // namespace

// As in C++, a decimal without `u` is signed, while another base may be
// unsigned.
TEST_F(SolverExpressions, DecimalLiteralsAreSigned) {
  parse(R"(
    constant Int64 negated = -4294967295
    constant Int32 lowest = -2147483648
    constant Int64 decimal = 2147483648
    constant Int64 hexadecimal = 0xFFFFFFFF
    constant Int64 wrapped = -0xFFFFFFFF
  )",
        true);
  const auto negated = xsmp::getValue(expression("negated"));
  ASSERT_TRUE(negated);
  EXPECT_EQ(asInt(*negated), -4294967295LL);
  EXPECT_EQ(negated->type, xsmp::PTK::Int64);
  EXPECT_TRUE(messagesOf(*document, expression("lowest")).empty());
  EXPECT_EQ(xsmp::getValue(expression("decimal"))->type, xsmp::PTK::Int64);
  EXPECT_EQ(xsmp::getValue(expression("hexadecimal"))->type, xsmp::PTK::UInt32);
  EXPECT_EQ(asInt(*xsmp::getValue(expression("wrapped"))), 1);
}

// As in C++, a small kind reads as Int32 in any operation.
TEST_F(SolverExpressions, SmallKindsArePromotedToInt32) {
  parse(R"(
    constant UInt8 byte = 200
    constant Int8 lowestByte = -128
    constant Int32 shifted = 1 / ((byte << 4) - 128)
    constant Int32 sum = 1000 + byte
    constant Int32 product = 256 * byte
    constant Int32 negated = -lowestByte
    constant Int32 complement = ~byte
    constant Int64 mixed = byte + 1L
    constant UInt32 mixedUnsigned = byte + 1U
  )",
        true);
  EXPECT_TRUE(messagesOf(*document, expression("shifted")).empty());
  EXPECT_EQ(asInt(*xsmp::getValue(expression("sum"))), 1200);
  EXPECT_EQ(asInt(*xsmp::getValue(expression("product"))), 51200);
  EXPECT_EQ(asInt(*xsmp::getValue(expression("negated"))), 128);
  EXPECT_EQ(asInt(*xsmp::getValue(expression("complement"))), -201);
  EXPECT_EQ(xsmp::getValue(expression("mixed"))->type, xsmp::PTK::Int64);
  EXPECT_EQ(xsmp::getValue(expression("mixedUnsigned"))->type,
            xsmp::PTK::UInt32);
}

TEST_F(SolverExpressions, WhatHasNoValueIsReported) {
  parse(R"(
    constant Int32 first = second
    constant Int32 second = first
    constant Int32 behind = first
    constant Int32 itself = itself
    constant Int32 collection = {1, 2}
    constant Int32 pointer = nullptr
    constant Int32 broken = 1 / 0
    constant Int32 reader = broken
  )",
        true);
  const auto cycle = [](std::string_view name) {
    return std::vector<std::string>{
        "Cyclic constant initializer involving 'demo.I." + std::string(name)
        + "'."};
  };
  const std::vector<std::string> noValue{
      "A simple constant value is expected."};
  EXPECT_EQ(messagesOf(*document, expression("first")), cycle("second"));
  EXPECT_EQ(messagesOf(*document, expression("behind")), cycle("first"));
  EXPECT_EQ(messagesOf(*document, expression("itself")), cycle("itself"));
  EXPECT_EQ(messagesOf(*document, expression("collection")), noValue);
  EXPECT_EQ(messagesOf(*document, expression("pointer")),
            std::vector<std::string>{xsmp::nullptrNeedsAPointer});
  // A Constant that fails on its own is reported where it is declared.
  EXPECT_TRUE(messagesOf(*document, expression("reader")).empty());
}

// Without a memo, each Constant would read the previous one twice over: 2^40.
TEST_F(SolverExpressions, ConstantsThatReadEachOtherTwiceStayLinear) {
  std::string body = "constant Int64 c0 = 1 ";
  for (auto i = 1; i <= 40; ++i)
    body += "constant Int64 c" + std::to_string(i) + " = c"
            + std::to_string(i - 1) + " + c" + std::to_string(i - 1) + " ";
  parse(body, true);
  EXPECT_EQ(asInt(*xsmp::getValue(expression("c40"))), 1LL << 40);
}

// An operand that cannot change the value of `&&` or `||` is only checked: a
// value it would fault on is no error, a type it cannot take still is.
TEST_F(SolverExpressions, LogicalOperatorsSkipTheOperandTheyDoNotNeed) {
  parse(R"(
    constant Bool a = false && (1 / 0 == 0)
    constant Bool b = true || (1 / 0 == 0)
    constant Bool c = false && (1 / (1 - 1) == 0)
    constant Bool d = true || (1 << -1)
    constant Bool e = false && (0 % 0)
    constant Bool f = true || (false && (1 / 0))
    constant Bool g = false && ("text" - 1)
    constant Bool h = true || $unknown(1)
    constant Bool i = true || $sqrt("text")
    constant Bool j = false && (true || ("text" / 2))
    constant Bool k = true && (1 / 0)
    constant Bool l = false || (1 / 0)
  )",
        true);
  for (const auto& [name, expected] : {std::pair{"a", false},
                                       {"b", true},
                                       {"c", false},
                                       {"d", true},
                                       {"e", false},
                                       {"f", true}}) {
    EXPECT_TRUE(messagesOf(*document, expression(name)).empty()) << name;
    const auto value = xsmp::getValue(expression(name));
    ASSERT_TRUE(value) << name;
    EXPECT_EQ(value->boolean, expected) << name;
  }
  for (const auto& [name, message] : {std::pair{"g", "Binary operator"},
                                      {"h", "Unknown built-in function"},
                                      {"i", "cannot be converted"},
                                      {"j", "Binary operator"}}) {
    const auto messages = messagesOf(*document, expression(name));
    EXPECT_TRUE(std::ranges::any_of(messages, [&](const std::string& text) {
      return text.find(message) != std::string::npos;
    })) << name;
  }
  for (const auto* name : {"k", "l"}) {
    EXPECT_FALSE(xsmp::getValue(expression(name))) << name;
    EXPECT_EQ(messagesOf(*document, expression(name)),
              std::vector<std::string>{"Division by zero."})
        << name;
  }
}

TEST_F(SolverExpressions, FloatingValuesShallBeFinite) {
  parse(R"(
    constant Float32 wide = 1.0e40
    constant Float64 huge = 1.0e400
    constant Float64 infinite = 1.0 / 0.0
    constant Float32 fits = 1.0e30
  )",
        true);
  EXPECT_EQ(messagesOf(*document, expression("wide")),
            std::vector<std::string>{"Conversion overflow for type Float32."});
  const std::vector<std::string> overflow{
      "Conversion overflow for type Float64."};
  EXPECT_EQ(messagesOf(*document, expression("huge")), overflow);
  EXPECT_EQ(messagesOf(*document, expression("infinite")), overflow);
  EXPECT_TRUE(messagesOf(*document, expression("fits")).empty());
}

TEST_F(SolverExpressions, NegativeShiftDiagnostic) {
  parse("constant Int32 s = 1 << -1");
  std::vector<cursiv::Diagnostic> diagnostics;
  auto sink = [&](cursiv::Diagnostic&& diagnostic) {
    diagnostics.push_back(std::move(diagnostic));
  };
  cursiv::ValidationAcceptor accept(sink, *document, "xsmp");
  EXPECT_FALSE(xsmp::getValue(expression("s"), &accept));
  ASSERT_EQ(diagnostics.size(), 1u);
  EXPECT_EQ(diagnostics.front().message, "Shift amount must be non-negative.");
}

TEST(Solver, DatesAreIsoDateTimes) {
  for (auto text :
       {"2020-01-01T00:00:00Z", "2020-01-01T00:00:00", "2020-02-29T00:00:00Z",
        "2020-01-01T24:00:00Z", "2020-01-01T00:00:00.5+14:00", "2020-01-01",
        "2020-01-01 01:00:00Z", "2020-01-01t01:00:00z",
        "2020-01-01T00:00:00,1Z"})
    EXPECT_TRUE(xsmp::isValidDateTime(text)) << text;
  // Any date for a document, but a DateTime only holds 64 bits of nanoseconds.
  EXPECT_FALSE(xsmp::isValidDateTime("-0044-03-15T12:00:00Z"));
  EXPECT_TRUE(xsmp::parseDateTimeMilliseconds("-0044-03-15T12:00:00Z"));
  for (auto text :
       {"2020", "2020-05", "2020/01/02", "1/2/2020", "2021-02-29T00:00:00Z",
        "2020-02-30T00:00:00Z", "2020-99-99T00:00:00Z", "2020-01-01T25:00:00Z",
        "2020-01-01T23:00:60Z", "2020-01-01T00:00:00+25:00",
        "2020-01-01T00:00:00+14:01", "2020-01-01T00:00:00+0200",
        "2020-01-01T24:00:00.1Z", "Fri, 21 Nov 1997 09:55:06 GMT",
        "October 22, 2022 09:07:44 GMT", "not a date"})
    EXPECT_FALSE(xsmp::isValidDateTime(text)) << text;
}

TEST_F(SolverExpressions, FloatToIntegerRefusesFractionsAndOutOfRangeValues) {
  struct Conversion {
    const char* value;
    xsmp::PTK type;
    std::optional<std::int64_t> expected;
  };

  const Conversion conversions[] = {
      {"1.5", xsmp::PTK::Int32, std::nullopt},
      {"3.0", xsmp::PTK::Int32, 3},
      {"1e300", xsmp::PTK::Int64, std::nullopt},
      {"1e999", xsmp::PTK::Int32, std::nullopt},
      {"-2.0", xsmp::PTK::UInt64, std::nullopt},
      {"-129.0", xsmp::PTK::Int8, std::nullopt},
      {"-128.0", xsmp::PTK::Int8, -128},
      {"127.0", xsmp::PTK::Int8, 127},
      {"128.0", xsmp::PTK::Int8, std::nullopt},
      {"256.0", xsmp::PTK::Int8, std::nullopt},
      {"-1.0", xsmp::PTK::UInt8, std::nullopt},
      {"0.0", xsmp::PTK::UInt8, 0},
      {"255.0", xsmp::PTK::UInt8, 255},
      {"256.0", xsmp::PTK::UInt8, std::nullopt},
      {"4294967295.0", xsmp::PTK::UInt32, 4'294'967'295},
      {"4294967296.0", xsmp::PTK::UInt32, std::nullopt},
      {"-9223372036854775808.0", xsmp::PTK::Int64,
       std::numeric_limits<std::int64_t>::min()},
      {"9223372036854775808.0", xsmp::PTK::Int64, std::nullopt},
  };
  std::string body;
  for (std::size_t i = 0; i < std::size(conversions); ++i)
    body += " constant Float64 v" + std::to_string(i) + " = "
            + conversions[i].value;
  parse(body);
  for (std::size_t i = 0; i < std::size(conversions); ++i) {
    const auto& [value, type, expected] = conversions[i];
    const auto converted =
        xsmp::getValueAs(expression("v" + std::to_string(i)), type);
    ASSERT_EQ(converted.has_value(), expected.has_value()) << value;
    if (converted) EXPECT_EQ(asInt(*converted), *expected) << value;
  }
}

TEST_F(SolverExpressions,
       TimeLiteralConversionKeepsTheBaseAndUsesInt64Promotion) {
  parse(
      "constant Int64 octalTime = 017ms constant Int64 smallTime = "
      "42us constant Int64 octalSeconds = 010s constant Int64 zero = 0s");
  const auto octalTime = xsmp::getValue(expression("octalTime"));
  const auto smallTime = xsmp::getValue(expression("smallTime"));
  ASSERT_TRUE(octalTime);
  EXPECT_EQ(octalTime->integral, 15'000'000u);
  EXPECT_EQ(octalTime->type, xsmp::PTK::Int64);
  EXPECT_EQ(xsmp::getValue(expression("octalSeconds"))->integral,
            8'000'000'000u);
  EXPECT_EQ(xsmp::getValue(expression("zero"))->integral, 0u);
  ASSERT_TRUE(smallTime);
  EXPECT_EQ(smallTime->integral, 42'000u);
  EXPECT_EQ(smallTime->type, xsmp::PTK::Int64);
}

TEST_F(SolverExpressions,
       ArbitrarilyLargeIntegerSpellingsCannotWrapBeforeRangeChecking) {
  parse(
      "constant UInt64 huge = 340282366920938463463374607431768211457 "
      "constant UInt64 hugeTime = 340282366920938463463374607431768211457s");
  for (auto name : {"huge", "hugeTime"}) {
    std::vector<cursiv::Diagnostic> diagnostics;
    auto sink = [&](cursiv::Diagnostic&& diagnostic) {
      diagnostics.push_back(std::move(diagnostic));
    };
    cursiv::ValidationAcceptor accept(sink, *document, "xsmp");
    EXPECT_FALSE(xsmp::getValue(expression(name), &accept));
    ASSERT_EQ(diagnostics.size(), 1u);
    EXPECT_EQ(diagnostics.front().message,
              "Conversion overflow for type UInt64.");
  }
}

TEST_F(SolverExpressions, FloatingLiteralUnderflowAndOverflowKeepIeeeValues) {
  parse("constant Float64 large = 1e999 constant Float64 tiny = 1e-999");
  const auto large = xsmp::getValue(expression("large"));
  const auto tiny = xsmp::getValue(expression("tiny"));
  ASSERT_TRUE(large);
  EXPECT_TRUE(std::isinf(large->floating));
  ASSERT_TRUE(tiny);
  EXPECT_DOUBLE_EQ(tiny->floating, 0.0);
}

TEST(Solver, NumericTypesExtendingEachOtherStayUnlinked) {
  auto ws = xsmp::TestWorkspace::withShared<xsmp::XsmpSharedServices>();
  auto& shared = ws.shared<xsmp::XsmpSharedServices>();
  shared.projectManager = std::make_unique<xsmp::ProjectManager>(shared);
  ws.registerLanguage(xsmp::createXsmpcatServices(shared));
  const auto result = cursiv::test::validationHelper(
      ws.language("xsmpcat"), R"(catalogue Cycles namespace n {
    integer Self extends Self
    float A extends B integer B extends A
    struct K { constant Self x = 1 constant A y = 1.0 }
  })");
  ASSERT_TRUE(result.document->parseResult.accepted);
  std::size_t numericTypes = 0;
  for (const auto* node :
       xsmp::descendantsOf(*result.document->parseResult.value))
    if (const auto* type = cursiv::ast_cast<xsmp::Type>(node);
        cursiv::ast_cast<xsmp::Integer>(type)
        || cursiv::ast_cast<xsmp::Float>(type)) {
      EXPECT_EQ(xsmp::getPTK(type), cursiv::ast_cast<xsmp::Float>(type)
                                        ? xsmp::PTK::Float64
                                        : xsmp::PTK::Int32);
      ++numericTypes;
    }
  EXPECT_EQ(numericTypes, 3u);
  EXPECT_FALSE(result.document->diagnostics.empty());
}

// A Char8 is one character of a code from 0 to 255.
TEST_F(SolverExpressions, Char8IsOneCharacterOfOneByte) {
  parse(
      "constant Char8 ascii = 'a' constant Char8 accented = 'é' constant Char8 "
      "last = '\\u00ff' constant Char8 code = 255 constant Char8 next = "
      "'\\u0100' constant Char8 emoji = '\\U0001F600' constant Char8 two = "
      "'ab' constant Char8 bytes = '\\xC3\\xA9'");
  constexpr std::string_view notOne =
      "A 'Char8' shall contain exactly one character.";
  constexpr std::string_view notByte = "A 'Char8' shall fit in one byte.";
  for (const auto& [name, message] :
       std::initializer_list<std::pair<std::string_view, std::string_view>>{
           {"ascii", ""},
           {"accented", ""},
           {"last", ""},
           {"code", ""},
           {"next", notByte},
           {"emoji", notByte},
           {"two", notOne},
           {"bytes", notOne}}) {
    std::vector<std::string> messages;
    auto sink = [&](cursiv::Diagnostic&& d) {
      messages.push_back(std::move(d.message));
    };
    cursiv::ValidationAcceptor accept(sink, *document, "xsmp");
    ASSERT_TRUE(xsmp::getValueAs(expression(name), xsmp::PTK::Char8, &accept))
        << name;
    EXPECT_EQ(messages, message.empty() ? std::vector<std::string>{}
                                        : std::vector{std::string(message)})
        << name;
  }
}

TEST_F(SolverExpressions, UnsupportedOperatorsAndBuiltinArgumentsAreDiagnosed) {
  parse(R"(
    constant Bool logical = "x" || true
    constant Float64 unknown = $unknown("x")
    constant Float64 missing = $unknown()
    constant Float64 argument = $sqrt("x")
  )");
  const std::pair<std::string_view, std::vector<std::string_view>> cases[] = {
      {"logical",
       {"Binary operator '||' is not supported for operands of type 'String8' "
        "and 'Bool'."}},
      {"unknown", {"Unknown built-in function 'unknown'."}},
      {"missing",
       {"Missing argument.", "Unknown built-in function 'unknown'."}},
      {"argument", {"String8 cannot be converted to Float64."}}};
  for (const auto& [name, expected] : cases) {
    std::vector<cursiv::Diagnostic> diagnostics;
    auto sink = [&](cursiv::Diagnostic&& d) {
      diagnostics.push_back(std::move(d));
    };
    cursiv::ValidationAcceptor accept(sink, *document, "xsmp");
    EXPECT_FALSE(xsmp::getValue(expression(name), &accept)) << name;
    ASSERT_EQ(diagnostics.size(), expected.size()) << name;
    for (std::size_t i = 0; i < expected.size(); ++i)
      EXPECT_EQ(diagnostics[i].message, expected[i]) << name;
  }
}

TEST(Solver,
     DirectTypeConversionsValidateBoundsIncludingUnsigned64AndUtf8Length) {
  auto ws = xsmp::TestWorkspace::withShared<xsmp::XsmpSharedServices>();
  auto& shared = ws.shared<xsmp::XsmpSharedServices>();
  shared.projectManager = std::make_unique<xsmp::ProjectManager>(shared);
  ws.registerLanguage(xsmp::createXsmpcatServices(shared));
  xsmp::loadXsmpcatBuiltins(shared);
  auto document = xsmp::parse(ws, "xsmpcat", R"(catalogue Bounds namespace n {
    integer Wide extends Smp.UInt64 in 0 ... 18446744073709551614UL
    float Limited in 0.1 ... 0.5
    string Text [4]
    struct K {
      constant Wide valid = 9223372036854775808UL
      constant Wide invalid = 18446744073709551615UL
      constant Limited floatInvalid = 0.7
      constant Text bmp = "éà"
      constant Text supplementary = "\U0001F600"
      constant Text emoji = "😀"
      constant Text tooLong = "\U0001F600x"
      constant Text accentedTooLong = "éàx"
    }
  })");
  ASSERT_TRUE(document->parseResult.accepted);
  const auto* catalogue =
      cursiv::ast_cast<xsmp::Catalogue>(document->parseResult.value);
  ASSERT_NE(catalogue, nullptr);
  const std::pair<std::string_view, std::string_view> cases[] = {
      {"valid", ""},
      {"invalid",
       "Integral value shall be less than or equal to 18446744073709551614."},
      {"floatInvalid", "Float value shall be less than or equal to 0.5."},
      {"bmp", ""},
      {"supplementary", ""},
      {"emoji", ""},
      {"tooLong", "The string length exceeds the allowed length for its type."},
      {"accentedTooLong",
       "The string length exceeds the allowed length for its type."}};
  for (const auto& [name, expected] : cases) {
    const auto* expression = constantValue(*catalogue, name);
    ASSERT_NE(expression, nullptr);
    const auto* constant = cursiv::ast_cast<xsmp::Constant>(expression->parent);
    ASSERT_NE(constant, nullptr);
    ASSERT_NE(constant->type.get(), nullptr);
    std::vector<cursiv::Diagnostic> diagnostics;
    auto sink = [&](cursiv::Diagnostic&& d) {
      diagnostics.push_back(std::move(d));
    };
    cursiv::ValidationAcceptor accept(sink, *document, "xsmp");
    EXPECT_TRUE(xsmp::getValueAs(expression, *constant->type.get(), &accept))
        << name;
    ASSERT_EQ(diagnostics.size(), expected.empty() ? 0u : 1u) << name;
    if (!expected.empty()) {
      EXPECT_EQ(diagnostics[0].message, expected) << name;
      EXPECT_EQ(diagnostics[0].details.read().relatedInformation.size(), 1u)
          << name;
    }
  }
}

TEST(Solver,
     DateParseMillisecondsTruncatesFractionsBeforeNanosecondConversion) {
  EXPECT_EQ(xsmp::parseDateTimeMilliseconds("1969-12-31T23:59:59.999999999Z"),
            -1);
  EXPECT_EQ(xsmp::parseDateTimeMilliseconds("1970-01-01T00:00:00.000999999Z"),
            0);
  // A date without a zone reads as UTC, whatever the machine.
  EXPECT_EQ(xsmp::parseDateTimeMilliseconds("1970-01-01T00:00:01"), 1000);
}

namespace {

// Each case of `cases` as the constant `r<i>` after `declarations`.
std::string casesBody(std::string_view declarations,
                      std::span<const Evaluation> cases) {
  std::string body(declarations);
  for (std::size_t i = 0; i < cases.size(); ++i)
    body += " constant Int64 r" + std::to_string(i) + " = " + cases[i].text;
  return body;
}

}  // namespace

// As in C++, small operands are promoted to Int32, then both operands take a
// common type; a decimal literal without `u` is signed.
TEST_F(SolverExpressions, OperandsTakeTheUsualArithmeticConversions) {
  using enum xsmp::PTK;
  const Evaluation cases[] = {
      {"Wide + Tiny", 257, Int32},
      {"Tiny + Wide", 257, Int32},
      {"Wide - Tiny", 255, Int32},
      {"Tiny * Wide", 256, Int32},
      {"-1 < 1U", 0, Bool},
      {"1U > -1", 0, Bool},
      {"-1 == 4294967295U", 1, Bool},
      {"-1 != 4294967295U", 0, Bool},
      {"-1 / 2U", 2147483647, UInt32},
      {"-1 % 3U", 0, UInt32},
      {"-1L < 1U", 1, Bool},
      {"-1L < 1UL", 0, Bool},
      {"Tiny << 8UL", 256, Int32},
      {"Wide >> 1UL", 128, Int32},
      {"+Tiny", 1, Int32},
      {"~Tiny", -2, Int32},
      {"-SmallUnsigned", -255, Int32},
      {"true + true", 2, Int32},
      {"2147483648", 2147483648, Int64},
      {"-2147483648", -2147483648, Int64},
      {"4294967295", 4294967295, Int64},
      {"0xFFFFFFFF", 4294967295, UInt32},
      {"037777777777", 4294967295, UInt32},
      {"0xFFFFFFFFL", 4294967295, Int64},
      {"18446744073709551615UL", -1, UInt64},
  };
  parse(casesBody("constant Int8 Tiny = 1 constant UInt8 SmallUnsigned = 255 "
                  "constant Int32 Wide = 256",
                  cases),
        true);
  for (std::size_t i = 0; i < std::size(cases); ++i) {
    const auto& [text, expected, type] = cases[i];
    const auto [value, messages] = evaluated("r" + std::to_string(i));
    EXPECT_TRUE(messages.empty()) << text;
    ASSERT_TRUE(value) << text;
    EXPECT_EQ(value->type, type) << text;
    if (type == Bool)
      EXPECT_EQ(value->boolean, expected != 0) << text;
    else
      EXPECT_EQ(xsmp::integralValueOf(*value), expected) << text;
  }
}

// A shift by the width of the promoted left operand or more has no value, as
// in C++.
TEST_F(SolverExpressions, ShiftCountsStayBelowThePromotedWidth) {
  using enum xsmp::PTK;
  const Evaluation cases[] = {
      {"1 << 30", 1073741824, Int32},
      {"1 << 31", -2147483648, Int32},
      {"1U << 31", 2147483648, UInt32},
      {"1L << 32", 4294967296, Int64},
      {"1L << 62", 4611686018427387904, Int64},
      {"1UL << 63", std::numeric_limits<std::int64_t>::min(), UInt64},
      {"Tiny << 8UL", 256, Int32},
      {"1L >> 63", 0, Int64},
      {"1 << 0", 1, Int32},
  };
  const std::pair<const char*, int> refused[] = {
      {"1 << 32", 32},       {"1 >> 32", 32},   {"1U << 32", 32},
      {"1L << 64", 64},      {"1UL >> 64", 64}, {"Tiny << 32UL", 32},
      {"1 << 50000000", 32},
  };
  std::string body = casesBody("constant Int8 Tiny = 1", cases);
  for (std::size_t i = 0; i < std::size(refused); ++i)
    body += " constant Int64 x" + std::to_string(i) + " = " + refused[i].first;
  parse(body, true);
  for (std::size_t i = 0; i < std::size(cases); ++i) {
    const auto [value, messages] = evaluated("r" + std::to_string(i));
    EXPECT_TRUE(messages.empty()) << cases[i].text;
    ASSERT_TRUE(value) << cases[i].text;
    EXPECT_EQ(value->type, cases[i].type) << cases[i].text;
    EXPECT_EQ(xsmp::integralValueOf(*value), cases[i].value) << cases[i].text;
  }
  for (std::size_t i = 0; i < std::size(refused); ++i) {
    const auto [value, messages] = evaluated("x" + std::to_string(i));
    EXPECT_FALSE(value) << refused[i].first;
    EXPECT_EQ(messages,
              std::vector<std::string>{
                  "Shift amount must be less than the promoted operand width ("
                  + std::to_string(refused[i].second) + ")."})
        << refused[i].first;
  }
}

// A signed result outside its type is an error, as in C++; unsigned
// arithmetic wraps.
TEST_F(SolverExpressions, SignedOverflowIsAnError) {
  using enum xsmp::PTK;
  const Evaluation cases[] = {
      {"2147483647 + 1L", 2147483648, Int64},
      {"Min32 + 1", -2147483647, Int32},
      {"Min64 + 1L", -9223372036854775807, Int64},
      {"Min32 / 1", -2147483648, Int32},
      {"Min64 % 1L", 0, Int64},
      {"4294967295U + 1U", 0, UInt32},
      {"0U - 1U", 4294967295, UInt32},
      {"-1U", 4294967295, UInt32},
      {"18446744073709551615UL + 1UL", 0, UInt64},
      {"Tiny + 1", 128, Int32},
      {"false && (2147483647 + 1)", 0, Bool},
      {"true || -Min64", 1, Bool},
  };
  const char* const refused[] = {
      "2147483647 + 1",
      "Min32 - 1",
      "46341 * 46341",
      "Min32 / -1",
      "Min32 % -1",
      "-Min32",
      "9223372036854775807L + 1L",
      "Min64 - 1L",
      "Min64 * -1L",
      "Min64 / -1L",
      "Min64 % -1L",
      "-Min64",
  };
  std::string body = casesBody(
      "constant Int8 Tiny = 127 constant Int32 Min32 = -2147483647 - 1 "
      "constant Int64 Min64 = -9223372036854775807L - 1L",
      cases);
  for (std::size_t i = 0; i < std::size(refused); ++i)
    body += " constant Int64 x" + std::to_string(i) + " = " + refused[i];
  parse(body, true);
  for (std::size_t i = 0; i < std::size(cases); ++i) {
    const auto& [text, expected, type] = cases[i];
    const auto [value, messages] = evaluated("r" + std::to_string(i));
    EXPECT_TRUE(messages.empty()) << text;
    ASSERT_TRUE(value) << text;
    EXPECT_EQ(value->type, type) << text;
    if (type == Bool)
      EXPECT_EQ(value->boolean, expected != 0) << text;
    else
      EXPECT_EQ(xsmp::integralValueOf(*value), expected) << text;
  }
  for (std::size_t i = 0; i < std::size(refused); ++i) {
    const auto [value, messages] = evaluated("x" + std::to_string(i));
    EXPECT_FALSE(value) << refused[i];
    EXPECT_EQ(messages, std::vector<std::string>{"Signed arithmetic overflow."})
        << refused[i];
  }
}

// A leading zero reads as octal with a time unit too, whatever the grouping of
// the digits.
TEST_F(SolverExpressions, TimeUnitsKeepTheBaseOfTheirDigits) {
  const std::pair<const char*, std::int64_t> units[] = {
      {"ns", 1},
      {"us", 1'000},
      {"ms", 1'000'000},
      {"s", 1'000'000'000},
      {"mn", 60'000'000'000},
      {"h", 3'600'000'000'000},
      {"d", 86'400'000'000'000},
  };
  const std::pair<const char*, std::int64_t> literals[] = {
      {"010", 8}, {"0'10", 8}, {"01'0", 8},  {"10", 10},
      {"0", 0},   {"000", 0},  {"-010", -8},
  };
  std::string body;
  for (std::size_t u = 0; u < std::size(units); ++u)
    for (std::size_t l = 0; l < std::size(literals); ++l) {
      const auto suffix = std::to_string(u) + "_" + std::to_string(l);
      body += " constant Duration direct" + suffix + " = " + literals[l].first
              + units[u].first;
      body += " constant Duration product" + suffix + " = " + literals[l].first
              + " * 1" + units[u].first;
    }
  parse(body, true);
  for (std::size_t u = 0; u < std::size(units); ++u)
    for (std::size_t l = 0; l < std::size(literals); ++l) {
      const auto suffix = std::to_string(u) + "_" + std::to_string(l);
      for (const auto* form : {"direct", "product"}) {
        const auto [value, messages] = evaluated(form + suffix);
        const auto trace = std::string(literals[l].first) + units[u].first;
        EXPECT_TRUE(messages.empty()) << trace;
        ASSERT_TRUE(value) << trace;
        EXPECT_EQ(xsmp::integralValueOf(*value),
                  literals[l].second * units[u].second)
            << form << ' ' << trace;
      }
    }
}
