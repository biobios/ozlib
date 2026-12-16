#pragma once

#include <bits/namespace.hpp>

#include <bits/fundamental_traits.hpp>
#include <bits/same.hpp>

namespace OZLIB_NAMESPACE {
namespace impl {

enum float_round_style {
    round_indeterminate = -1,
    round_toward_zero,
    round_to_nearest,
    round_toward_infinity,
    round_toward_neg_infinity
};

enum float_denorm_style {
    denorm_indeterminate = -1,
    denorm_absent,
    denorm_present
};

template <typename T>
class numeric_limits {
public:
    static constexpr bool is_specialized = false;

    static constexpr T min() noexcept { return T(); }
    static constexpr T max() noexcept { return T(); }
    static constexpr T lowest() noexcept { return T(); }

    static constexpr int digits = 0;
    static constexpr int digits10 = 0;
    static constexpr int max_digits10 = 0;
    static constexpr bool is_signed = false;
    static constexpr bool is_integer = false;
    static constexpr bool is_exact = false;
    static constexpr int radix = 0;

    static constexpr T epsilon() noexcept { return T(); }
    static constexpr T round_error() noexcept { return T(); }

    static constexpr int min_exponent = 0;
    static constexpr int min_exponent10 = 0;
    static constexpr int max_exponent = 0;
    static constexpr int max_exponent10 = 0;

    static constexpr bool has_infinity = false;
    static constexpr bool has_quiet_NaN = false;
    static constexpr bool has_signaling_NaN = false;
    static constexpr float_denorm_style has_denorm = denorm_absent;
    static constexpr bool has_denorm_loss = false;

    static constexpr T infinity() noexcept { return T(); }
    static constexpr T quiet_NaN() noexcept { return T(); }
    static constexpr T signaling_NaN() noexcept { return T(); }
    static constexpr T denorm_min() noexcept { return T(); }

    static constexpr bool is_iec559 = false;
    static constexpr bool is_bounded = false;
    static constexpr bool is_modulo = false;
    static constexpr bool traps = false;
    static constexpr bool tinyness_before = false;
    static constexpr float_round_style round_style = round_toward_zero;
};

template <typename T>
    requires is_integral_v<T>
class numeric_limits<T> {
private:
    static constexpr bool signed_type = T(-1) < T(0);

public:
    static constexpr bool is_specialized = true;

    static constexpr int digits =
        same_as<T, bool> ? 1 : static_cast<int>(sizeof(T) * __CHAR_BIT__) -
                                   (signed_type ? 1 : 0);
    static constexpr int digits10 = digits * 301 / 1000;
    static constexpr int max_digits10 = 0;

    static constexpr T min() noexcept {
        if constexpr (same_as<T, bool> || !signed_type) {
            return T(0);
        } else {
            return static_cast<T>(-max() - T(1));
        }
    }

    static constexpr T max() noexcept {
        if constexpr (same_as<T, bool>) {
            return true;
        } else if constexpr (signed_type) {
            const T half = static_cast<T>(T(1) << (digits - 1));
            return static_cast<T>((half - T(1)) + half);
        } else {
            return T(-1);
        }
    }

    static constexpr T lowest() noexcept { return min(); }

    static constexpr bool is_signed = signed_type;
    static constexpr bool is_integer = true;
    static constexpr bool is_exact = true;
    static constexpr int radix = 2;

    static constexpr T epsilon() noexcept { return T(0); }
    static constexpr T round_error() noexcept { return T(0); }

    static constexpr int min_exponent = 0;
    static constexpr int min_exponent10 = 0;
    static constexpr int max_exponent = 0;
    static constexpr int max_exponent10 = 0;

    static constexpr bool has_infinity = false;
    static constexpr bool has_quiet_NaN = false;
    static constexpr bool has_signaling_NaN = false;
    static constexpr float_denorm_style has_denorm = denorm_absent;
    static constexpr bool has_denorm_loss = false;

    static constexpr T infinity() noexcept { return T(0); }
    static constexpr T quiet_NaN() noexcept { return T(0); }
    static constexpr T signaling_NaN() noexcept { return T(0); }
    static constexpr T denorm_min() noexcept { return T(0); }

