#include <gtest/gtest.h>

#include <cursiv/services/SharedCoreServices.hpp>
#include <cursiv/utils/Cancellation.hpp>
#include <cursiv/utils/UriUtils.hpp>
#include <cursiv/workspace/Document.hpp>
#include <cursiv/workspace/DocumentBuilder.hpp>
#include <cursiv/workspace/DocumentFactory.hpp>
#include <cursiv/workspace/Documents.hpp>
#include <cursiv/workspace/FileSystemProvider.hpp>
#include <cursiv/workspace/IndexManager.hpp>
#include <cursiv/workspace/WorkspaceManager.hpp>
#include <filesystem>
#include <pugixml.hpp>
#include <span>
#include <string>
#include <string_view>
#include <vector>
#include <xsmp/CliWorkspace.hpp>
#include <xsmp/SharedCoreServices.hpp>
#include <xsmp/ast.hpp>
#include <xsmp/smp/SmpService.hpp>
#include <xsmp/workspace/SourceUri.hpp>

#include "support/Files.hpp"

TEST(SmpWorkspace, PreloadsXmlMirrorsAndRereadsThemThroughVirtualFilesystem) {
  auto shared = xsmp::createXsmpSharedServices();
  xsmp::registerLanguages(*shared);
  xsmp::ScratchDirectory dir;
  dir.write("xsmp.project", "project 'Mirror' source '.'\n");
  auto source = dir.write(
      "model.smpcfg",
      R"(<Configuration xmlns="http://www.ecss.nl/smp/2025/Smdl/Configuration" Name="Model"><Component Path="/Root"><FieldValue xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance" xsi:type="Types:Int32Value" Field="count" Value="7"/></Component></Configuration>)");
  dir.write(
      "native.smpcfg",
      R"(<Configuration xmlns="http://www.ecss.nl/smp/2025/Smdl/Configuration" Name="HiddenBySidecar"/>)");
  dir.write("native.xsmpcfg", "configuration Native\n");
  cursiv::initializeRoot(dir.path.string(), *shared);
  const auto mirror =
      xsmp::smpMirrorUri(cursiv::pathToFileUri(source.string()));
  const auto hidden = xsmp::smpMirrorUri(
      cursiv::pathToFileUri((dir.path / "native.smpcfg").string()));
  EXPECT_TRUE(mirror.starts_with("xsmp-smp:"));
  EXPECT_TRUE(mirror.ends_with("model.smpcfg"));
  EXPECT_TRUE(shared->documents->hasDocument(mirror));
  EXPECT_FALSE(shared->documents->hasDocument(hidden));
  EXPECT_TRUE(shared->fileSystemProvider->exists(mirror));
  EXPECT_NE(shared->fileSystemProvider->readFile(mirror).find("7i32"),
            std::string::npos);
  dir.write(
      "model.smpcfg",
      R"(<Configuration xmlns="http://www.ecss.nl/smp/2025/Smdl/Configuration" Name="Changed"/>)");
  EXPECT_NE(shared->fileSystemProvider->readFile(mirror).find(
                "configuration Changed"),
            std::string::npos);
  EXPECT_FALSE(std::filesystem::exists(dir.path / "model.xsmpcfg"));
}

TEST(SmpWorkspace, XmlEditsRelinkAndHealReferencesToMirroredDocuments) {
  auto shared = xsmp::createXsmpSharedServices();
  xsmp::registerLanguages(*shared);
  xsmp::ScratchDirectory dir;
  dir.write("xsmp.project", "project 'Mirror' source '.'\n");
  dir.write(
      "shared.smpcfg",
      R"(<Configuration xmlns="http://www.ecss.nl/smp/2025/Smdl/Configuration" Name="Shared"/>)");
  auto native = shared->documentFactory->fromString(
      "configuration Native include Shared\n",
      cursiv::pathToFileUri((dir.path / "native.xsmpcfg").string()),
      cursiv::kNoCancel);
  shared->documents->addDocument(native);
  auto* nativePtr = native.get();
  shared->documentBuilder->build(std::span(&nativePtr, 1), cursiv::kNoCancel,
                                 {.validation = false});
  auto* configuration =
      cursiv::ast_cast<xsmp::Configuration>(native->parseResult.value);
  ASSERT_NE(configuration, nullptr);
  auto* usage =
      cursiv::ast_cast<xsmp::ConfigurationUsage>(configuration->elements[0]);
  ASSERT_NE(usage, nullptr);
  EXPECT_EQ(usage->configuration.get(), nullptr);
  cursiv::initializeRoot(dir.path.string(), *shared);
  ASSERT_NE(usage->configuration.get(), nullptr);
  EXPECT_EQ(usage->configuration.get()->name, "Shared");
  const auto mirror = xsmp::smpMirrorUri(
      cursiv::pathToFileUri((dir.path / "shared.smpcfg").string()));
  const std::string_view changed = mirror;
  dir.write(
      "shared.smpcfg",
      R"(<Configuration xmlns="http://www.ecss.nl/smp/2025/Smdl/Configuration" Name="Changed"/>)");
  shared->documentBuilder->update(
      std::span<const std::string_view>(&changed, 1), {}, cursiv::kNoCancel);
  EXPECT_EQ(usage->configuration.get(), nullptr);
  dir.write(
      "shared.smpcfg",
      R"(<Configuration xmlns="http://www.ecss.nl/smp/2025/Smdl/Configuration" Name="Shared"/>)");
  shared->documentBuilder->update(
      std::span<const std::string_view>(&changed, 1), {}, cursiv::kNoCancel);
  ASSERT_NE(usage->configuration.get(), nullptr);
  EXPECT_EQ(usage->configuration.get()->name, "Shared");
}

TEST(SmpWorkspace, NativeSidecarBlocksMirroredWatchedFileReloads) {
  auto shared = xsmp::createXsmpSharedServices();
  xsmp::registerLanguages(*shared);
  xsmp::ScratchDirectory dir;
  dir.write("xsmp.project", "project 'Mirror' source '.'\n");
  auto source = dir.write(
      "model.smpcfg",
      R"(<Configuration xmlns="http://www.ecss.nl/smp/2025/Smdl/Configuration" Name="Xml"/>)");
  const auto mirror =
      xsmp::smpMirrorUri(cursiv::pathToFileUri(source.string()));
  cursiv::initializeRoot(dir.path.string(), *shared);
  EXPECT_TRUE(shared->documents->hasDocument(mirror));
  EXPECT_TRUE(shared->fileSystemProvider->exists(mirror));
  EXPECT_TRUE(shared->fileSystemProvider->stat(mirror).isFile);
  dir.write("model.xsmpcfg", "configuration Native\n");
  EXPECT_FALSE(shared->fileSystemProvider->exists(mirror));
  EXPECT_FALSE(shared->fileSystemProvider->stat(mirror).isFile);
  EXPECT_THROW(shared->fileSystemProvider->readFile(mirror),
               cursiv::FileSystemError);
  const std::string_view changed = mirror;
  shared->documentBuilder->update(
      std::span<const std::string_view>(&changed, 1), {}, cursiv::kNoCancel);
  EXPECT_FALSE(shared->documents->hasDocument(changed));
  std::filesystem::remove(dir.path / "model.xsmpcfg");
  EXPECT_TRUE(shared->fileSystemProvider->exists(mirror));
  shared->documentBuilder->update(
      std::span<const std::string_view>(&changed, 1), {}, cursiv::kNoCancel);
  EXPECT_TRUE(shared->documents->hasDocument(changed));
}

TEST(SmpWorkspace, FailedXmlImportsRemainVisibleUntilSuccessDeletionOrSidecar) {
  xsmp::ScratchDirectory dir;
  dir.write("xsmp.project", "project 'Mirror' source '.'\n");
  const auto file =
      dir.write("broken.smpcfg",
                "<Configuration "
                "xmlns=\"http://www.ecss.nl/smp/2025/Smdl/Configuration\">");
  auto shared = xsmp::createXsmpSharedServices();
  xsmp::registerLanguages(*shared);
  cursiv::initializeRoot(dir.path.string(), *shared);
  auto errors = xsmp::sourceErrors(*shared);
  ASSERT_EQ(errors.size(), 1);
  EXPECT_TRUE(errors[0].first.ends_with("/broken.smpcfg"));
  EXPECT_NE(errors[0].second.find("Cannot parse SMP XML"), std::string::npos);
  const auto sourceUri = errors[0].first;
  const auto mirrorUri = xsmp::smpMirrorUri(sourceUri);
  dir.write(
      "broken.smpcfg",
      "<Configuration xmlns=\"http://www.ecss.nl/smp/2025/Smdl/Configuration\" "
      "Name=\"Healed\"/>");
  EXPECT_NE(shared->fileSystemProvider->readFile(mirrorUri).find("Healed"),
            std::string::npos);
  EXPECT_TRUE(xsmp::sourceErrors(*shared).empty());
  dir.write("broken.smpcfg",
            "<Configuration "
            "xmlns=\"http://www.ecss.nl/smp/2025/Smdl/Configuration\">");
  EXPECT_THROW(shared->fileSystemProvider->readFile(mirrorUri),
               cursiv::FileSystemError);
  EXPECT_EQ(xsmp::sourceErrors(*shared).size(), 1);
  dir.write("broken.xsmpcfg", "configuration Native\n");
  EXPECT_TRUE(xsmp::sourceErrors(*shared).empty());
  std::filesystem::remove(dir.path / "broken.xsmpcfg");
  EXPECT_THROW(shared->fileSystemProvider->readFile(mirrorUri),
               cursiv::FileSystemError);
  std::filesystem::remove(file);
  EXPECT_TRUE(xsmp::sourceErrors(*shared).empty());
}

TEST(SmpWorkspace, MirroredWatchEventsRespectWorkspaceAncestorExclusions) {
  xsmp::ScratchDirectory dir;
  dir.write("xsmp.project", "project 'Mirror' source '.'\n");
  auto shared = xsmp::createXsmpSharedServices();
  xsmp::registerLanguages(*shared);
  cursiv::initializeRoot(dir.path.string(), *shared);
  const auto included = [&](std::string_view relative) {
    const auto source = cursiv::pathToFileUri((dir.path / relative).string());
    return shared->workspaceManager->isIncluded(
        {.isFile = true,
         .isDirectory = false,
         .uri = xsmp::smpMirrorUri(source)});
  };
  EXPECT_TRUE(included("model.smpcfg"));
  EXPECT_TRUE(included("src/nested/model.smpcat"));
  EXPECT_TRUE(included("build/model.smpcat"));
  EXPECT_TRUE(included("src-gen/model.smpcat"));
  EXPECT_TRUE(included("lib/model.smpcat"));
  EXPECT_TRUE(included("coverage/model.smpcat"));
  for (const auto* directory : {".cache", "node_modules", "out", "smdl-gen"}) {
    SCOPED_TRACE(directory);
    EXPECT_FALSE(included(std::string(directory) + "/model.smpcat"));
  }
  EXPECT_TRUE(shared->workspaceManager->isIncluded(
      {.isFile = true,
       .isDirectory = false,
       .uri =
           cursiv::pathToFileUri((dir.path / "lib/model.xsmpcat").string())}));
}

TEST(SmpWorkspace, ClosingWorkspaceFoldersDropsSourceErrorsStillPresentOnDisk) {
  xsmp::ScratchDirectory dir;
  dir.write("xsmp.project", "project 'Mirror' source '.'\n");
  const auto source =
      dir.write("broken.smpcfg",
                "<Configuration "
                "xmlns=\"http://www.ecss.nl/smp/2025/Smdl/Configuration\">");
  auto shared = xsmp::createXsmpSharedServices();
  xsmp::registerLanguages(*shared);
  cursiv::initializeRoot(dir.path.string(), *shared);
  ASSERT_EQ(xsmp::sourceErrors(*shared).size(), 1u);
  const auto mirror =
      xsmp::smpMirrorUri(cursiv::pathToFileUri(source.string()));
  shared->workspaceManager->initializeWorkspace({}, cursiv::kNoCancel);
  EXPECT_TRUE(std::filesystem::exists(source));
  EXPECT_TRUE(xsmp::sourceErrors(*shared).empty());
  // A late virtual-document request from the removed folder must not
  // resurrect its diagnostic in the active workspace's error count.
  EXPECT_THROW(shared->fileSystemProvider->readFile(mirror),
               cursiv::FileSystemError);
  EXPECT_TRUE(xsmp::sourceErrors(*shared).empty());
}

TEST(SmpWorkspace, ImportWarningsRemainOnXmlSourcesAndClearWithLifecycle) {
  xsmp::ScratchDirectory dir;
  dir.write("xsmp.project", "project 'Mirror' source '.'\n");
  const std::string unsupported =
      R"(<Schedule xmlns="http://www.ecss.nl/smp/2025/Smdl/Schedule" Name="Plan" xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance"><Task Name="Main"><Activity xsi:type="Schedule:Unknown"/></Task></Schedule>)";
  const auto source = dir.write("plan.smpsed", unsupported);
  auto shared = xsmp::createXsmpSharedServices();
  xsmp::registerLanguages(*shared);
  cursiv::initializeRoot(dir.path.string(), *shared);
  auto warnings = xsmp::sourceWarnings(*shared);
  ASSERT_EQ(warnings.size(), 1u);
  EXPECT_EQ(warnings[0].first, cursiv::pathToFileUri(source.string()));
  EXPECT_EQ(warnings[0].second,
            "Unsupported schedule activity type 'Schedule:Unknown'.");
  EXPECT_TRUE(xsmp::sourceErrors(*shared).empty());
  const auto mirror = xsmp::smpMirrorUri(warnings[0].first);
  dir.write("plan.smpsed",
            "<Schedule xmlns=\"http://www.ecss.nl/smp/2025/Smdl/Schedule\" "
            "Name=\"Plan\"/>");
  (void)shared->fileSystemProvider->readFile(mirror);
  EXPECT_TRUE(xsmp::sourceWarnings(*shared).empty());
  dir.write("plan.smpsed", unsupported);
  (void)shared->fileSystemProvider->readFile(mirror);
  EXPECT_EQ(xsmp::sourceWarnings(*shared).size(), 1u);
  dir.write("plan.xsmpsed", "schedule Native\n");
  warnings = xsmp::sourceWarnings(*shared);
  ASSERT_EQ(warnings.size(), 1u);
  EXPECT_EQ(warnings[0].second,
            "Ignoring 'plan.smpsed' because 'plan.xsmpsed' is present in the "
            "same source folder.");
  std::filesystem::remove(dir.path / "plan.xsmpsed");
  (void)shared->fileSystemProvider->readFile(mirror);
  EXPECT_EQ(xsmp::sourceWarnings(*shared).size(), 1u);
  shared->workspaceManager->initializeWorkspace({}, cursiv::kNoCancel);
  EXPECT_TRUE(xsmp::sourceWarnings(*shared).empty());
}

TEST(SmpWorkspace,
     AutomaticMirrorsFollowProjectSourcesAndRemoveInvalidDocuments) {
  xsmp::ScratchDirectory dir;
  const auto project =
      dir.write("xsmp.project", "project 'Sources' source 'src'\n");
  const auto catalogue = [](std::string_view name) {
    return "<Catalogue xmlns=\"http://www.ecss.nl/smp/2025/Smdl/Catalogue\" "
           "Name=\"" +
           std::string(name) +
           "\" "
           "xmlns:xsi=\"http://www.w3.org/2001/XMLSchema-instance\"><Namespace "
           "Name=\"n\"><Type xsi:type=\"Types:Structure\" Name=\"" +
           std::string(name) +
           "\" Visibility=\"public\"/></Namespace></Catalogue>";
  };
  const auto first = dir.write("src/first.smpcat", catalogue("First"));
  const auto second = dir.write("other/second.smpcat", catalogue("Second"));
  auto shared = xsmp::createXsmpSharedServices();
  xsmp::registerLanguages(*shared);
  cursiv::initializeRoot(dir.path.string(), *shared);
  const auto hasSymbol = [&](std::string_view name) {
    auto found = false;
    (void)shared->indexManager->visitElements(
        nullptr, {}, [&](const auto& description) {
          found |= description.name == name;
          return true;
        });
    return found;
  };
  const auto firstMirror =
      xsmp::smpMirrorUri(cursiv::pathToFileUri(first.string()));
  const auto secondMirror =
      xsmp::smpMirrorUri(cursiv::pathToFileUri(second.string()));
  const auto update = [&](const std::string& uri) {
    const std::string_view view(uri);
    shared->documentBuilder->update(std::span(&view, 1), {}, cursiv::kNoCancel);
  };
  EXPECT_TRUE(hasSymbol("n.First"));
  EXPECT_FALSE(hasSymbol("n.Second"));
  EXPECT_EQ(xsmp::takeMirrorChanges(*shared).changed,
            (std::vector<std::string>{firstMirror}));
  update(secondMirror);
  EXPECT_FALSE(shared->documents->hasDocument(secondMirror));
  EXPECT_FALSE(hasSymbol("n.Second"));
  dir.write("xsmp.project", "project 'Sources' source 'other'\n");
  update(cursiv::pathToFileUri(project.string()));
  EXPECT_FALSE(hasSymbol("n.First"));
  EXPECT_TRUE(hasSymbol("n.Second"));
  EXPECT_FALSE(shared->documents->hasDocument(firstMirror));
  dir.write("other/second.smpcat",
            "<Catalogue xmlns=\"http://www.ecss.nl/smp/2025/Smdl/Catalogue\">");
  update(secondMirror);
  EXPECT_FALSE(hasSymbol("n.Second"));
  EXPECT_FALSE(shared->documents->hasDocument(secondMirror));
  ASSERT_EQ(xsmp::sourceErrors(*shared).size(), 1u);
  dir.write("other/second.smpcat", catalogue("Second"));
  update(secondMirror);
  EXPECT_TRUE(hasSymbol("n.Second"));
  EXPECT_TRUE(xsmp::sourceErrors(*shared).empty());
  dir.write("xsmp.project", "project 'Sources' source 'src' source 'other'\n");
  update(cursiv::pathToFileUri(project.string()));
  EXPECT_TRUE(hasSymbol("n.First"));
  EXPECT_TRUE(hasSymbol("n.Second"));
}

// An XML file that no source root holds and no link names, such as one that
// generation writes, cannot change a mirror.
TEST(SmpWorkspace, OnlyTheXmlFilesThatCanMoveAMirrorRefreshThem) {
  xsmp::ScratchDirectory dir;
  dir.write("xsmp.project", "project 'Mirror' source 'smdl'\n");
  const auto xml = [](std::string_view name, std::string_view include = {}) {
    std::string text =
        R"(<Configuration:Configuration xmlns:Configuration="http://www.ecss.nl/smp/2025/Smdl/Configuration" xmlns:xlink="http://www.w3.org/1999/xlink" Name=")"
        + std::string(name) + R"(">)";
    if (!include.empty())
      text += R"(<Include><Configuration xlink:href=")" + std::string(include)
              + R"(#lib"/></Include>)";
    return text + "</Configuration:Configuration>";
  };
  const auto source =
      dir.write("smdl/model.smpcfg", xml("First", "lib.smpcfg"));
  auto shared = xsmp::createXsmpSharedServices();
  xsmp::registerLanguages(*shared);
  cursiv::initializeRoot(dir.path.string(), *shared);
  const auto mirror =
      xsmp::smpMirrorUri(cursiv::pathToFileUri(source.string()));
  (void)xsmp::takeMirrorChanges(*shared);
  const auto updated = [&](const std::filesystem::path& file) {
    const auto uri = cursiv::pathToFileUri(file.string());
    const std::string_view view(uri);
    shared->documentBuilder->update(std::span(&view, 1), {}, cursiv::kNoCancel);
    return xsmp::takeMirrorChanges(*shared).changed;
  };
  // A refresh would see each new name, so no change means that none ran.
  dir.write("smdl/model.smpcfg", xml("Second", "lib.smpcfg"));
  EXPECT_TRUE(updated(dir.write("smdl-gen/out.smpcfg", xml("Out"))).empty());
  EXPECT_TRUE(updated(dir.write("build/out.smpcfg", xml("Out"))).empty());
  EXPECT_TRUE(updated(dir.write("smdl/.hidden.smpcfg", xml("Out"))).empty());
  // A file of the name that a link looks for, wherever it is.
  EXPECT_EQ(updated(dir.write("build/lib.smpcfg", xml("Lib"))),
            (std::vector<std::string>{mirror}));
  // Any XML file of a source root.
  dir.write("smdl/model.smpcfg", xml("Third", "lib.smpcfg"));
  EXPECT_EQ(updated(dir.write("smdl/other.smpcfg", xml("Other"))).size(), 2u);
}

TEST(SmpWorkspace, EditingNativeDocumentsLeavesTheMirrorsAlone) {
  xsmp::ScratchDirectory dir;
  dir.write("xsmp.project", "project 'Mirror' source '.'\n");
  const auto xml = [](std::string_view name) {
    return R"(<Configuration xmlns="http://www.ecss.nl/smp/2025/Smdl/Configuration" Name=")"
           + std::string(name) + R"("/>)";
  };
  const auto source = dir.write("model.smpcfg", xml("First"));
  const auto other = dir.write("other.xsmpcfg", "configuration Other\n");
  const auto beside = dir.path / "model.xsmpcfg";
  auto shared = xsmp::createXsmpSharedServices();
  xsmp::registerLanguages(*shared);
  cursiv::initializeRoot(dir.path.string(), *shared);
  const auto mirror =
      xsmp::smpMirrorUri(cursiv::pathToFileUri(source.string()));
  (void)xsmp::takeMirrorChanges(*shared);
  const auto updated = [&](const std::filesystem::path& file) {
    const auto uri = cursiv::pathToFileUri(file.string());
    const std::string_view view(uri);
    shared->documentBuilder->update(std::span(&view, 1), {}, cursiv::kNoCancel);
    return xsmp::takeMirrorChanges(*shared);
  };
  // A refresh would see this new name, so no change means that none ran.
  dir.write("model.smpcfg", xml("Second"));
  EXPECT_TRUE(updated(other).changed.empty());
  EXPECT_TRUE(updated(beside).changed.empty());

  // A native file that appears beside the XML file shadows it.
  dir.write("model.xsmpcfg", "configuration Native\n");
  EXPECT_EQ(updated(beside).deleted, (std::vector<std::string>{mirror}));
  EXPECT_FALSE(shared->documents->hasDocument(mirror));

  // Editing it changes nothing more, whatever the XML file now says.
  dir.write("model.smpcfg", "<Configuration");
  dir.write("model.xsmpcfg", "configuration Edited\n");
  const auto edited = updated(beside);
  EXPECT_TRUE(edited.changed.empty());
  EXPECT_TRUE(edited.deleted.empty());

  // Deleting it brings the mirror back.
  dir.write("model.smpcfg", xml("Third"));
  std::filesystem::remove(beside);
  const auto uri = cursiv::pathToFileUri(beside.string());
  const std::string_view view(uri);
  shared->documentBuilder->update({}, std::span(&view, 1), cursiv::kNoCancel);
  EXPECT_EQ(xsmp::takeMirrorChanges(*shared).changed,
            (std::vector<std::string>{mirror}));
  EXPECT_TRUE(shared->documents->hasDocument(mirror));
}

// An update superseded before it starts still applies its changes and tells
// its listeners; the next build finishes them.
TEST(SmpWorkspace, ACancelledUpdateStillAppliesItsChanges) {
  xsmp::ScratchDirectory dir;
  const auto project =
      dir.write("xsmp.project", "project 'Mirror' source 'first'\n");
  const auto xml = [](std::string_view name) {
    return R"(<Configuration xmlns="http://www.ecss.nl/smp/2025/Smdl/Configuration" Name=")"
           + std::string(name) + R"("/>)";
  };
  const auto first = dir.write("first/model.smpcfg", xml("First"));
  const auto second = dir.write("second/model.smpcfg", xml("Second"));
  auto shared = xsmp::createXsmpSharedServices();
  xsmp::registerLanguages(*shared);
  cursiv::initializeRoot(dir.path.string(), *shared);
  const auto firstMirror =
      xsmp::smpMirrorUri(cursiv::pathToFileUri(first.string()));
  const auto secondMirror =
      xsmp::smpMirrorUri(cursiv::pathToFileUri(second.string()));
  const auto text = [&](const std::string& uri) {
    const auto document = shared->documents->getDocument(uri);
    return document ? std::string(document->textDocument().getText())
                    : std::string();
  };
  cursiv::CancellationTokenSource superseded;
  superseded.request_stop();
  const auto cut = [&](const std::filesystem::path& file) {
    const auto uri = cursiv::pathToFileUri(file.string());
    const std::string_view view(uri);
    EXPECT_THROW(shared->documentBuilder->update(std::span(&view, 1), {},
                                                 superseded.get_token()),
                 cursiv::OperationCancelled);
  };
  // The build that follows a cut update names nothing.
  const auto build = [&] {
    shared->documentBuilder->update({}, {}, cursiv::kNoCancel);
  };

  // An XML source changed on disk.
  dir.write("first/model.smpcfg", xml("Edited"));
  cut(first);
  build();
  EXPECT_NE(text(firstMirror).find("configuration Edited"), std::string::npos);

  // A project changed on disk.
  dir.write("xsmp.project", "project 'Mirror' source 'second'\n");
  cut(project);
  EXPECT_FALSE(shared->documents->hasDocument(firstMirror));
  build();
  EXPECT_NE(text(secondMirror).find("configuration Second"), std::string::npos);

  // An open project edited in place: nobody keeps its dropped tree.
  const auto held =
      shared->documents->getDocument(cursiv::pathToFileUri(project.string()));
  ASSERT_EQ(shared->projectManager->getProjects().size(), 1u);
  held->isOpen = true;
  shared->documentFactory->attachTextDocument(
      *held,
      cursiv::TextDocument::create(std::string(held->uri), "xsmpproject", 1,
                                   "project 'Renamed' source 'second'\n"));
  cut(project);
  ASSERT_TRUE(shared->projectManager->getProjects().empty());
  build();
  ASSERT_EQ(shared->projectManager->getProjects().size(), 1u);
  EXPECT_EQ(shared->projectManager->getProjects().front()->name, "Renamed");
}

// An edit that cuts a change of folders cuts its build, never its scan: no
// later update would look for the files again.
TEST(SmpWorkspace, ACancelledScanStillFollowsTheFolders) {
  xsmp::ScratchDirectory dir;
  const auto kept = dir.write("kept/k.xsmpcat", "catalogue kept\n");
  const auto left = dir.write("left/l.xsmpcat", "catalogue left\n");
  const auto added = dir.write("added/sub/a.xsmpcat", "catalogue added\n");
  dir.write("added/xsmp.project", "project 'Added' source '.'\n");
  const auto xml = dir.write(
      "added/model.smpcfg",
      R"(<Configuration xmlns="http://www.ecss.nl/smp/2025/Smdl/Configuration" Name="Model"/>)");
  auto shared = xsmp::createXsmpSharedServices();
  xsmp::registerLanguages(*shared);
  const auto folder = [&](std::string_view name) {
    return cursiv::WorkspaceFolder{
        .uri = cursiv::pathToFileUri((dir.path / name).string()),
        .name = std::string(name)};
  };
  const auto holds = [&](const std::filesystem::path& file) {
    return shared->documents->hasDocument(cursiv::pathToFileUri(file.string()));
  };
  const std::vector before{folder("kept"), folder("left")};
  shared->workspaceManager->initializeWorkspace(before, cursiv::kNoCancel);
  ASSERT_TRUE(holds(kept) && holds(left));

  cursiv::CancellationTokenSource superseded;
  superseded.request_stop();
  const std::vector after{folder("kept"), folder("added")};
  EXPECT_THROW(shared->workspaceManager->initializeWorkspace(
                   after, superseded.get_token()),
               cursiv::OperationCancelled);
  EXPECT_TRUE(holds(kept) && holds(added));
  EXPECT_FALSE(holds(left));
  const auto mirror = shared->documents->getDocument(
      xsmp::smpMirrorUri(cursiv::pathToFileUri(xml.string())));
  ASSERT_TRUE(mirror);

  shared->documentBuilder->update({}, {}, cursiv::kNoCancel);
  EXPECT_GE(mirror->state.load(), cursiv::DocumentState::IndexedReferences);
}

// A mirror links a builtin type by its `Id` or by its qualified name.
TEST(SmpWorkspace, MirrorsResolveBuiltinIdsAndQualifiedNames) {
  auto shared = xsmp::createXsmpSharedServices();
  xsmp::registerLanguages(*shared);
  xsmp::ScratchDirectory dir;
  std::vector<std::filesystem::path> sources;
  for (const auto& [standard, fragment] :
       {std::pair{"ECSS_SMP_2020", "Smp.Services.IEventManager"},
        std::pair{"ECSS_SMP_2025",
                  "_smp2_Smp.xml_Smp.Services.IEventManager"}}) {
    const auto folder = std::string(standard) + "/";
    dir.write(folder + "xsmp.project", std::string("project '") + standard
                                           + "' using '" + standard
                                           + "'\nsource 'src'\n");
    sources.push_back(dir.write(
        folder + "src/events.smpcat",
        std::string(
            R"(<Catalogue:Catalogue xmlns:Catalogue="http://www.ecss.nl/smp/2019/Smdl/Catalogue" xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance" xmlns:xlink="http://www.w3.org/1999/xlink" Name="Events_)")
            + standard
            + R"("><Namespace Name="demo"><Type xsi:type="Catalogue:Interface" Id="events" Name="IEvents" Uuid="11111111-1111-1111-1111-00000000)"
            + std::string(standard).substr(9)
            + R"("><Base xlink:href="http://www.ecss.nl/smp/2019/Smdl#)"
            + fragment + R"("/></Type></Namespace></Catalogue:Catalogue>)"));
  }
  cursiv::initializeRoot(dir.path.string(), *shared);
  for (const auto& source : sources) {
    SCOPED_TRACE(source.string());
    const auto mirror =
        xsmp::smpMirrorUri(cursiv::pathToFileUri(source.string()));
    EXPECT_NE(shared->fileSystemProvider->readFile(mirror).find(
                  "interface IEvents extends Smp.Services.IEventManager"),
              std::string::npos);
    const auto document = shared->documents->getDocument(mirror);
    ASSERT_NE(document, nullptr);
    for (const auto& diagnostic : document->diagnostics)
      EXPECT_NE(diagnostic.severity, cursiv::DiagnosticSeverity::Error)
          << diagnostic.message;
  }
}

// A project source can name one XML file, which then enters alone.
TEST(SmpWorkspace, ASourceCanNameOneXmlFile) {
  const auto catalogue = [](std::string_view name) {
    return std::string(
               R"(<Catalogue:Catalogue xmlns:Catalogue="http://www.ecss.nl/smp/2025/Smdl/Catalogue" xmlns:Types="http://www.ecss.nl/smp/2025/Core/Types" xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance" Id=")")
           + std::string(name) + R"(" Name=")" + std::string(name)
           + R"("><Namespace Id="dep" Name="dep"><Type xsi:type="Types:Structure" Id="dep.Value" Name="Value" Visibility="public" Uuid="11111111-1111-1111-1111-111111111111"/></Namespace></Catalogue:Catalogue>)";
  };
  const auto open = [](const xsmp::ScratchDirectory& dir,
                       std::string_view source) {
    dir.write("xsmp.project", "project 'app' using 'ECSS_SMP_2025'\nsource '"
                                  + std::string(source)
                                  + "'\nsource 'app.xsmpcat'\n");
    dir.write("app.xsmpcat",
              "catalogue App\nnamespace app { /** @uuid "
              "22222222-2222-2222-2222-222222222222 */ public struct Owner { "
              "field dep.Value value } }");
    auto shared = xsmp::createXsmpSharedServices();
    xsmp::registerLanguages(*shared);
    cursiv::initializeRoot(dir.path.string(), *shared);
    return shared;
  };
  for (const auto& [source, file] :
       {std::pair{"external.smpcat", "external.smpcat"},
        std::pair{"src", "src/external.smpcat"},
        std::pair{"folder.smpcat", "folder.smpcat/external.smpcat"}}) {
    SCOPED_TRACE(source);
    const xsmp::ScratchDirectory dir;
    const auto path = dir.write(file, catalogue("External"));
    const auto other = dir.write("other.smpcat", catalogue("Other"));
    const auto shared = open(dir, source);
    const auto mirror =
        xsmp::smpMirrorUri(cursiv::pathToFileUri(path.string()));
    EXPECT_TRUE(shared->documents->hasDocument(mirror));
    EXPECT_NE(
        shared->fileSystemProvider->readFile(mirror).find("catalogue External"),
        std::string::npos);
    EXPECT_FALSE(shared->documents->hasDocument(
        xsmp::smpMirrorUri(cursiv::pathToFileUri(other.string()))));
    auto native = shared->documents->getDocument(
        cursiv::pathToFileUri((dir.path / "app.xsmpcat").string()));
    ASSERT_NE(native, nullptr);
    auto* nativePtr = native.get();
    shared->documentBuilder->build(std::span(&nativePtr, 1), cursiv::kNoCancel,
                                   {.validation = true});
    for (const auto& diagnostic : native->diagnostics)
      EXPECT_NE(diagnostic.severity, cursiv::DiagnosticSeverity::Error)
          << diagnostic.message;
  }

  const xsmp::ScratchDirectory dir;
  const auto path = dir.write("external.smpcat", catalogue("External"));
  const auto sourceUri = cursiv::pathToFileUri(path.string());
  const auto mirror = xsmp::smpMirrorUri(sourceUri);
  const auto shared = open(dir, "external.smpcat");
  const std::string_view source = sourceUri;
  std::filesystem::remove(path);
  shared->documentBuilder->update({}, std::span(&source, 1), cursiv::kNoCancel);
  EXPECT_FALSE(shared->documents->hasDocument(mirror));
  dir.write("external.smpcat", catalogue("Recreated"));
  shared->documentBuilder->update(std::span(&source, 1), {}, cursiv::kNoCancel);
  EXPECT_TRUE(shared->documents->hasDocument(mirror));
  EXPECT_NE(
      shared->fileSystemProvider->readFile(mirror).find("catalogue Recreated"),
      std::string::npos);

  dir.write("external.xsmpcat", "catalogue Native\n");
  const auto sidecar = open(dir, "external.smpcat");
  EXPECT_FALSE(sidecar->documents->hasDocument(mirror));
  const auto warnings = xsmp::sourceWarnings(*sidecar);
  ASSERT_EQ(warnings.size(), 1u);
  EXPECT_EQ(warnings[0].second,
            "Ignoring 'external.smpcat' because 'external.xsmpcat' is present "
            "in the same source folder.");
}
