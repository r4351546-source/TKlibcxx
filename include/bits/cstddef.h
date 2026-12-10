/*
 * 27th november 2026
 * include/bits/cstddef.h
 * realization of standard cstddef
 */

#pragma once


namespace std {

    using size_t = __SIZE_TYPE__;
    using ptrdiff_t = long;
    using nullptr_t = decltype(nullptr);

    enum class byte : unsigned char {};

    constexpr byte operator&(byte lhs, byte rhs) noexcept {
    return static_cast<byte>(
        static_cast<unsigned char>(lhs) &
        static_cast<unsigned char>(rhs)
    );

    }

    constexpr byte operator|(byte lhs, byte rhs) noexcept {
    return static_cast<byte>(
        static_cast<unsigned char>(lhs) |
        static_cast<unsigned char>(rhs)
    );

    }

    constexpr byte operator^(byte lhs, byte rhs) noexcept {
    return static_cast<byte>(
        static_cast<unsigned char>(lhs) ^
        static_cast<unsigned char>(rhs)
    );
    
    }

    constexpr byte operator~(byte value) noexcept {
    return static_cast<byte>(
        ~static_cast<unsigned char>(value)
    );

    }

    template<class IntegerType>

    constexpr IntegerType to_integer(byte value) noexcept {
    return static_cast<IntegerType>(
        static_cast<unsigned char>(value)
    );

    }

    struct alignas(16) max_align_t {
    long long __ll;
    long double __ld;
    };

    struct Data {
    char a;
    int b;
    double c;
    };
    
    #define offsetof(type, member) __builtin_offsetof(type, member)

};

