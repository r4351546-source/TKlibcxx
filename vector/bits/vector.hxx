#pragma once

#include "../../include/memory"
#include "../../include/utility"
#include "../../include/stdexcept"
#include "../../include/initializer_list"

namespace std {

template<typename Iterator>
class __vector_reverse_iterator {

private:
    Iterator current;

public:
    constexpr __vector_reverse_iterator() noexcept
        : current() {}

    explicit constexpr __vector_reverse_iterator(
        Iterator value
    ) noexcept : current(value) {}

    constexpr Iterator base() const noexcept {
        return current;
    }

    constexpr decltype(auto) operator*() const {
        Iterator temp = current;

        --temp;

        return *temp;
    }

    constexpr Iterator operator->() const {
        Iterator temp = current;

        --temp;

        return temp;
    }

    constexpr __vector_reverse_iterator&
    operator++() {
        --current;

        return *this;
    }

    constexpr __vector_reverse_iterator
    operator++(int) {
        auto temp = *this;

        --current;

        return temp;
    }

    constexpr __vector_reverse_iterator&
    operator--() {
        ++current;

        return *this;
    }

    constexpr bool operator==(
        const __vector_reverse_iterator& other
    ) const noexcept {
        return current == other.current;
    }

    constexpr bool operator!=(
        const __vector_reverse_iterator& other
    ) const noexcept {
        return current != other.current;
    }
};


// Vector

template<typename T>
class vector {

public:

    using value_type = T;

    using size_type = __SIZE_TYPE__;
    using difference_type = __PTRDIFF_TYPE__;

    using reference = T&;
    using const_reference = const T&;

    using pointer = T*;
    using const_pointer = const T*;

    using iterator = T*;
    using const_iterator = const T*;

    using reverse_iterator =
        __vector_reverse_iterator<iterator>;

    using const_reverse_iterator =
        __vector_reverse_iterator<const_iterator>;

private:

    allocator<T> alloc;

    pointer buffer = nullptr;

    size_type size_ = 0;
    size_type capacity_ = 0;

    static constexpr size_type max_capacity =
        size_type(-1) / sizeof(T);

    // Destruction

    static void destroy_elements(
        pointer ptr,
        size_type count
    ) noexcept {
        while (count > 0) {
            --count;

            ptr[count].~T();
        }
    }

    // Relocation

    static void relocate(
        pointer destination,
        reference value
    ) {
        if constexpr (
            requires(T& object) {
                { T(std::move(object)) } noexcept;
            }
        ) {
            ::new (static_cast<void*>(destination))
                T(std::move(value));

        } else if constexpr (
            requires(const T& object) {
                T(object);
            }
        ) {
            ::new (static_cast<void*>(destination))
                T(static_cast<const T&>(value));

        } else {
            ::new (static_cast<void*>(destination))
                T(std::move(value));
        }
    }

    // Capacity calculation

    size_type next_capacity(
        size_type required
    ) const {
        if (required > max_capacity)
            throw length_error("vector capacity overflow");

        size_type result = required;

        if (capacity_ <= max_capacity / 2 &&
            capacity_ * 2 > result) {

            result = capacity_ * 2;
        }

        return result;
    }

    // Release memory

    void release() noexcept {
        destroy_elements(buffer, size_);

        if (buffer)
            alloc.deallocate(buffer, capacity_);

        buffer = nullptr;
        size_ = 0;
        capacity_ = 0;
    }

public:

    static_assert(
        alignof(T) <= __STDCPP_DEFAULT_NEW_ALIGNMENT__,
        "Over-aligned vector elements are not supported"
    );

    // Constructors

    vector() noexcept = default;

    explicit vector(size_type count) {
        try {
            reserve(count);

            while (size_ < count)
                emplace_back();

        } catch (...) {
            release();

            throw;
        }
    }

    vector(
        size_type count,
        const T& value
    ) {
        try {
            reserve(count);

            while (size_ < count)
                emplace_back(value);

        } catch (...) {
            release();

            throw;
        }
    }

    vector(initializer_list<T> values) {
        try {
            reserve(values.size());

            for (const T& value : values)
                emplace_back(value);

        } catch (...) {
            release();

            throw;
        }
    }

    // Copy constructor

    vector(const vector& other) {
        try {
            reserve(other.size_);

            for (const T& value : other)
                emplace_back(value);

        } catch (...) {
            release();

            throw;
        }
    }

    // Move constructor

