#pragma once

namespace std {

    template<typename T>
    struct numeric_limits {
        static constexpr bool is_specialized = false;

        static constexpr T min() noexcept {
            return T{};
        }

        static constexpr T max() noexcept {
            return T{};
        }

        static constexpr T lowest() noexcept {
            return T{};
        }
    };

    // Реалізація для цілих типів
    template<typename T, T Min, T Max>
    struct __integer_limits {

        static constexpr bool is_specialized = true;
        static constexpr bool is_integer = true;
        static constexpr bool is_signed = Min < 0;

        static constexpr T min() noexcept {
            return Min;
        }

        static constexpr T max() noexcept {
            return Max;
        }

        static constexpr T lowest() noexcept {
            return Min;
        }
    };

    template<>
    struct numeric_limits<signed char>
        : __integer_limits<signed char,
            -__SCHAR_MAX__ - 1, __SCHAR_MAX__> {};

    template<>
    struct numeric_limits<unsigned char>
        : __integer_limits<unsigned char,
            0, static_cast<unsigned char>(-1)> {};

    template<>
    struct numeric_limits<short>
        : __integer_limits<short,
            -__SHRT_MAX__ - 1, __SHRT_MAX__> {};

    template<>
    struct numeric_limits<unsigned short>
        : __integer_limits<unsigned short,
            0, static_cast<unsigned short>(-1)> {};

    template<>
    struct numeric_limits<int>
        : __integer_limits<int,
            -__INT_MAX__ - 1, __INT_MAX__> {};

    template<>
    struct numeric_limits<unsigned int>
        : __integer_limits<unsigned int, 0, ~0U> {};

    template<>
    struct numeric_limits<long>
        : __integer_limits<long,
            -__LONG_MAX__ - 1, __LONG_MAX__> {};

    template<>
    struct numeric_limits<unsigned long>
        : __integer_limits<unsigned long, 0, ~0UL> {};

    template<>
    struct numeric_limits<long long>
        : __integer_limits<long long,
            -__LONG_LONG_MAX__ - 1,
            __LONG_LONG_MAX__> {};

    template<>
    struct numeric_limits<unsigned long long>
        : __integer_limits<unsigned long long,
            0, ~0ULL> {};

    template<>
    struct numeric_limits<bool>
        : __integer_limits<bool, false, true> {};

}