// -----------------------------------------------------------------------------
// File Name    : Label.h
// -----------------------------------------------------------------------------
/// @file partial/Label.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef PARTIAL_LABEL_H_
#define PARTIAL_LABEL_H_

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <esa/ecss/smp/cdk/String.h>
#include <Smp/Publication/ITypeRegistry.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace partial
{
using Label = ::esa::ecss::smp::cdk::String<16>;

/// Universally unique identifier of type Label.
constexpr ::Smp::Uuid Uuid_Label { 0x10000000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000006U };

void _Register_Label(::Smp::Publication::ITypeRegistry* registry);
} // namespace partial

#endif // PARTIAL_LABEL_H_
