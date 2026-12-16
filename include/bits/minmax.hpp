#pragma once

#include <bits/namespace.hpp>

namespace OZLIB_NAMESPACE {
namespace impl {
template <typename T>
constexpr const T& min(const T& a, const T& b) {
    if (b < a) {
        return b;
    }
    return a;
}
template <typename T, typename Compare>
constexpr const T& min(const T& a, const T& b, Compare comp) {
    if (comp(b, a)) {
        return b;
    }
    return a;
}

template <typename T>
constexpr const T& max(const T& a, const T& b) {
    if (a < b) {
        return b;
    }
    return a;
}

template <typename T, typename Compare>
constexpr const T& max(const T& a, const T& b, Compare comp) {
    if (comp(a, b)) {
        return b;
    }
    return a;
}
}
}