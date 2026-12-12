// -----------------------------------------------------------------------------
// File Name    : Independent.cpp
// -----------------------------------------------------------------------------
/// @file enumdeps/Independent.cpp
// This file is auto-generated, Do not edit otherwise your changes will be lost

// ----------------------------------------------------------------------------
// --------------------------- Include Header Files ---------------------------
// ----------------------------------------------------------------------------

#include <enumdeps/Independent.h>
#include <Smp/Publication/IEnumerationType.h>

#if defined(__has_include)
#if __has_include(<Smp/Version.h>)
#include <Smp/Version.h>
#endif
#endif

#ifndef ECSS_SMP_VERSION
#define ECSS_SMP_VERSION 202003L
#endif

namespace enumdeps
{
void _Register_Independent(::Smp::Publication::ITypeRegistry* registry) {
    auto *type = registry->AddEnumerationType(
        "Independent", // Name
        "", // Description
        ::enumdeps::Uuid_Independent // UUID
    #if ECSS_SMP_VERSION < 202503L
        , sizeof(::enumdeps::Independent) // Size
    #endif
    );

    // Register the Literals of the Enumeration
    type->AddLiteral("First", "", static_cast<::Smp::Int32>(::enumdeps::Independent::First));
    type->AddLiteral("Next", "", static_cast<::Smp::Int32>(::enumdeps::Independent::Next));
}
} // namespace enumdeps
