#include <functional>
#include <type_traits>
#include <utility>
#include <bios/ut.hpp>

using namespace bios::ut::literal;

namespace {

int twice(int x) { return x * 2; }

struct Counter {
    int value;
    int operator()(int x) { return value += x; }
    int read() const { return value; }
};

} // namespace

bios::ut::suite test_function{[] {
    "function_empty"_test = [] {
        std::function<int(int)> empty;
        std::function<int(int)> null(nullptr);
        bios::ut::expect(static_cast<int>(empty == nullptr) == 1_i);
        bios::ut::expect(static_cast<int>(nullptr == null) == 1_i);
        bios::ut::expect(static_cast<int>(empty.target<Counter>() == nullptr) == 1_i);
#if defined(RTTI_ENABLED)
        bios::ut::expect(static_cast<int>(empty.target_type() == typeid(void)) == 1_i);
#endif
    };

    "function_pointer"_test = [] {
        std::function f(&twice);
        static_assert(std::is_same_v<decltype(f)::result_type, int>);
        bios::ut::expect(static_cast<int>(f != nullptr) == 1_i);
        bios::ut::expect(static_cast<int>(nullptr != f) == 1_i);
        bios::ut::expect(f(6) == 12_i);
        const auto copy = f;
#if defined(RTTI_ENABLED)
        auto target = copy.target<decltype(&twice)>();
        bios::ut::expect(static_cast<int>(target && *target == &twice) == 1_i);
#endif
        bios::ut::expect(copy(4) == 8_i);
    };

    "function_copy_and_move"_test = [] {
        const std::function<int(int)> original = Counter{10};
        auto copy(original);
        bios::ut::expect(copy(1) == 11_i);
        bios::ut::expect(original(2) == 12_i);
        std::function<int(int)> other;
        bios::ut::expect(static_cast<int>(&(other = original) == &other) == 1_i);
        bios::ut::expect(other(5) == 17_i);
        auto moved(std::move(other));
        bios::ut::expect(moved(1) == 18_i);
        copy = std::move(moved);
        bios::ut::expect(copy(1) == 19_i);
        bios::ut::expect(static_cast<int>(&(copy = nullptr) == &copy) == 1_i);
        bios::ut::expect(static_cast<int>(static_cast<bool>(copy)) == 0_i);
    };

    "function_targets"_test = [] {
        std::function<int(int)> f = Counter{3};
        bios::ut::expect(static_cast<int>(f.target<int>() == nullptr) == 1_i);
#if defined(RTTI_ENABLED)
        bios::ut::expect(static_cast<int>(f.target_type() == typeid(Counter)) == 1_i);
        auto counter = f.target<Counter>();
        bios::ut::expect(static_cast<int>(counter != nullptr) == 1_i);
        if (counter) counter->value = 8;
        bios::ut::expect(f(1) == 9_i);
#endif
        Counter shared{10};
        f = std::ref(shared);
        auto copy = f;
        bios::ut::expect(f(2) == 12_i);
        bios::ut::expect(copy(3) == 15_i);
        bios::ut::expect(shared.value == 15_i);
    };

    "function_swap"_test = [] {
        std::function<int(int)> first(&twice);
        std::function<int(int)> second;
        second = [](int x) { return x + 1; };
        first.swap(second);
        bios::ut::expect(first(3) == 4_i);
        bios::ut::expect(second(3) == 6_i);
        swap(first, second);
        bios::ut::expect(first(5) == 10_i);
        bios::ut::expect(second(5) == 6_i);
    };

    "function_members"_test = [] {
        Counter c{7};
        std::function<int&(Counter&)> member = &Counter::value;
        std::function<int(const Counter&)> read = &Counter::read;
        member(c) = 11;
        bios::ut::expect(read(c) == 11_i);
    };
}};
