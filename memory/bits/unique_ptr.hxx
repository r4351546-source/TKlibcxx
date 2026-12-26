#pragma once

#include "../../include/utility"

namespace std {

template<typename T>
void __accept_pointer(T*) noexcept;

// Default deleter

template<typename T>
struct default_delete {

    constexpr default_delete() noexcept = default;

    template<typename U>
    requires requires(U* ptr) {
        __accept_pointer<T>(ptr);
    }
    constexpr default_delete(
        const default_delete<U>&
    ) noexcept {}

    void operator()(T* ptr) const noexcept {
        delete ptr;
    }
};

// Unique pointer

template<
    typename T,
    typename Deleter = default_delete<T>
>
class unique_ptr {

public:
    using element_type = T;
    using pointer = T*;
    using deleter_type = Deleter;

private:
    template<typename U, typename D>
    friend class unique_ptr;

    Deleter deleter{};
    pointer ptr = nullptr;

public:

    // Constructors

    constexpr unique_ptr() noexcept = default;

    constexpr unique_ptr(
        decltype(nullptr)
    ) noexcept {}

    explicit unique_ptr(pointer value) noexcept
        : ptr(value) {}

    unique_ptr(
        pointer value,
        const Deleter& d
    ) : deleter(d), ptr(value) {}

    unique_ptr(
        pointer value,
        Deleter&& d
    ) : deleter(std::move(d)), ptr(value) {}

    // Copying is forbidden

    unique_ptr(const unique_ptr&) = delete;

    unique_ptr& operator=(
        const unique_ptr&
    ) = delete;

    // Move constructors

    unique_ptr(unique_ptr&& other) noexcept
        : deleter(std::move(other.deleter)),
          ptr(other.release()) {}

    template<typename U, typename D>
    requires requires(U* p, D&& d) {
        __accept_pointer<T>(p);
        Deleter(std::move(d));
    }
    unique_ptr(unique_ptr<U, D>&& other) noexcept
        : deleter(std::move(other.get_deleter())),
          ptr(other.release()) {}

    // Destructor

    ~unique_ptr() {
        if (ptr)
            deleter(ptr);
    }

    // Assignment

    unique_ptr& operator=(
        unique_ptr&& other
    ) noexcept {
        if (this != &other) {
            reset(other.release());
            deleter = std::move(other.deleter);
        }

        return *this;
    }

    template<typename U, typename D>
    requires requires(U* p, Deleter& d, D&& source) {
        __accept_pointer<T>(p);
        d = std::move(source);
    }
    unique_ptr& operator=(
        unique_ptr<U, D>&& other
    ) noexcept {
        reset(other.release());

        deleter = std::move(other.get_deleter());

        return *this;
    }

    unique_ptr& operator=(
        decltype(nullptr)
    ) noexcept {
        reset();
        return *this;
    }

    // Observers

    pointer get() const noexcept {
        return ptr;
    }

    Deleter& get_deleter() noexcept {
        return deleter;
    }

    const Deleter& get_deleter() const noexcept {
        return deleter;
    }

    explicit operator bool() const noexcept {
        return ptr != nullptr;
    }

    T& operator*() const noexcept {
        return *ptr;
    }

    pointer operator->() const noexcept {
        return ptr;
    }

    // Modifiers

    pointer release() noexcept {
        pointer old = ptr;

        ptr = nullptr;

        return old;
    }

    void reset(pointer value = nullptr) noexcept {
        pointer old = ptr;

        ptr = value;

        if (old)
            deleter(old);
    }

    void swap(unique_ptr& other) noexcept {
        std::swap(ptr, other.ptr);
        std::swap(deleter, other.deleter);
    }

    // Comparison

    friend bool operator==(
        const unique_ptr& value,
        decltype(nullptr)
    ) noexcept {
        return value.ptr == nullptr;
    }

    friend bool operator!=(
        const unique_ptr& value,
        decltype(nullptr)
    ) noexcept {
        return value.ptr != nullptr;
    }
};

// Factory

template<typename T, typename... Args>
unique_ptr<T> make_unique(Args&&... args) {
    return unique_ptr<T>(
        new T(std::forward<Args>(args)...)
    );
}

} // namespace std