#pragma once

#include <cursiv/hierarchy/TypeHierarchyProvider.hpp>
#include <cursiv/services/CoreServices.hpp>
#include <cursiv/text/Position.hpp>

namespace xsmp {

// Direct inheritance and implementation relationships between catalogue types.
class XsmpcatTypeHierarchyProvider final
    : public cursiv::TypeHierarchyProvider {
 public:
  explicit XsmpcatTypeHierarchyProvider(const cursiv::CoreServices& services)
      : _core(services) {}

  std::vector<cursiv::lsp::TypeHierarchyItem> prepareTypeHierarchy(
      const cursiv::Document&, cursiv::Position,
      const cursiv::CancellationToken&) const override;

  std::vector<cursiv::lsp::TypeHierarchyItem> supertypes(
      const cursiv::lsp::TypeHierarchyItem&,
      const cursiv::CancellationToken&) const override;

  std::vector<cursiv::lsp::TypeHierarchyItem> subtypes(
      const cursiv::lsp::TypeHierarchyItem&,
      const cursiv::CancellationToken&) const override;

 private:
  const cursiv::CoreServices& _core;
};

}  // namespace xsmp