    static constexpr bool is_iec559 = false;
    static constexpr bool is_bounded = true;
    static constexpr bool is_modulo = !signed_type && !same_as<T, bool>;
    static constexpr bool traps = true;
    static constexpr bool tinyness_before = false;
    static constexpr float_round_style round_style = round_toward_zero;
};

#if defined(__FLT_ROUNDS__)
#define OZLIB_NUMERIC_LIMITS_ROUNDS __FLT_ROUNDS__
#elif defined(__GCC_IEC_559) && __GCC_IEC_559 >= 2
#define OZLIB_NUMERIC_LIMITS_ROUNDS 1
#else
#define OZLIB_NUMERIC_LIMITS_ROUNDS -1
#endif

#if defined(__FLT_IS_IEC_60559__)
#define OZLIB_FLT_IS_IEC_60559 __FLT_IS_IEC_60559__
#elif defined(__clang__) && !defined(__FAST_MATH__) && __FLT_RADIX__ == 2 && \
    __FLT_MANT_DIG__ == 24 && __FLT_MIN_EXP__ == -125 &&                  \
    __FLT_MAX_EXP__ == 128 && __FLT_HAS_INFINITY__ &&                     \
    __FLT_HAS_QUIET_NAN__ && __FLT_HAS_DENORM__
#define OZLIB_FLT_IS_IEC_60559 1
#else
#define OZLIB_FLT_IS_IEC_60559 0
#endif

#if defined(__DBL_IS_IEC_60559__)
#define OZLIB_DBL_IS_IEC_60559 __DBL_IS_IEC_60559__
#elif defined(__clang__) && !defined(__FAST_MATH__) && __FLT_RADIX__ == 2 && \
    __DBL_MANT_DIG__ == 53 && __DBL_MIN_EXP__ == -1021 &&                  \
    __DBL_MAX_EXP__ == 1024 && __DBL_HAS_INFINITY__ &&                     \
    __DBL_HAS_QUIET_NAN__ && __DBL_HAS_DENORM__
#define OZLIB_DBL_IS_IEC_60559 1
#else
#define OZLIB_DBL_IS_IEC_60559 0
#endif

#if defined(__LDBL_IS_IEC_60559__)
#define OZLIB_LDBL_IS_IEC_60559 __LDBL_IS_IEC_60559__
#elif defined(__clang__) && !defined(__FAST_MATH__) && __FLT_RADIX__ == 2 && \
    (__LDBL_MANT_DIG__ == 53 || __LDBL_MANT_DIG__ == 64 ||                 \
     __LDBL_MANT_DIG__ == 113) &&                                          \
    __LDBL_MIN_EXP__ == -1021 && __LDBL_MAX_EXP__ == 1024 &&               \
    __LDBL_HAS_INFINITY__ && __LDBL_HAS_QUIET_NAN__ &&                     \
    __LDBL_HAS_DENORM__
#define OZLIB_LDBL_IS_IEC_60559 1
#elif defined(__clang__) && !defined(__FAST_MATH__) && __FLT_RADIX__ == 2 && \
    (__LDBL_MANT_DIG__ == 64 || __LDBL_MANT_DIG__ == 113) &&               \
    __LDBL_MIN_EXP__ == -16381 && __LDBL_MAX_EXP__ == 16384 &&             \
    __LDBL_HAS_INFINITY__ && __LDBL_HAS_QUIET_NAN__ &&                     \
    __LDBL_HAS_DENORM__
#define OZLIB_LDBL_IS_IEC_60559 1
#else
#define OZLIB_LDBL_IS_IEC_60559 0
#endif

#define OZLIB_DEFINE_FLOAT_NUMERIC_LIMITS(                                       \
    Type, Min, Max, Epsilon, TrueMin, Digits, Digits10, MaxDigits10, MinExp,     \
    MinExp10, MaxExp, MaxExp10, HasInfinity, HasQuietNaN, HasDenorm,             \
    IsIEC559, Huge, QuietNaN, SignalingNaN, Rounds)                            \
    template <>                                                                 \
    class numeric_limits<Type> {                                                \
    public:                                                                     \
        static constexpr bool is_specialized = true;                            \
        static constexpr Type min() noexcept { return Min; }                   \
        static constexpr Type max() noexcept { return Max; }                   \
        static constexpr Type lowest() noexcept { return -Max; }               \
        static constexpr int digits = Digits;                                   \
        static constexpr int digits10 = Digits10;                              \
        static constexpr int max_digits10 = MaxDigits10;                       \
        static constexpr bool is_signed = true;                                \
        static constexpr bool is_integer = false;                              \
        static constexpr bool is_exact = false;                                \
        static constexpr int radix = __FLT_RADIX__;                            \
        static constexpr Type epsilon() noexcept { return Epsilon; }           \
        static constexpr Type round_error() noexcept {                          \
            return static_cast<Type>(0.5);                                      \
        }                                                                       \
        static constexpr int min_exponent = MinExp;                             \
        static constexpr int min_exponent10 = MinExp10;                        \
        static constexpr int max_exponent = MaxExp;                             \
        static constexpr int max_exponent10 = MaxExp10;                        \
        static constexpr bool has_infinity = HasInfinity;                      \
        static constexpr bool has_quiet_NaN = HasQuietNaN;                     \
        static constexpr bool has_signaling_NaN = IsIEC559;                    \
        static constexpr float_denorm_style has_denorm =                       \
            HasDenorm ? denorm_present : denorm_absent;                        \
        static constexpr bool has_denorm_loss = false;                         \
        static constexpr Type infinity() noexcept {                            \
            return HasInfinity ? Huge : static_cast<Type>(0);                  \
        }                                                                       \
        static constexpr Type quiet_NaN() noexcept {                           \
            return HasQuietNaN ? QuietNaN : static_cast<Type>(0);              \
        }                                                                       \
        static constexpr Type signaling_NaN() noexcept {                       \
            return IsIEC559 ? SignalingNaN : static_cast<Type>(0);             \
        }                                                                       \
        static constexpr Type denorm_min() noexcept {                          \
            return HasDenorm ? TrueMin : static_cast<Type>(0);                 \
        }                                                                       \
        static constexpr bool is_iec559 = IsIEC559;                            \
        static constexpr bool is_bounded = true;                               \
        static constexpr bool is_modulo = false;                               \
        static constexpr bool traps = false;                                   \
        static constexpr bool tinyness_before = false;                         \
        static constexpr float_round_style round_style =                      \
            (Rounds == 0) ? round_toward_zero                                  \
                          : ((Rounds == 1) ? round_to_nearest                  \
                                           : ((Rounds == 2)                    \
                                                  ? round_toward_infinity      \
                                                  : ((Rounds == 3)              \
                                                         ? round_toward_neg_infinity \
                                                         : round_indeterminate))); \
    }

OZLIB_DEFINE_FLOAT_NUMERIC_LIMITS(
    float, __FLT_MIN__, __FLT_MAX__, __FLT_EPSILON__, __FLT_DENORM_MIN__,
    __FLT_MANT_DIG__, __FLT_DIG__, __FLT_DECIMAL_DIG__, __FLT_MIN_EXP__,
    __FLT_MIN_10_EXP__, __FLT_MAX_EXP__, __FLT_MAX_10_EXP__, __FLT_HAS_INFINITY__,
    __FLT_HAS_QUIET_NAN__, __FLT_HAS_DENORM__, OZLIB_FLT_IS_IEC_60559,
    __builtin_huge_valf(), __builtin_nanf(""), __builtin_nansf(""),
    OZLIB_NUMERIC_LIMITS_ROUNDS);
OZLIB_DEFINE_FLOAT_NUMERIC_LIMITS(
    double, __DBL_MIN__, __DBL_MAX__, __DBL_EPSILON__, __DBL_DENORM_MIN__,
    __DBL_MANT_DIG__, __DBL_DIG__, __DBL_DECIMAL_DIG__, __DBL_MIN_EXP__,
    __DBL_MIN_10_EXP__, __DBL_MAX_EXP__, __DBL_MAX_10_EXP__, __DBL_HAS_INFINITY__,
    __DBL_HAS_QUIET_NAN__, __DBL_HAS_DENORM__, OZLIB_DBL_IS_IEC_60559,
    __builtin_huge_val(), __builtin_nan(""), __builtin_nans(""),
    OZLIB_NUMERIC_LIMITS_ROUNDS);
OZLIB_DEFINE_FLOAT_NUMERIC_LIMITS(
    long double, __LDBL_MIN__, __LDBL_MAX__, __LDBL_EPSILON__,
    __LDBL_DENORM_MIN__, __LDBL_MANT_DIG__, __LDBL_DIG__,
    __LDBL_DECIMAL_DIG__, __LDBL_MIN_EXP__, __LDBL_MIN_10_EXP__,
    __LDBL_MAX_EXP__, __LDBL_MAX_10_EXP__, __LDBL_HAS_INFINITY__,
    __LDBL_HAS_QUIET_NAN__, __LDBL_HAS_DENORM__, OZLIB_LDBL_IS_IEC_60559,
    __builtin_huge_vall(),
    __builtin_nanl(""), __builtin_nansl(""), OZLIB_NUMERIC_LIMITS_ROUNDS);

#undef OZLIB_DEFINE_FLOAT_NUMERIC_LIMITS
#undef OZLIB_NUMERIC_LIMITS_ROUNDS
#undef OZLIB_FLT_IS_IEC_60559
#undef OZLIB_DBL_IS_IEC_60559
#undef OZLIB_LDBL_IS_IEC_60559

template <typename T>
class numeric_limits<const T> : public numeric_limits<T> {};

template <typename T>
class numeric_limits<volatile T> : public numeric_limits<T> {};

template <typename T>
class numeric_limits<const volatile T> : public numeric_limits<T> {};

}  // namespace impl
}  // namespace OZLIB_NAMESPACE
