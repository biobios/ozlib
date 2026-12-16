#include <limits>
#include <bios/ut.hpp>

using namespace bios::ut::literal;

bios::ut::suite test_numeric_limits{[]() {
    "integral_limits"_test = [] {
        static_assert(std::numeric_limits<bool>::is_specialized);
        static_assert(std::numeric_limits<bool>::min() == false);
        static_assert(std::numeric_limits<bool>::max() == true);
        static_assert(std::numeric_limits<unsigned int>::min() == 0);
        static_assert(std::numeric_limits<unsigned int>::max() ==
                      ~0u);
        static_assert(std::numeric_limits<int>::min() ==
                      (-std::numeric_limits<int>::max() - 1));
        static_assert(std::numeric_limits<int>::lowest() ==
                      std::numeric_limits<int>::min());
        static_assert(std::numeric_limits<int>::is_signed);
        static_assert(std::numeric_limits<unsigned int>::is_modulo);
        static_assert(!std::numeric_limits<bool>::is_modulo);
    };

    "floating_limits"_test = [] {
        static_assert(std::numeric_limits<float>::is_specialized);
        static_assert(std::numeric_limits<float>::is_signed);
        static_assert(!std::numeric_limits<float>::is_integer);
        static_assert(std::numeric_limits<float>::min() > 0.0f);
        static_assert(std::numeric_limits<float>::max() >
                      std::numeric_limits<float>::min());
        static_assert(std::numeric_limits<float>::lowest() ==
                      -std::numeric_limits<float>::max());
        static_assert(std::numeric_limits<double>::epsilon() > 0.0);
        static_assert(std::numeric_limits<double>::has_infinity);
        static_assert(std::numeric_limits<double>::has_quiet_NaN);
    };

    "cv_and_unspecialized_limits"_test = [] {
        static_assert(std::numeric_limits<const int>::min() ==
                      std::numeric_limits<int>::min());
        static_assert(std::numeric_limits<volatile double>::is_specialized);
        static_assert(!std::numeric_limits<void>::is_specialized);
        static_assert(!std::numeric_limits<int*>::is_specialized);
    };
}};
