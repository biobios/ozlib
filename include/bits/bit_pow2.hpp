#pragma once

#include <bits/namespace.hpp>

#include <bits/arithmetic_traits.hpp>
#include <bits/bit_count.hpp>
#include <bits/fundamental_traits.hpp>
#include <bits/numeric_limits.hpp>

namespace OZLIB_NAMESPACE {
namespace impl {
template <typename T>
    requires(is_integral_v<T> && is_unsigned_v<T>)
constexpr int bit_width(T x) noexcept {
    return numeric_limits<T>::digits - countl_zero(x);
}
template <typename T>
    requires(is_integral_v<T> && is_unsigned_v<T>)
constexpr bool has_single_bit(T x) noexcept {
    return x != 0 && (x & (x - 1)) == 0;
}
}
}