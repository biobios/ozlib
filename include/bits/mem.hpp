#pragma once

#include <bits/namespace.hpp>

#include <bits/size_t.hpp>

namespace OZLIB_NAMESPACE {
namespace impl {
inline int memcmp(const void* lhs, const void* rhs, size_t n) {
    return __builtin_memcmp(lhs, rhs, n);
}
inline void* memcpy(void* dest, const void* src, size_t n) {
    return __builtin_memcpy(dest, src, n);
}
inline void* memset(void* dest, int c, size_t n) {
    return __builtin_memset(dest, c, n);
}
inline void* memset_explicit(void* dest, int c, size_t n) {
#if defined(__GNUC__) || defined(__clang__)
    memset(dest, c, n);
    __asm__ __volatile__("" : : "r"(dest) : "memory");
#else
    static void* (*const volatile volatile_memset)(void*, int, size_t) = memset;
    volatile_memset(dest, c, n);
#endif
    return dest;
}
}
}