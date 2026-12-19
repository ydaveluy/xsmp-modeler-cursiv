#include <gtest/gtest.h>
#include <lsp/types.h>

#include <algorithm>
#include <cursiv/hierarchy/TypeHierarchyProvider.hpp>
#include <cursiv/syntax-tree/CstUtils.hpp>
#include <string>
#include <string_view>
#include <tuple>
#include <xsmp/Builtins.hpp>
#include <xsmp/ast.hpp>
#include <xsmp/utils/TreeUtils.hpp>

#include "support/LspTestSupport.hpp"

namespace {

bool hasItem(const std::vector<::lsp::TypeHierarchyItem>& items,
             std::string_view name) {
  return std::ranges::any_of(
      items, [&](const auto& item) { return item.name == name; });
}

// What identifies an item: its name, document and name range.
auto key(const ::lsp::TypeHierarchyItem& item) {
  const auto& range = item.selectionRange;
  return std::tuple(item.name, item.uri.toString(), range.start.line,
                    range.start.character, range.end.line, range.end.character);
}

}  // namespace

// Supertypes of a derived interface include its base; subtypes of the base
// include the derived interface. Entirely provided by xsmpcat (cursiv wires no
// default type-hierarchy provider).
TEST(XsmpcatTypeHierarchyProvider, SupertypesAndSubtypes) {
  auto ws = xsmp::xsmpcatWorkspace();
  const std::string text =
      "catalogue c\n"
      "namespace n\n"
      "{\n"
      "  interface IBase {}\n"
      "  interface IDerived extends IBase {}\n"
      "}\n";
  auto result = cursiv::test::validationHelper(ws.language("xsmpcat"), text);
  ASSERT_NE(result.document, nullptr);
  const auto uri = ::lsp::DocumentUri(::lsp::Uri::parse(result.document->uri));
  const auto positionOf = [&](std::string_view needle) {
    return cursiv::toLsp(result.document->textDocument().positionAt(
        static_cast<cursiv::TextOffset>(text.find(needle))));
  };

  // Supertypes of IDerived -> IBase.
  ::lsp::TypeHierarchyPrepareParams prepareDerived{};
  prepareDerived.textDocument.uri = uri;
  prepareDerived.position = positionOf("IDerived");
  const auto derivedItems =
      ws.language("xsmpcat").typeHierarchyProvider->prepareTypeHierarchy(
          *result.document, prepareDerived.position, cursiv::kNoCancel);
  ASSERT_EQ(derivedItems.size(), 1U);
  ::lsp::TypeHierarchySupertypesParams supertypesParams{};
  supertypesParams.item = derivedItems.front();
  EXPECT_TRUE(hasItem(ws.language("xsmpcat").typeHierarchyProvider->supertypes(
                          supertypesParams.item, cursiv::kNoCancel),
                      "IBase"));

  // Subtypes of IBase -> IDerived.
  ::lsp::TypeHierarchyPrepareParams prepareBase{};
  prepareBase.textDocument.uri = uri;
  prepareBase.position = positionOf("IBase {");
  const auto baseItems =
      ws.language("xsmpcat").typeHierarchyProvider->prepareTypeHierarchy(
          *result.document, prepareBase.position, cursiv::kNoCancel);
  ASSERT_EQ(baseItems.size(), 1U);
  ::lsp::TypeHierarchySubtypesParams subtypesParams{};
  subtypesParams.item = baseItems.front();
  EXPECT_TRUE(hasItem(ws.language("xsmpcat").typeHierarchyProvider->subtypes(
                          subtypesParams.item, cursiv::kNoCancel),
                      "IDerived"));
}

