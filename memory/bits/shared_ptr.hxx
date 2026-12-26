#pragma once

#include "unique_ptr.hxx"

namespace std {

// Shared pointer control block

struct __shared_control_block {

    unsigned long refs = 1;

    void add_ref() noexcept {
        __atomic_add_fetch(
            &refs, 1, __ATOMIC_RELAXED
        );
    }

    bool release_ref() noexcept {
        return __atomic_sub_fetch(
            &refs, 1, __ATOMIC_ACQ_REL
        ) == 0;
    }

    unsigned long count() const noexcept {
        return __atomic_load_n(
            &refs, __ATOMIC_RELAXED
        );
    }

    virtual ~__shared_control_block() = default;
};

template<typename T>
struct __shared_object_block
    : __shared_control_block {

    T* object;

    explicit __shared_object_block(
        T* value
    ) noexcept : object(value) {}

    ~__shared_object_block() override {
        delete object;
    }
};

// Shared pointer

template<typename T>
class shared_ptr {

public:
    using element_type = T;

private:
    template<typename U>
    friend class shared_ptr;

    T* ptr = nullptr;

    __shared_control_block* control = nullptr;

    void add_ref() noexcept {
        if (control)
            control->add_ref();
    }

    void release_ref() noexcept {
        if (control && control->release_ref())
            delete control;

        ptr = nullptr;
        control = nullptr;
    }

public:

    // Constructors

    constexpr shared_ptr() noexcept = default;

    constexpr shared_ptr(
        decltype(nullptr)
    ) noexcept {}

    template<typename U>
    requires requires(U* p) {
        __accept_pointer<T>(p);
    }
    explicit shared_ptr(U* value)
        : ptr(value) {

        try {
            control =
                new __shared_object_block<U>(value);
        } catch (...) {
            delete value;
            throw;
        }
    }

    // Copy

    shared_ptr(const shared_ptr& other) noexcept
        : ptr(other.ptr),
          control(other.control) {

        add_ref();
    }

    template<typename U>
    requires requires(U* p) {
        __accept_pointer<T>(p);
    }
    shared_ptr(
        const shared_ptr<U>& other
    ) noexcept
        : ptr(other.ptr),
          control(other.control) {

        add_ref();
    }

    // Move

    shared_ptr(shared_ptr&& other) noexcept
        : ptr(other.ptr),
          control(other.control) {

        other.ptr = nullptr;
        other.control = nullptr;
    }

    template<typename U>
    requires requires(U* p) {
        __accept_pointer<T>(p);
    }
    shared_ptr(shared_ptr<U>&& other) noexcept
        : ptr(other.ptr),
          control(other.control) {

        other.ptr = nullptr;
        other.control = nullptr;
    }

    // Destructor

    ~shared_ptr() {
        release_ref();
    }

    // Assignment

    shared_ptr& operator=(
        const shared_ptr& other
    ) noexcept {
        shared_ptr temp(other);

        swap(temp);

        return *this;
    }

    shared_ptr& operator=(
        shared_ptr&& other
    ) noexcept {
        shared_ptr temp(std::move(other));

        swap(temp);

        return *this;
    }

    template<typename U>
    requires requires(U* p) {
        __accept_pointer<T>(p);
    }
    shared_ptr& operator=(
        const shared_ptr<U>& other
    ) noexcept {
        shared_ptr temp(other);

        swap(temp);

        return *this;
    }

    template<typename U>
    requires requires(U* p) {
        __accept_pointer<T>(p);
    }
    shared_ptr& operator=(
        shared_ptr<U>&& other
    ) noexcept {
        shared_ptr temp(std::move(other));

        swap(temp);

        return *this;
    }

    shared_ptr& operator=(
        decltype(nullptr)
    ) noexcept {
        reset();

        return *this;
    }

    // Observers

    T* get() const noexcept {
        return ptr;
    }

    T& operator*() const noexcept {
        return *ptr;
    }

    T* operator->() const noexcept {
        return ptr;
    }

    explicit operator bool() const noexcept {
        return ptr != nullptr;
    }

    long use_count() const noexcept {
        return control
            ? static_cast<long>(control->count())
            : 0;
    }

    // Modifiers

    void reset() noexcept {
        shared_ptr temp;

        swap(temp);
    }

    template<typename U>
    requires requires(U* p) {
        __accept_pointer<T>(p);
    }
    void reset(U* value) {
        shared_ptr temp(value);

        swap(temp);
    }

    void swap(shared_ptr& other) noexcept {
        std::swap(ptr, other.ptr);
        std::swap(control, other.control);
    }

    // Comparison

    friend bool operator==(
        const shared_ptr& value,
        decltype(nullptr)
    ) noexcept {
        return value.ptr == nullptr;
    }

    friend bool operator!=(
        const shared_ptr& value,
        decltype(nullptr)
    ) noexcept {
        return value.ptr != nullptr;
    }
};

// Factory

template<typename T, typename... Args>
shared_ptr<T> make_shared(Args&&... args) {
    return shared_ptr<T>(
        new T(std::forward<Args>(args)...)
    );
}

} // namespace std