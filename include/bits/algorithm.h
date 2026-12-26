#pragma once

#include "utility.h"

namespace std {

    // Пошук елемента
    template<typename Iterator, typename T>
    constexpr Iterator find(
        Iterator first, Iterator last,
        const T& value
    ) {
        for (; first != last; ++first) {
            if (*first == value)
                return first;
        }

        return last;
    }

    // Пошук за умовою
    template<typename Iterator, typename Predicate>
    constexpr Iterator find_if(
        Iterator first, Iterator last,
        Predicate pred
    ) {
        for (; first != last; ++first) {
            if (pred(*first))
                return first;
        }

        return last;
    }

    // Підрахунок елементів
    template<typename Iterator, typename T>
    constexpr auto count(
        Iterator first, Iterator last,
        const T& value
    ) {
        __PTRDIFF_TYPE__ result = 0;

        for (; first != last; ++first) {
            if (*first == value)
                ++result;
        }

        return result;
    }

    // Розворот послідовності
    template<typename Iterator>
    constexpr void reverse(
        Iterator first, Iterator last
    ) {
        while (first != last) {
            --last;

            if (first == last)
                break;

            std::swap(*first, *last);
            ++first;
        }
    }

    // Максимальне значення
    template<typename T>
    constexpr const T& max(
        const T& a, const T& b
    ) {
        return a < b ? b : a;
    }

}