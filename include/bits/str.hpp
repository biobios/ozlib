#pragma once

#include <bits/namespace.hpp>

#include <bits/size_t.hpp>

namespace OZLIB_NAMESPACE {
namespace impl {
inline char* strcpy(char* dest, const char* src) {
    auto ret = dest;
    while((*dest = *src) != '\0') {
        ++dest;
        ++src;
    }
    return ret;
}

inline char* strncpy(char* dest, const char* src, size_t n) {
    auto ret = dest;
    for (size_t i = 0; i < n && (*dest = *src) != '\0'; ++i) {
        ++dest;
        ++src;
    }
    return ret;
}

inline int strcmp(const char* l, const char* r){
    while (*l != '\0' && *l == *r) {
        ++l;
        ++r;
    }
    auto ul = static_cast<unsigned char>(*l);
    auto ur = static_cast<unsigned char>(*r);
    return (ul > ur) - (ul < ur);
}

inline int strncmp(const char* l, const char* r, size_t n){
    if (n == 0)
        return 0;
    for (size_t i = 0; i < n && *l != '\0' && *l == *r; ++i) {
        ++l;
        ++r;
    }
    auto ul = static_cast<unsigned char>(*l);
    auto ur = static_cast<unsigned char>(*r);
    return (ul > ur) - (ul < ur);
}

inline int strlen(const char* s){
    auto start = s;
    while (*s != '\0') {
        ++s;
    }
    return s - start;
}
}
}