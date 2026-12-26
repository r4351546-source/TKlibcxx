#pragma once

#include "char_traits.hxx"
#include "../../include/stdexcept"

namespace std {

template<
    typename CharT,
    typename Traits = char_traits<CharT>
>
class basic_string {

public:
    using size_type = __SIZE_TYPE__;
    using value_type = CharT;
    using traits_type = Traits;
    using iterator = CharT*;
    using const_iterator = const CharT*;

    static constexpr size_type npos = size_type(-1);

private:
    CharT* buffer = nullptr;

    size_type size_ = 0;
    size_type capacity_ = 0;

    CharT empty_buffer[1]{};

    static constexpr size_type max_capacity =
        npos / sizeof(CharT) - 1;

public:

    // Constructors

    basic_string() noexcept = default;

    basic_string(const CharT* str)
        : basic_string(str, Traits::length(str)) {}

    basic_string(const CharT* str, size_type count) {
        append(str, count);
    }

    basic_string(const basic_string& other)
        : basic_string(other.data(), other.size()) {}

    basic_string(basic_string&& other) noexcept
        : buffer(other.buffer),
          size_(other.size_),
          capacity_(other.capacity_) {

        other.buffer = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    ~basic_string() {
        delete[] buffer;
    }

    // Assignment

    basic_string& operator=(basic_string&& other) noexcept {
        if (this != &other) {
            delete[] buffer;

            buffer = other.buffer;
            size_ = other.size_;
            capacity_ = other.capacity_;

            other.buffer = nullptr;
            other.size_ = 0;
            other.capacity_ = 0;
        }

        return *this;
    }

    basic_string& operator=(const basic_string& other) {
        if (this != &other) {
            *this = basic_string(other);
        }

        return *this;
    }

    basic_string& operator=(const CharT* str) {
        return *this = basic_string(str);
    }

    // Capacity

    size_type size() const noexcept {
        return size_;
    }

    size_type length() const noexcept {
        return size_;
    }

    size_type capacity() const noexcept {
        return capacity_;
    }

    size_type max_size() const noexcept {
        return max_capacity;
    }

    bool empty() const noexcept {
        return size_ == 0;
    }

    // Data access

    CharT* data() noexcept {
        return buffer ? buffer : empty_buffer;
    }

    const CharT* data() const noexcept {
        return buffer ? buffer : empty_buffer;
    }

    const CharT* c_str() const noexcept {
        return data();
    }

    CharT& operator[](size_type index) {
        return data()[index];
    }

    const CharT& operator[](size_type index) const {
        return data()[index];
    }

    CharT& at(size_type index) {
        if (index >= size_)
            throw out_of_range("string::at");

        return data()[index];
    }

    const CharT& at(size_type index) const {
        if (index >= size_)
            throw out_of_range("string::at");

        return data()[index];
    }

    CharT& front() noexcept {
        return data()[0];
    }

    const CharT& front() const noexcept {
        return data()[0];
    }

    CharT& back() noexcept {
        return data()[size_ - 1];
    }

    const CharT& back() const noexcept {
        return data()[size_ - 1];
    }

    // Memory management

    void reserve(size_type count) {
        if (count <= capacity_)
            return;

        if (count > max_capacity)
            throw length_error("string capacity overflow");

        CharT* new_buffer = new CharT[count + 1];

        for (size_type i = 0; i <= size_; ++i)
            new_buffer[i] = data()[i];

        delete[] buffer;

        buffer = new_buffer;
        capacity_ = count;
    }

    void clear() noexcept {
        size_ = 0;
        data()[0] = CharT{};
    }

    // Append

    basic_string& append(
        const CharT* str,
        size_type count
    ) {
        if (count == 0)
            return *this;

        if (count > max_capacity - size_)
            throw length_error("string overflow");

        size_type required = size_ + count;

        if (required > capacity_) {
            size_type next_capacity = required;

            if (capacity_ <= max_capacity / 2 &&
                capacity_ * 2 > required) {
                next_capacity = capacity_ * 2;
            }

            CharT* new_buffer =
                new CharT[next_capacity + 1];

            for (size_type i = 0; i < size_; ++i)
                new_buffer[i] = data()[i];

            for (size_type i = 0; i < count; ++i)
                new_buffer[size_ + i] = str[i];

            delete[] buffer;

            buffer = new_buffer;
            capacity_ = next_capacity;
        } else {
            for (size_type i = 0; i < count; ++i)
                buffer[size_ + i] = str[i];
        }

        size_ = required;
        buffer[size_] = CharT{};

        return *this;
    }

    basic_string& append(const CharT* str) {
        return append(str, Traits::length(str));
    }

    basic_string& append(const basic_string& str) {
        return append(str.data(), str.size());
    }

    void push_back(CharT ch) {
        append(&ch, 1);
    }

    void pop_back() noexcept {
        if (size_ > 0) {
            --size_;
            data()[size_] = CharT{};
        }
    }

    // Concatenation

    basic_string& operator+=(CharT ch) {
        push_back(ch);
        return *this;
    }

    basic_string& operator+=(const CharT* str) {
        return append(str);
    }

    basic_string& operator+=(const basic_string& str) {
        return append(str);
    }

    friend basic_string operator+(
        basic_string a,
        const basic_string& b
    ) {
        a += b;
        return a;
    }

    friend basic_string operator+(
        basic_string a,
        CharT ch
    ) {
        a += ch;
        return a;
    }

    friend basic_string operator+(
        CharT ch,
        const basic_string& str
    ) {
        basic_string result;

        result += ch;
        result += str;

        return result;
    }

    // Substring

    basic_string substr(
        size_type pos = 0,
        size_type count = npos
    ) const {
        if (pos > size_)
            throw out_of_range("string::substr");

        if (count > size_ - pos)
            count = size_ - pos;

        return basic_string(data() + pos, count);
    }

    // Comparison

    int compare(const basic_string& other) const {
        size_type count =
            size_ < other.size_ ? size_ : other.size_;

        for (size_type i = 0; i < count; ++i) {
            if (Traits::lt(data()[i], other[i]))
                return -1;

            if (Traits::lt(other[i], data()[i]))
                return 1;
        }

        if (size_ < other.size_)
            return -1;

        if (size_ > other.size_)
            return 1;

        return 0;
    }

    friend bool operator==(
        const basic_string& a,
        const basic_string& b
    ) {
        return a.compare(b) == 0;
    }

    friend bool operator!=(
        const basic_string& a,
        const basic_string& b
    ) {
        return !(a == b);
    }

    friend bool operator<(
        const basic_string& a,
        const basic_string& b
    ) {
        return a.compare(b) < 0;
    }

    friend bool operator>(
        const basic_string& a,
        const basic_string& b
    ) {
        return b < a;
    }

    friend bool operator<=(
        const basic_string& a,
        const basic_string& b
    ) {
        return !(b < a);
    }

    friend bool operator>=(
        const basic_string& a,
        const basic_string& b
    ) {
        return !(a < b);
    }

    // Search

    size_type find(
        CharT ch,
        size_type pos = 0
    ) const noexcept {
        for (size_type i = pos; i < size_; ++i) {
            if (Traits::eq(data()[i], ch))
                return i;
        }

        return npos;
    }

    size_type find(
        const basic_string& str,
        size_type pos = 0
    ) const noexcept {
        if (pos > size_)
            return npos;

        if (str.size_ > size_ - pos)
            return npos;

        for (size_type i = pos;
             i <= size_ - str.size_;
             ++i) {

            size_type j = 0;

            while (j < str.size_ &&
                   Traits::eq(data()[i + j], str[j])) {
                ++j;
            }

            if (j == str.size_)
                return i;
        }

        return npos;
    }

    // Iterators

    iterator begin() noexcept {
        return data();
    }

    iterator end() noexcept {
        return data() + size_;
    }

    const_iterator begin() const noexcept {
        return data();
    }

    const_iterator end() const noexcept {
        return data() + size_;
    }

    const_iterator cbegin() const noexcept {
        return data();
    }

    const_iterator cend() const noexcept {
        return data() + size_;
    }
};

// String alias

using string = basic_string<char>;

// Integer conversion

inline string __unsigned_to_string(
    unsigned long long value
) {
    char buffer[sizeof(value) * 8 + 1];

    __SIZE_TYPE__ index = sizeof(buffer);

    do {
        buffer[--index] =
            static_cast<char>('0' + value % 10);

        value /= 10;

    } while (value != 0);

    return string(
        buffer + index,
        sizeof(buffer) - index
    );
}

inline string to_string(long long value) {
    if (value < 0) {
        return "-" + __unsigned_to_string(
            0ULL - static_cast<unsigned long long>(value)
        );
    }

    return __unsigned_to_string(value);
}

inline string to_string(unsigned long long value) {
    return __unsigned_to_string(value);
}

inline string to_string(int value) {
    return to_string(static_cast<long long>(value));
}

inline string to_string(unsigned int value) {
    return to_string(
        static_cast<unsigned long long>(value)
    );
}

inline string to_string(long value) {
    return to_string(static_cast<long long>(value));
}

inline string to_string(unsigned long value) {
    return to_string(
        static_cast<unsigned long long>(value)
    );
}

} // namespace std