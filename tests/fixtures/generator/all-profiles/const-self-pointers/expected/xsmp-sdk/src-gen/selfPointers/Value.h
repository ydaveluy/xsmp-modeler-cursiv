// -----------------------------------------------------------------------------
// File Name    : Value.h
// -----------------------------------------------------------------------------
/// @file selfPointers/Value.h
// This file is auto-generated, Do not edit otherwise your changes will be lost

#ifndef SELFPOINTERS_VALUE_H_
#define SELFPOINTERS_VALUE_H_

// ----------------------------------------------------------------------------
// --------------------------- Forward Declarations ---------------------------
// ----------------------------------------------------------------------------

namespace selfPointers
{
class Value;
} // namespace selfPointers

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <Smp/Publication/ITypeRegistry.h>

// ----------------------------------------------------------------------------
// --------------------------- Types and Interfaces ---------------------------
// ----------------------------------------------------------------------------

namespace selfPointers
{
class Value
{
    public:
    static void _Register(::Smp::Publication::ITypeRegistry* registry);

    Value() = default;
    ~Value() noexcept = default;
    Value(const Value&) = default;

    ::selfPointers::Value* mutableSelf() const;
    ::selfPointers::Value* self();
    const ::selfPointers::Value* constantSelf() const;
    static ::selfPointers::Value* staticSelf();
};

/// Universally unique identifier of type Value.
inline constexpr ::Smp::Uuid Uuid_Value { 0x89000000U, 0x0000U, 0x4000U, 0x8000U, 0x000000000302U };
} // namespace selfPointers

#endif // SELFPOINTERS_VALUE_H_