    vector(vector&& other) noexcept
        : buffer(other.buffer),
          size_(other.size_),
          capacity_(other.capacity_) {

        other.buffer = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    // Destructor

    ~vector() {
        release();
    }

    // Assignment

    vector& operator=(const vector& other) {
        if (this != &other) {
            vector temporary(other);

            swap(temporary);
        }

        return *this;
    }

    vector& operator=(vector&& other) noexcept {
        if (this != &other) {
            release();

            buffer = other.buffer;
            size_ = other.size_;
            capacity_ = other.capacity_;

            other.buffer = nullptr;
            other.size_ = 0;
            other.capacity_ = 0;
        }

        return *this;
    }

    vector& operator=(
        initializer_list<T> values
    ) {
        vector temporary(values);

        swap(temporary);

        return *this;
    }

    // Capacity

    bool empty() const noexcept {
        return size_ == 0;
    }

    size_type size() const noexcept {
        return size_;
    }

    size_type capacity() const noexcept {
        return capacity_;
    }

    size_type max_size() const noexcept {
        return max_capacity;
    }

    // Reserve

    void reserve(size_type requested) {
        if (requested <= capacity_)
            return;

        if (requested > max_capacity)
            throw length_error("vector::reserve");

        pointer replacement = alloc.allocate(requested);

        size_type constructed = 0;

        try {
            for (; constructed < size_; ++constructed) {
                relocate(
                    replacement + constructed,
                    buffer[constructed]
                );
            }

        } catch (...) {
            destroy_elements(replacement, constructed);

            alloc.deallocate(
                replacement,
                requested
            );

            throw;
        }

        destroy_elements(buffer, size_);

        if (buffer)
            alloc.deallocate(buffer, capacity_);

        buffer = replacement;
        capacity_ = requested;
    }

    // Element access

    pointer data() noexcept {
        return buffer;
    }

    const_pointer data() const noexcept {
        return buffer;
    }

    reference operator[](size_type index) noexcept {
        return buffer[index];
    }

    const_reference operator[](
        size_type index
    ) const noexcept {
        return buffer[index];
    }

    reference at(size_type index) {
        if (index >= size_)
            throw out_of_range("vector::at");

        return buffer[index];
    }

    const_reference at(size_type index) const {
        if (index >= size_)
            throw out_of_range("vector::at");

        return buffer[index];
    }

    reference front() noexcept {
        return buffer[0];
    }

    const_reference front() const noexcept {
        return buffer[0];
    }

    reference back() noexcept {
        return buffer[size_ - 1];
    }

    const_reference back() const noexcept {
        return buffer[size_ - 1];
    }

    // Emplace

    template<typename... Args>
    reference emplace_back(Args&&... args) {

        if (size_ < capacity_) {
            ::new (static_cast<void*>(buffer + size_))
                T(std::forward<Args>(args)...);

            ++size_;

            return back();
        }

        if (size_ == max_capacity)
            throw length_error("vector is too large");

        size_type new_capacity =
            next_capacity(size_ + 1);

        pointer replacement =
            alloc.allocate(new_capacity);

        size_type constructed = 0;

        bool last_constructed = false;

        try {

            // Construct the new element first,
            // because args may refer to our buffer.

            ::new (
                static_cast<void*>(replacement + size_)
            ) T(std::forward<Args>(args)...);

            last_constructed = true;

            for (; constructed < size_; ++constructed) {
                relocate(
                    replacement + constructed,
                    buffer[constructed]
                );
            }

        } catch (...) {
            destroy_elements(
                replacement,
                constructed
            );

            if (last_constructed)
                replacement[size_].~T();

            alloc.deallocate(
                replacement,
                new_capacity
            );

            throw;
        }

        destroy_elements(buffer, size_);

        if (buffer)
            alloc.deallocate(buffer, capacity_);

        buffer = replacement;
        capacity_ = new_capacity;

        ++size_;

        return back();
    }

    // Push and pop

    void push_back(const T& value) {
        emplace_back(value);
    }

    void push_back(T&& value) {
        emplace_back(std::move(value));
    }

    void pop_back() noexcept {
        if (size_ == 0)
            return;

        --size_;

        buffer[size_].~T();
    }

    // Clear

    void clear() noexcept {
        destroy_elements(buffer, size_);

        size_ = 0;
    }

    // Resize

    void resize(size_type count) {
        if (count < size_) {
            while (size_ > count)
                pop_back();

            return;
        }

        reserve(count);

        while (size_ < count)
            emplace_back();
    }

    // Swap

    void swap(vector& other) noexcept {
        std::swap(buffer, other.buffer);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }

    // Iterators

    iterator begin() noexcept {
        return buffer;
    }

    iterator end() noexcept {
        return size_ == 0
            ? buffer
            : buffer + size_;
    }

    const_iterator begin() const noexcept {
        return buffer;
    }

    const_iterator end() const noexcept {
        return size_ == 0
            ? buffer
            : buffer + size_;
    }

    const_iterator cbegin() const noexcept {
        return begin();
    }

    const_iterator cend() const noexcept {
        return end();
    }

    // Reverse iterators

    reverse_iterator rbegin() noexcept {
        return reverse_iterator(end());
    }

    reverse_iterator rend() noexcept {
        return reverse_iterator(begin());
    }

    const_reverse_iterator rbegin() const noexcept {
        return const_reverse_iterator(end());
    }

    const_reverse_iterator rend() const noexcept {
        return const_reverse_iterator(begin());
    }

    const_reverse_iterator crbegin() const noexcept {
        return const_reverse_iterator(end());
    }

    const_reverse_iterator crend() const noexcept {
        return const_reverse_iterator(begin());
    }

    // Comparison

    friend bool operator==(
        const vector& a,
        const vector& b
    ) {
        if (a.size_ != b.size_)
            return false;

        for (size_type i = 0; i < a.size_; ++i) {
            if (!(a[i] == b[i]))
                return false;
        }

        return true;
    }

    friend bool operator!=(
        const vector& a,
        const vector& b
    ) {
        return !(a == b);
    }
};

} // namespace std