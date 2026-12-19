#pragma once

#include <cursiv/references/DefaultScopeProvider.hpp>
#include <xsmp/XsmpcatCoreServices.hpp>

namespace xsmp {

// Scoping of a catalogue. A name is looked up in the enclosing elements, each
// with what it inherits, then in the documents the project makes visible, where
// `Smp.` and `Attributes.` may be left out of it.
class XsmpcatScopeProvider final : public cursiv::DefaultScopeProvider {
 public:
  explicit XsmpcatScopeProvider(const XsmpcatCoreServices& services)
      : DefaultScopeProvider(services), _xsmpServices(services) {}

  const cursiv::AstNodeDescription* getScopeEntry(
      const cursiv::ReferenceInfo&, std::string_view name) const override;

  bool visitScopeEntries(
      const cursiv::ReferenceInfo&,
      cursiv::FunctionRef<bool(const cursiv::AstNodeDescription&)>)
      const override;

  bool visitScopeEntries(
      const cursiv::ReferenceInfo&, std::string_view name,
      cursiv::FunctionRef<bool(const cursiv::AstNodeDescription&)>)
      const override;

 private:
  bool visitGlobalScope(
      const cursiv::ReferenceInfo&, const cursiv::NameQuery&,
      cursiv::FunctionRef<bool(const cursiv::AstNodeDescription&)>)
      const override;

  // The entries of the enclosing elements and of what they inherit, innermost
  // first, one per name at each level. An empty name visits them all. The field
  // of a designated initializer looks in the structure it initializes instead.
  bool visitLocal(
      const cursiv::ReferenceInfo&, std::string_view,
      cursiv::FunctionRef<bool(const cursiv::AstNodeDescription&)>) const;

  const XsmpcatCoreServices& _xsmpServices;
};

}  // namespace xsmp
