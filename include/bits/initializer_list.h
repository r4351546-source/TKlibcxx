#pragma once

namespace std {

template<typename T>
class initializer_list {

public:
    using value_type = T;
    using reference = const T&;
    using const_reference = const T&;

    using size_type = __SIZE_TYPE__;

    using iterator = const T*;
    using const_iterator = const T*;

private:
    const T* elements;
    size_type count;

    constexpr initializer_list(
        const T* ptr,
        size_type size
    ) noexcept
        : elements(ptr), count(size) {}

public:

    constexpr initializer_list() noexcept
        : elements(nullptr), count(0) {}

    constexpr size_type size() const noexcept {
        return count;
    }

    constexpr const_iterator begin() const noexcept {
        return elements;
    }

    constexpr const_iterator end() const noexcept {
        return count == 0
            ? elements
            : elements + count;
    }
};

template<typename T>
constexpr const T* begin(
    initializer_list<T> list
) noexcept {
    return list.begin();
}

template<typename T>
constexpr const T* end(
    initializer_list<T> list
) noexcept {
    return list.end();
}

}