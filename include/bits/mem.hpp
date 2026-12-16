#pragma once

#include <bits/namespace.hpp>

#include <bits/size_t.hpp>

namespace OZLIB_NAMESPACE {
namespace impl {
int memcmp(const void* lhs, const void* rhs, size_t n);
void* memcpy(void* dest, const void* src, size_t n);
void* memset(void* dest, int c, size_t n);
void* memset_explicit(void* dest, int c, size_t n);
}
}