TEST(XsmpcatTypeHierarchyProvider, NumericBasesKindsDetailsAndDeprecatedTags) {
  auto ws = xsmp::xsmpcatWorkspace();
  const std::string text =
      "catalogue c\nnamespace n {\n"
      " primitive Int32\n primitive Float64\n"
      " /** @deprecated Old numeric type. */\n"
      " integer Count extends Int32\n"
      " float Ratio extends Float64\n}\n";
  const auto result =
      cursiv::test::validationHelper(ws.language("xsmpcat"), text);
  ASSERT_TRUE(result.document->parseResult.accepted);
  const auto prepare = [&](std::string_view needle) {
    return ws.language("xsmpcat").typeHierarchyProvider->prepareTypeHierarchy(
        *result.document,
        cursiv::toLsp(result.document->textDocument().positionAt(
            static_cast<cursiv::TextOffset>(text.find(needle)))),
        cursiv::kNoCancel);
  };
  const auto count = prepare("Count");
  ASSERT_EQ(count.size(), 1U);
  EXPECT_EQ(count.front().kind, ::lsp::SymbolKind::Number);
  EXPECT_EQ(count.front().detail, "Int32");
  ASSERT_TRUE(count.front().tags);
  ASSERT_EQ(count.front().tags->size(), 1U);
  EXPECT_EQ(count.front().tags->front(), ::lsp::SymbolTag::Deprecated);
  EXPECT_TRUE(hasItem(ws.language("xsmpcat").typeHierarchyProvider->supertypes(
                          count.front(), cursiv::kNoCancel),
                      "Int32"));
  const auto ratio = prepare("Ratio");
  ASSERT_EQ(ratio.size(), 1U);
  EXPECT_EQ(ratio.front().kind, ::lsp::SymbolKind::Number);
  EXPECT_EQ(ratio.front().detail, "Float64");
  EXPECT_FALSE(ratio.front().tags);
  EXPECT_TRUE(hasItem(ws.language("xsmpcat").typeHierarchyProvider->supertypes(
                          ratio.front(), cursiv::kNoCancel),
                      "Float64"));
  const auto primitive = prepare("Int32");
  ASSERT_EQ(primitive.size(), 1U);
  const auto children = ws.language("xsmpcat").typeHierarchyProvider->subtypes(
      primitive.front(), cursiv::kNoCancel);
  ASSERT_EQ(children.size(), 1U);
  EXPECT_EQ(children.front().name, "Count");
  EXPECT_EQ(children.front().kind, ::lsp::SymbolKind::Number);
  EXPECT_EQ(children.front().detail, "Int32");
  ASSERT_TRUE(children.front().tags);
  ASSERT_EQ(children.front().tags->size(), 1U);
  EXPECT_EQ(children.front().tags->front(), ::lsp::SymbolTag::Deprecated);
}

TEST(XsmpcatTypeHierarchyProvider,
     OnlyDirectInheritanceAppearsInEitherDirection) {
  auto world = xsmp::xsmpcatWorkspace();
  const std::string text =
      "catalogue c namespace n { primitive Int32 integer Count extends Int32 "
      "array Values = Int32[2] using Pointer = Int32* "
      "interface I {} interface J extends I, I {} "
      "class Base {} class Child extends Base { field Base member } "
      "model M implements I {} service S implements I {} }";
  const auto document = xsmp::parse(world, "xsmpcat", text);
  ASSERT_TRUE(document->parseResult.accepted);
  const auto& provider = *world.language("xsmpcat").typeHierarchyProvider;
  const auto children = [&](std::string_view needle,
                            std::vector<std::string> expected) {
    const auto items = provider.prepareTypeHierarchy(
        *document,
        cursiv::toLsp(document->textDocument().positionAt(text.find(needle))),
        cursiv::kNoCancel);
    ASSERT_EQ(items.size(), 1u);
    std::vector<std::string> names;
    for (const auto& child :
         provider.subtypes(items.front(), cursiv::kNoCancel)) {
      EXPECT_TRUE(hasItem(provider.supertypes(child, cursiv::kNoCancel),
                          items.front().name));
      names.push_back(child.name);
    }
    std::ranges::sort(names);
    EXPECT_EQ(names, expected);
  };
  children("Int32", {"Count"});
  children("I {}", {"J", "M", "S"});
  children("Base {}", {"Child"});
  for (const auto name : {"Values", "Pointer"}) {
    const auto items = provider.prepareTypeHierarchy(
        *document,
        cursiv::toLsp(document->textDocument().positionAt(text.find(name))),
        cursiv::kNoCancel);
    ASSERT_EQ(items.size(), 1u);
    EXPECT_TRUE(provider.supertypes(items.front(), cursiv::kNoCancel).empty());
  }
}

