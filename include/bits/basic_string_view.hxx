#pragma once

#include "char_traits.hxx"
#include "../../include/stdexcept"

namespace std {

template<typename CharT, typename Traits>
class basic_string;

template<
    typename CharT,
    typename Traits = char_traits<CharT>
>
class basic_string_view {

public:
    using traits_type = Traits;
    using value_type = CharT;

    using size_type = __SIZE_TYPE__;
    using difference_type = __PTRDIFF_TYPE__;

    using pointer = const CharT*;
    using const_pointer = const CharT*;

    using reference = const CharT&;
    using const_reference = const CharT&;

    using iterator = const CharT*;
    using const_iterator = const CharT*;

    static constexpr size_type npos = size_type(-1);

private:
    const CharT* buffer = nullptr;
    size_type size_ = 0;

public:

    // Constructors

    constexpr basic_string_view() noexcept = default;

    constexpr basic_string_view(
        const CharT* str,
        size_type count
    ) noexcept : buffer(str), size_(count) {}

    constexpr basic_string_view(const CharT* str)
        : buffer(str),
          size_(Traits::length(str)) {}

    constexpr basic_string_view(
        const basic_string<CharT, Traits>& str
    ) noexcept
        : buffer(str.data()),
          size_(str.size()) {}

    constexpr basic_string_view(
        const basic_string_view&
    ) noexcept = default;

    constexpr basic_string_view& operator=(
        const basic_string_view&
    ) noexcept = default;

    // Capacity

    constexpr size_type size() const noexcept {
        return size_;
    }

    constexpr size_type length() const noexcept {
        return size_;
    }

    constexpr size_type max_size() const noexcept {
        return npos / sizeof(CharT);
    }

    constexpr bool empty() const noexcept {
        return size_ == 0;
    }

    // Data access

    constexpr const CharT* data() const noexcept {
        return buffer;
    }

    constexpr const CharT& operator[](
        size_type index
    ) const noexcept {
        return buffer[index];
    }

    constexpr const CharT& at(
        size_type index
    ) const {
        if (index >= size_)
            throw out_of_range("string_view::at");

        return buffer[index];
    }

    constexpr const CharT& front() const noexcept {
        return buffer[0];
    }

    constexpr const CharT& back() const noexcept {
        return buffer[size_ - 1];
    }

    // Iterators

    constexpr const_iterator begin() const noexcept {
        return buffer;
    }

    constexpr const_iterator end() const noexcept {
        return size_ == 0 ? buffer : buffer + size_;
    }

    constexpr const_iterator cbegin() const noexcept {
        return begin();
    }

    constexpr const_iterator cend() const noexcept {
        return end();
    }

    // Modifiers

    constexpr void remove_prefix(
        size_type count
    ) noexcept {
        if (count != 0)
            buffer += count;

        size_ -= count;
    }

    constexpr void remove_suffix(
        size_type count
    ) noexcept {
        size_ -= count;
    }

    constexpr void swap(
        basic_string_view& other
    ) noexcept {
        const CharT* temp_buffer = buffer;
        size_type temp_size = size_;

        buffer = other.buffer;
        size_ = other.size_;

        other.buffer = temp_buffer;
        other.size_ = temp_size;
    }

    // Substring

    constexpr basic_string_view substr(
        size_type pos = 0,
        size_type count = npos
    ) const {
        if (pos > size_)
            throw out_of_range("string_view::substr");

        if (count > size_ - pos)
            count = size_ - pos;

        return basic_string_view(
            pos == 0 ? buffer : buffer + pos,
            count
        );
    }

    // Copy

    constexpr size_type copy(
        CharT* destination,
        size_type count,
        size_type pos = 0
    ) const {
        if (pos > size_)
            throw out_of_range("string_view::copy");

        if (count > size_ - pos)
            count = size_ - pos;

        for (size_type i = 0; i < count; ++i)
            destination[i] = buffer[pos + i];

        return count;
    }

    // Comparison

    constexpr int compare(
        basic_string_view other
    ) const noexcept {
        size_type count =
            size_ < other.size_ ? size_ : other.size_;

        for (size_type i = 0; i < count; ++i) {
            if (Traits::lt(buffer[i], other[i]))
                return -1;

            if (Traits::lt(other[i], buffer[i]))
                return 1;
        }

        if (size_ < other.size_)
            return -1;

        if (size_ > other.size_)
            return 1;

        return 0;
    }

    friend constexpr bool operator==(
        basic_string_view a,
        basic_string_view b
    ) noexcept {
        return a.compare(b) == 0;
    }

    friend constexpr bool operator!=(
        basic_string_view a,
        basic_string_view b
    ) noexcept {
        return !(a == b);
    }

    friend constexpr bool operator<(
        basic_string_view a,
        basic_string_view b
    ) noexcept {
        return a.compare(b) < 0;
    }

    friend constexpr bool operator>(
        basic_string_view a,
        basic_string_view b
    ) noexcept {
        return b < a;
    }

    friend constexpr bool operator<=(
        basic_string_view a,
        basic_string_view b
    ) noexcept {
        return !(b < a);
    }

    friend constexpr bool operator>=(
        basic_string_view a,
        basic_string_view b
    ) noexcept {
        return !(a < b);
    }

    // Search

    constexpr size_type find(
        CharT ch,
        size_type pos = 0
    ) const noexcept {
        for (size_type i = pos; i < size_; ++i) {
            if (Traits::eq(buffer[i], ch))
                return i;
        }

        return npos;
    }

    constexpr size_type find(
        basic_string_view str,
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
                   Traits::eq(buffer[i + j], str[j])) {
                ++j;
            }

            if (j == str.size_)
                return i;
        }

        return npos;
    }

    constexpr size_type rfind(
        CharT ch,
        size_type pos = npos
    ) const noexcept {
        if (empty())
            return npos;

        if (pos >= size_)
            pos = size_ - 1;

        while (true) {
            if (Traits::eq(buffer[pos], ch))
                return pos;

            if (pos == 0)
                break;

            --pos;
        }

        return npos;
    }

    constexpr size_type rfind(
        basic_string_view str,
        size_type pos = npos
    ) const noexcept {
        if (str.size_ > size_)
            return npos;

        size_type index = size_ - str.size_;

        if (pos < index)
            index = pos;

        while (true) {
            size_type j = 0;

            while (j < str.size_ &&
                   Traits::eq(buffer[index + j], str[j])) {
                ++j;
            }

            if (j == str.size_)
                return index;

            if (index == 0)
                break;

            --index;
        }

        return npos;
    }

    // C++20

    constexpr bool starts_with(
        basic_string_view str
    ) const noexcept {
        if (str.size_ > size_)
            return false;

        return substr(0, str.size_) == str;
    }

    constexpr bool starts_with(
        CharT ch
    ) const noexcept {
        return !empty() && Traits::eq(front(), ch);
    }

    constexpr bool ends_with(
        basic_string_view str
    ) const noexcept {
        if (str.size_ > size_)
            return false;

        return substr(size_ - str.size_) == str;
    }

    constexpr bool ends_with(
        CharT ch
    ) const noexcept {
        return !empty() && Traits::eq(back(), ch);
    }
};

using string_view = basic_string_view<char>;

} // namespace std