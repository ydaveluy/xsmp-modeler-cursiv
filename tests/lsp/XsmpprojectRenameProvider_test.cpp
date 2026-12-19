#include <gtest/gtest.h>

#include <cursiv/navigation/RenameProvider.hpp>
#include <string_view>

#include "support/LspTestSupport.hpp"

TEST(XsmpprojectRenameProvider, PreservesQuotedDeclarationAndReferences) {
  auto ws = xsmp::xsmpprojectWorkspace();
  const auto profile =
      xsmp::parse(ws, "xsmpproject", "profile 'custom-profile'\n",
                  "file:///p/custom.xsmpprofile");
  const auto project = xsmp::parse(ws, "xsmpproject",
                                   "project 'Demo'\nprofile 'custom-profile'\n",
                                   "file:///p/xsmp.project");
  const auto position = cursiv::toLsp(profile->textDocument().positionAt(11));
  const auto& provider = *ws.language("xsmpproject").renameProvider;
  const auto edits =
      provider.rename(*profile, position, "new-profile", cursiv::kNoCancel);
  ASSERT_TRUE(edits && edits->changes);
  const auto profileEdit =
      edits->changes->find(::lsp::DocumentUri::parse(profile->uri));
  const auto projectEdit =
      edits->changes->find(::lsp::DocumentUri::parse(project->uri));
  ASSERT_NE(profileEdit, edits->changes->end());
  ASSERT_NE(projectEdit, edits->changes->end());
  EXPECT_EQ(xsmp::applyTextEdits(*profile, profileEdit->second),
            "profile 'new-profile'\n");
  EXPECT_EQ(xsmp::applyTextEdits(*project, projectEdit->second),
            "project 'Demo'\nprofile 'new-profile'\n");
}

TEST(XsmpprojectRenameProvider, RenamesLogicalProjectNamesFromEitherDocument) {
  for (const std::string name : {"Name with spaces", "Single ' quote",
                                 "Double \" quote", "Slash\\name"}) {
    auto ws = xsmp::xsmpprojectWorkspace();
    auto project = xsmp::parse(ws, "xsmpproject", "project \"Original\"",
                               "file:///base/xsmp.project");
    auto user =
        xsmp::parse(ws, "xsmpproject", "project 'User' dependency 'Original'",
                    "file:///user/xsmp.project");
    const auto& provider = *ws.language("xsmpproject").renameProvider;
    std::string declaration, dependency;
    for (const auto& doc : {project, user}) {
      auto pos = cursiv::toLsp(doc->textDocument().positionAt(
          doc->textDocument().getText().find("Original")));
      EXPECT_FALSE(
          provider.rename(*doc, pos, "Both \" and '", cursiv::kNoCancel));
      const auto prepared =
          provider.prepareRename(*doc, pos, cursiv::kNoCancel);
      ASSERT_TRUE(prepared);
      EXPECT_EQ(doc->textDocument().getText(cursiv::fromLsp(*prepared)),
                "Original");
      const auto edit = provider.rename(*doc, pos, name, cursiv::kNoCancel);
      ASSERT_TRUE(edit && edit->changes) << name;
      ASSERT_EQ(edit->changes->size(), 2u);
      auto apply = [&](const auto& source) {
        return xsmp::applyTextEdits(
            *source, edit->changes->at(::lsp::DocumentUri::parse(source->uri)));
      };
      if (doc == project) {
        declaration = apply(project);
        dependency = apply(user);
      } else {
        EXPECT_EQ(apply(project), declaration);
        EXPECT_EQ(apply(user), dependency);
      }
    }
    project = xsmp::parse(ws, "xsmpproject", declaration, project->uri);
    user = xsmp::parse(ws, "xsmpproject", dependency, user->uri);
    const auto* base =
        cursiv::ast_cast<xsmp::Project>(project->parseResult.value);
    const auto* dependent =
        cursiv::ast_cast<xsmp::Project>(user->parseResult.value);
    ASSERT_TRUE(base && dependent && dependent->elements.size() == 1);
    EXPECT_EQ(base->name, name);
    const auto* ref =
        cursiv::ast_cast<xsmp::Dependency>(dependent->elements.front());
    ASSERT_NE(ref, nullptr);
    EXPECT_EQ(ref->project.get(), base);
  }
}
