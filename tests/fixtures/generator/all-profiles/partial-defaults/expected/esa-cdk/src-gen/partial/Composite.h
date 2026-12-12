// -----------------------------------------------------------------------------
// File Name    : Composite.h
// -----------------------------------------------------------------------------
/// @file partial/Composite.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef PARTIAL_COMPOSITE_H_
#define PARTIAL_COMPOSITE_H_

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <partial/Label.h>
#include <partial/Matrix.h>
#include <partial/Mode.h>
#include <partial/Pair.h>
#include <partial/Vector.h>
#include <Smp/PrimitiveTypes.h>
#include <Smp/Publication/ITypeRegistry.h>
#include <Smp/ViewKind.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace partial
{
struct Composite
{
    static constexpr ::Smp::Int32 DefaultCount{17};
    ::Smp::Int32 first{1};
    ::partial::Pair pair{ 3};
    ::partial::Vector vector{{ 4, 5}};
    ::partial::Matrix matrix{{ {{ 6, 7}}, {{ 8, 9}}}};
    ::partial::Label label{"hello"};
    ::partial::Mode mode{::partial::Mode::On};
    ::Smp::Int32 count{DefaultCount};
    ::Smp::Bool enabled{true};

    Composite() = default;
    ~Composite() = default;
    Composite(const Composite&) = default;
    Composite(Composite&&) = default;
    Composite(::Smp::Int32 first, ::partial::Pair pair = ::partial::Pair{ 3}, ::partial::Vector vector = ::partial::Vector{{ 4, 5}}, ::partial::Matrix matrix = ::partial::Matrix{{ {{ 6, 7}}, {{ 8, 9}}}}, ::partial::Label label = ::partial::Label{"hello"}, ::partial::Mode mode = ::partial::Mode{::partial::Mode::On}, ::Smp::Int32 count = ::Smp::Int32{DefaultCount}, ::Smp::Bool enabled = ::Smp::Bool{true}):
    first(first), pair(pair), vector(vector), matrix(matrix), label(label), mode(mode), count(count), enabled(enabled) {}
    Composite& operator=(const Composite&) = default;

    static void _Register(::Smp::Publication::ITypeRegistry* registry);
};

/// Universally unique identifier of type Composite.
constexpr ::Smp::Uuid Uuid_Composite { 0x10000000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000008U };
} // namespace partial

#endif // PARTIAL_COMPOSITE_H_
