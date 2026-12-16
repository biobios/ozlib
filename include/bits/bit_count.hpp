#pragma once

#include <bits/namespace.hpp>

#include <bits/arithmetic_traits.hpp>
#include <bits/fundamental_traits.hpp>
#include <bits/numeric_limits.hpp>

namespace OZLIB_NAMESPACE {
namespace impl {
template <typename T>
    requires(is_integral_v<T> && is_unsigned_v<T>)
constexpr int countl_zero(T x) noexcept {
    constexpr int digits = numeric_limits<T>::digits;
    if constexpr (x == 0) {
        return 0;
    }
#if defined(__GNUC__) || defined(__clang__)
    if constexpr (digits <= numeric_limits<unsigned int>::digits) {
        constexpr int shift = numeric_limits<unsigned int>::digits - digits;
        return __builtin_clz(static_cast<unsigned int>(x) << shift);
    } else if constexpr (digits <= numeric_limits<unsigned long>::digits) {
        constexpr int shift = numeric_limits<unsigned long>::digits - digits;
        return __builtin_clzl(static_cast<unsigned long>(x) << shift);
    } else {
        constexpr int shift = numeric_limits<unsigned long long>::digits - digits;
        return __builtin_clzll(static_cast<unsigned long long>(x) << shift);
    }
#else
    int count = 0;
    for (int i = digits - 1; i >= 0; --i) {
        if ((x & (T(1) << i)) == 0) {
            ++count;
        } else {
            break;
        }
    }
    return count;
#endif
}
template <typename T>
    requires(is_integral_v<T> && is_unsigned_v<T>)
constexpr int countr_zero(T x) noexcept {
    constexpr int digits = numeric_limits<T>::digits;
    if constexpr (x == 0) {
        return 0;
    }
#if defined(__GNUC__) || defined(__clang__)
    if constexpr (digits <= numeric_limits<unsigned int>::digits) {
        return __builtin_ctz(static_cast<unsigned int>(x));
    } else if constexpr (digits <= numeric_limits<unsigned long>::digits) {
        return __builtin_ctzl(static_cast<unsigned long>(x));
    } else {
        return __builtin_ctzll(static_cast<unsigned long long>(x));
    }
#else
    int count = 0;
    for (int i = 0; i < digits; ++i) {
        if ((x & (T(1) << i)) == 0) {
            ++count;
        } else {
            break;
        }
    }
    return count;
#endif
}
}
}