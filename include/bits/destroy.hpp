#pragma once

#include <bits/namespace.hpp>

#include <bits/compound_traits.hpp>
#include <bits/iterator_utils.hpp>
#include <bits/pointer_utils.hpp>

namespace OZLIB_NAMESPACE {
namespace impl {

template <typename T>
constexpr void destroy_at(T* location);

template <typename ForwardIterator>
constexpr void destroy(ForwardIterator first, ForwardIterator last) {
    for (; first != last; ++first) {
        destroy_at(addressof(*first));
    }
};

template <typename T>
constexpr void destroy_at(T* location) {
    if constexpr (is_array_v<T>) {
        destroy(begin(*location), end(*location));
    } else {
        location->~T();
    }
}
}
}