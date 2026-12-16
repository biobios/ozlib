#include <bits/mem.hpp>

namespace OZLIB_NAMESPACE {
namespace impl {
int memcmp(const void* lhs, const void* rhs, size_t n) {
#if defined(__has_builtin) && __has_builtin(__builtin_memcmp)
    return __builtin_memcmp(lhs, rhs, n);
#else
    auto* l = static_cast<const unsigned char*>(lhs);
    auto* r = static_cast<const unsigned char*>(rhs);
    for (size_t i = 0; i < n; ++i) {
        if (l[i] < r[i]) {
            return -1;
        } else if (l[i] > r[i]) {
            return 1;
        }
    }
    return 0;
#endif
}

void* memcpy(void* dest, const void* src, size_t n) {
#if defined(__has_builtin) && __has_builtin(__builtin_memcpy)
    return __builtin_memcpy(dest, src, n);
#else
    auto* d = static_cast<unsigned char*>(dest);
    auto* s = static_cast<const unsigned char*>(src);
    for (size_t i = 0; i < n; ++i) {
        d[i] = s[i];
    }
    return dest;
#endif
}

void* memset(void* dest, int c, size_t n) {
#if defined(__has_builtin) && __has_builtin(__builtin_memset)
    return __builtin_memset(dest, c, n);
#else
    auto* d = static_cast<unsigned char*>(dest);
    for (size_t i = 0; i < n; ++i) {
        d[i] = static_cast<unsigned char>(c);
    }
    return dest;
#endif
}

void* memset_explicit(void* dest, int c, size_t n) {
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