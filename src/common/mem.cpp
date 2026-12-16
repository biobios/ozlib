#include <bits/namespace.hpp>
#include <bits/size_t.hpp>

#if defined(__clang__)
#define OZLIB_NO_BUILTIN(name) __attribute__((no_builtin(name)))
#elif defined(__GNUC__)
#define OZLIB_NO_BUILTIN(name) __attribute__((optimize("no-tree-loop-distribute-patterns")))
#else
#define OZLIB_NO_BUILTIN(name)
#endif

#if !__STDC_HOSTED__
extern "C" {
OZLIB_NO_BUILTIN("memcmp")
int memcmp(const void* lhs, const void* rhs, OZLIB_NAMESPACE::impl::size_t n) {
    using OZLIB_NAMESPACE::impl::size_t;
    auto* l = static_cast<const unsigned char*>(lhs);
    auto* r = static_cast<const unsigned char*>(rhs);
    for (size_t i = 0; i < n; ++i) {
        if (l[i] != r[i]) {
            return (l[i] < r[i]) ? -1 : 1;
        }
    }
    return 0;
}
OZLIB_NO_BUILTIN("memcpy")
void* memcpy(void* dest, const void* src, OZLIB_NAMESPACE::impl::size_t n) {
    using OZLIB_NAMESPACE::impl::size_t;
    auto* d = static_cast<unsigned char*>(dest);
    auto* s = static_cast<const unsigned char*>(src);
    for (size_t i = 0; i < n; ++i) {
        d[i] = s[i];
    }
    return dest;
}
OZLIB_NO_BUILTIN("memset")
void* memset(void* dest, int c, OZLIB_NAMESPACE::impl::size_t n) {
    using OZLIB_NAMESPACE::impl::size_t;
    auto* d = static_cast<unsigned char*>(dest);
    const auto val = static_cast<unsigned char>(c);
    for (size_t i = 0; i < n; ++i) {
        d[i] = val;
    }
    return dest;
}
}
#endif