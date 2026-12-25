#pragma once

#include <cursiv/navigation/DefaultDefinitionProvider.hpp>
#include <cursiv/navigation/TypeDefinitionProvider.hpp>
#include <cursiv/references/DefaultReferences.hpp>
#include <cursiv/text/Position.hpp>
#include <optional>

namespace xsmp {

// Where `target` is declared: its construct, with its name selected. Nothing
// for a target with no name in a parsed document.
std::optional<cursiv::lsp::LocationLink> targetLink(
    const cursiv::AstNode& target, const cursiv::CancellationToken&);

// What a caret denotes in the deployment languages, beyond the default's
// resolved references: on a `{name}` placeholder, its template parameter; on a
// pattern path segment, the member it resolves to. The references of a template
// parameter hold its placeholders too. Go to definition, references, highlight
// and rename all read this.
class XsmpDeploymentReferences final : public cursiv::DefaultReferences {
 public:
  using DefaultReferences::DefaultReferences;
  cursiv::Declaration findDeclarations(
      const cursiv::Document&, cursiv::TextOffset,
      const cursiv::CancellationToken&) const override;

  std::vector<cursiv::ReferenceDescription> findReferences(
      std::span<const cursiv::AstNode* const>,
      const cursiv::FindReferencesOptions&,
      const cursiv::CancellationToken&) const override;
};

// Go to definition in the deployment languages. On top of the default: each
// `{name}` placeholder inside a token and pattern path segments lead somewhere,
// and an `unsafe` name, which is not checked, leads nowhere.
class XsmpDefinitionProvider final : public cursiv::DefaultDefinitionProvider {
 public:
  using DefaultDefinitionProvider::DefaultDefinitionProvider;

  std::vector<cursiv::lsp::LocationLink> getDefinition(
      const cursiv::Document&, cursiv::Position,
      const cursiv::CancellationToken&) const override;
};

// Go to type definition in catalogues: where the caret stands on a type, its
// declaration; on a member, the declaration of its type. Anything else gives
// nothing.
class XsmpcatTypeDefinitionProvider final
    : public cursiv::TypeDefinitionProvider {
 public:
  explicit XsmpcatTypeDefinitionProvider(const cursiv::CoreServices& services)
      : services(services) {}

  std::vector<cursiv::lsp::LocationLink> getTypeDefinition(
      const cursiv::Document&, cursiv::Position,
      const cursiv::CancellationToken&) const override;

 private:
  const cursiv::CoreServices& services;
};

}  // namespace xsmp