// An item names the document that declares the type, whether it is prepared
// from the declaration, from a reference in another file or from a builtin.
TEST(XsmpcatTypeHierarchyProvider, ItemsNameTheDeclaringDocument) {
  auto ws = xsmp::xsmpcatWorkspace();
  ws.registerLanguage(xsmp::createXsmpprojectServices(ws.shared()));
  xsmp::loadXsmpcatBuiltins(ws.shared());
  (void)xsmp::parse(ws, "xsmpproject",
                    "project 'Hierarchy' using 'ECSS_SMP_2025'\nsource '.'\n",
                    "file:///hierarchy/xsmp.project");
  const std::string baseText =
      "catalogue BaseTypes\nnamespace demo { public class Base {} }\n";
  const std::string derivedText =
      "catalogue DerivedTypes\nnamespace other {\n"
      " public class Derived extends demo.Base {}\n"
      " public integer Count extends Int32\n}\n";
  const auto base =
      xsmp::parse(ws, "xsmpcat", baseText, "file:///hierarchy/base.xsmpcat");
  const auto derived = xsmp::parse(ws, "xsmpcat", derivedText,
                                   "file:///hierarchy/derived.xsmpcat");
  const auto& provider = *ws.language("xsmpcat").typeHierarchyProvider;
  const auto prepare = [&](const cursiv::Document& document,
                           std::string_view text, std::string_view needle) {
    return provider.prepareTypeHierarchy(
        document,
        cursiv::toLsp(document.textDocument().positionAt(
            static_cast<cursiv::TextOffset>(text.find(needle)))),
        cursiv::kNoCancel);
  };

  const auto declaration = prepare(*base, baseText, "Base {}");
  ASSERT_EQ(declaration.size(), 1U);
  EXPECT_EQ(declaration[0].uri.toString(), base->uri);
  const auto children = provider.subtypes(declaration[0], cursiv::kNoCancel);
  ASSERT_EQ(children.size(), 1U);
  EXPECT_EQ(children[0].name, "Derived");
  EXPECT_EQ(children[0].uri.toString(), derived->uri);
  const auto reference = prepare(*derived, derivedText, "Base {}");
  ASSERT_EQ(reference.size(), 1U);
  EXPECT_EQ(key(reference[0]), key(declaration[0]));

  const xsmp::Integer* count = nullptr;
  for (const auto* node : xsmp::descendantsOf(*derived->parseResult.value))
    if (const auto* found = cursiv::ast_cast<xsmp::Integer>(node))
      count = found;
  ASSERT_TRUE(count && count->primitiveType && count->primitiveType->get());
  const auto& primitive = *count->primitiveType->get();
  const auto* builtin = primitive.getDocument();
  ASSERT_NE(builtin, nullptr);
  EXPECT_TRUE(builtin->uri.starts_with("xsmp:")) << builtin->uri;
  const auto name = cursiv::findNodeForProperty(primitive, "name");
  const auto builtinItems = provider.prepareTypeHierarchy(
      *builtin, cursiv::toLsp(builtin->textDocument().positionAt(name.begin())),
      cursiv::kNoCancel);
  ASSERT_EQ(builtinItems.size(), 1U);
  const auto integer = prepare(*derived, derivedText, "Int32");
  ASSERT_EQ(integer.size(), 1U);
  EXPECT_EQ(key(integer[0]), key(builtinItems[0]));
  std::vector<std::string> local;
  for (const auto& child : provider.subtypes(integer[0], cursiv::kNoCancel))
    if (child.uri.toString() == derived->uri) local.push_back(child.name);
  EXPECT_EQ(local, std::vector<std::string>{"Count"});
}
