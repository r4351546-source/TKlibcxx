#pragma once

#include "type_traits.h"

namespace std {

    template<typename T>
    constexpr remove_reference_t<T>&&
    move(T&& value) noexcept {
        return static_cast<
            remove_reference_t<T>&&
        >(value);
    }

    template<typename T>
    constexpr T&& forward(
        remove_reference_t<T>& value
    ) noexcept {
        return static_cast<T&&>(value);
    }

    template<typename T>
    constexpr void swap(T& a, T& b) {
        T temp = std::move(a);
        a = std::move(b);
        b = std::move(temp);
    }

}