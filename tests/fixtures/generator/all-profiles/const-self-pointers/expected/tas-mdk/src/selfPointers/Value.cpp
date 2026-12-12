// -----------------------------------------------------------------------------
// File Name    : Value.cpp
// -----------------------------------------------------------------------------
/// @file selfPointers/Value.cpp

#include <selfPointers/Value.h>

namespace selfPointers
{
::selfPointers::Value* Value::mutableSelf() const {
    // TODO
    return nullptr;
}

::selfPointers::Value* Value::self() {
    // TODO
    return this;
}

const ::selfPointers::Value* Value::constantSelf() const {
    // TODO
    return this;
}

::selfPointers::Value* Value::staticSelf() {
    // TODO
    return nullptr;
}
} // namespace selfPointers
