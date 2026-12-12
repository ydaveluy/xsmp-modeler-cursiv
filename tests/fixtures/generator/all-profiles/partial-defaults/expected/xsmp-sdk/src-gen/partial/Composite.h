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
struct Composite {
    static constexpr ::Smp::Int32 DefaultCount{17};
    ::Smp::Int32 first{1};
    ::partial::Pair pair{ 3};
    ::partial::Vector vector{{ 4, 5}};
    ::partial::Matrix matrix{{ {{ 6, 7}}, {{ 8, 9}}}};
    ::partial::Label label{"hello"};
    ::partial::Mode mode{::partial::Mode::On};
    ::Smp::Int32 count{DefaultCount};
    ::Smp::Bool enabled{true};

    static void _Register(::Smp::Publication::ITypeRegistry* registry);

    template<typename _BASE> struct _Field : public _BASE {
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry,
               ::Smp::Uuid typeUuid, ::Smp::String8 name,
               ::Smp::String8 description = "", ::Smp::IObject *parent = nullptr,
               ::Smp::ViewKind view = ::Smp::ViewKind::VK_All)
            : _Field(typeRegistry, typeUuid, name, description, parent, view,
                     ::partial::Composite{}) {}
        _Field(::Smp::Publication::ITypeRegistry *typeRegistry, ::Smp::Uuid typeUuid,
               ::Smp::String8 name, ::Smp::String8 description, ::Smp::IObject *parent,
               ::Smp::ViewKind view, const ::partial::Composite &value) :
            _BASE(typeRegistry, typeUuid, name, description, parent, view),
            // Field first
            first{
                typeRegistry, // Type Registry
                ::Smp::Uuids::Uuid_Int32, //Type UUID
                "first", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.first // Value
            },
            // Field pair
            pair{
                typeRegistry, // Type Registry
                ::partial::Uuid_Pair, //Type UUID
                "pair", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.pair // Value
            },
            // Field vector
            vector{
                typeRegistry, // Type Registry
                ::partial::Uuid_Vector, //Type UUID
                "vector", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.vector // Value
            },
            // Field matrix
            matrix{
                typeRegistry, // Type Registry
                ::partial::Uuid_Matrix, //Type UUID
                "matrix", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.matrix // Value
            },
            // Field label
            label{
                typeRegistry, // Type Registry
                ::partial::Uuid_Label, //Type UUID
                "label", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.label // Value
            },
            // Field mode
            mode{
                typeRegistry, // Type Registry
                ::partial::Uuid_Mode, //Type UUID
                "mode", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.mode // Value
            },
            // Field count
            count{
                typeRegistry, // Type Registry
                ::Smp::Uuids::Uuid_Int32, //Type UUID
                "count", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.count // Value
            },
            // Field enabled
            enabled{
                typeRegistry, // Type Registry
                ::Smp::Uuids::Uuid_Bool, //Type UUID
                "enabled", // Name
                "", // Description
                this, // Parent
                view, // View Kind
                value.enabled // Value
            }
        {
        }
        _Field(const _Field&) = delete;
        _Field& operator=(const _Field&) = delete;

        // copy operator from ::partial::Composite
        _Field & operator=(const ::partial::Composite &other) {
            this->first = other.first;
            this->pair = other.pair;
            this->vector = other.vector;
            this->matrix = other.matrix;
            this->label = other.label;
            this->mode = other.mode;
            this->count = other.count;
            this->enabled = other.enabled;
            return *this;
        }

        // implicit convertion to ::partial::Composite
        operator ::partial::Composite() const noexcept {
            return {first, pair, vector, matrix, label, mode, count, enabled};
        }

        // Fields declaration
        typename _BASE::template Field<::Smp::Int32> first;
        typename _BASE::template Field<::partial::Pair> pair;
        typename _BASE::template Field<::partial::Vector> vector;
        typename _BASE::template Field<::partial::Matrix> matrix;
        typename _BASE::template Field<::partial::Label> label;
        typename _BASE::template Field<::partial::Mode> mode;
        typename _BASE::template Field<::Smp::Int32> count;
        typename _BASE::template Field<::Smp::Bool> enabled;
    };
};

/// Universally unique identifier of type Composite.
inline constexpr ::Smp::Uuid Uuid_Composite { 0x10000000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000008U };
} // namespace partial

#endif // PARTIAL_COMPOSITE_H_
