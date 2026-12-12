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
#include <TasMdk/Types/Structure.h>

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

template<bool ...Opts>
struct _Composite : public ::TasMdk::Types::StructureType<Opts...>
{
    // the equivalent raw_type
    using raw_type = ::partial::Composite;

    // constructor
    _Composite(const std::string& name, const std::string& description,
            Smp::IObject *parent, Smp::ViewKind view,
            const Smp::Publication::ITypeRegistry *type_registry, Smp::Uuid typeUuid,
            const raw_type &default_value = raw_type{}) :
            ::TasMdk::Types::StructureType<Opts...>(name, description, parent, view, type_registry->GetType(typeUuid)),
            /// first initialization
            first{"first", "", this, view, type_registry, ::Smp::Uuids::Uuid_Int32, default_value.first},
            /// pair initialization
            pair{"pair", "", this, view, type_registry, ::partial::Uuid_Pair, default_value.pair},
            /// vector initialization
            vector{"vector", "", this, view, type_registry, ::partial::Uuid_Vector, default_value.vector},
            /// matrix initialization
            matrix{"matrix", "", this, view, type_registry, ::partial::Uuid_Matrix, default_value.matrix},
            /// label initialization
            label{"label", "", this, view, type_registry, ::partial::Uuid_Label, default_value.label},
            /// mode initialization
            mode{"mode", "", this, view, type_registry, ::partial::Uuid_Mode, default_value.mode},
            /// count initialization
            count{"count", "", this, view, type_registry, ::Smp::Uuids::Uuid_Int32, default_value.count},
            /// enabled initialization
            enabled{"enabled", "", this, view, type_registry, ::Smp::Uuids::Uuid_Bool, default_value.enabled} {
    }

    // copy operator
    _Composite & operator=(const _Composite &other)
    {
        first = other.first;
        pair = other.pair;
        vector = other.vector;
        matrix = other.matrix;
        label = other.label;
        mode = other.mode;
        count = other.count;
        enabled = other.enabled;
        return *this;
    }

    // copy operator from raw_type
    _Composite & operator=(const raw_type &other)
    {
        first = other.first;
        pair = other.pair;
        vector = other.vector;
        matrix = other.matrix;
        label = other.label;
        mode = other.mode;
        count = other.count;
        enabled = other.enabled;
        return *this;
    }

    // convert to raw_type
    operator raw_type() const noexcept
    {
        return {first, pair, vector, matrix, label, mode, count, enabled};
    }
    typename ::TasMdk::SimpleField<::Smp::Int32>::in<Opts...>::type first;
    typename ::TasMdk::StructureField<::partial::_Pair>::in<Opts...>::type pair;
    typename ::TasMdk::ArrayField<::partial::_Vector>::in<Opts...>::type vector;
    typename ::TasMdk::ArrayField<::partial::_Matrix>::in<Opts...>::type matrix;
    typename ::TasMdk::SimpleField<::partial::Label>::in<Opts...>::type label;
    typename ::TasMdk::SimpleField<::partial::Mode>::in<Opts...>::type mode;
    typename ::TasMdk::SimpleField<::Smp::Int32>::in<Opts...>::type count;
    typename ::TasMdk::SimpleField<::Smp::Bool>::in<Opts...>::type enabled;
};
} // namespace partial

#endif // PARTIAL_COMPOSITE_H_
