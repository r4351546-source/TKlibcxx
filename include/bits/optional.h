#pragma once

#include "../new"
#include "../exception"
#include "../utility"

namespace std {

// Nullopt

struct nullopt_t {

    explicit constexpr nullopt_t(int) noexcept {}

};

inline constexpr nullopt_t nullopt{0};


// Exception

class bad_optional_access : public exception {

public:

    const char* what() const noexcept override {
        return "bad_optional_access";
    }
};


// Optional

template<typename T>
class optional {

public:

    using value_type = T;

private:

    union storage_type {

        char empty;
        T value;

        constexpr storage_type() noexcept
            : empty(0) {}

        ~storage_type() {}
    };

    storage_type storage;

    bool engaged = false;

    // Construction

    template<typename... Args>
    void construct(Args&&... args) {

        ::new (
            const_cast<void*>(
                static_cast<const void*>(
                    __builtin_addressof(storage.value)
                )
            )
        ) T(std::forward<Args>(args)...);

        engaged = true;
    }

public:

    // Constructors

    optional() noexcept = default;

    optional(nullopt_t) noexcept {}

    optional(const T& value)
    requires requires(const T& object) {
        T(object);
    }
    {
        construct(value);
    }

    optional(T&& value)
    requires requires(T& object) {
        T(std::move(object));
    }
    {
        construct(std::move(value));
    }

    // Copy constructor

    optional(const optional& other)
    requires requires(const T& object) {
        T(object);
    }
    {
        if (other.engaged)
            construct(other.storage.value);
    }

    // Move constructor

    optional(optional&& other)
    requires requires(T& object) {
        T(std::move(object));
    }
    {
        if (other.engaged)
            construct(
                std::move(other.storage.value)
            );
    }

    // Destructor

    ~optional() {
        reset();
    }

    // Nullopt assignment

    optional& operator=(nullopt_t) noexcept {

        reset();

        return *this;
    }

    // Copy assignment

    optional& operator=(const optional& other)
    requires requires(T& destination, const T& source) {
        T(source);
        destination = source;
    }
    {
        if (this == &other)
            return *this;

        if (engaged && other.engaged) {

            storage.value = other.storage.value;

        } else if (other.engaged) {

            construct(other.storage.value);

        } else {

            reset();
        }

        return *this;
    }

    // Move assignment

    optional& operator=(optional&& other)
    requires requires(T& destination, T& source) {
        T(std::move(source));
        destination = std::move(source);
    }
    {
        if (this == &other)
            return *this;

        if (engaged && other.engaged) {

            storage.value =
                std::move(other.storage.value);

        } else if (other.engaged) {

            construct(
                std::move(other.storage.value)
            );

        } else {

            reset();
        }

        return *this;
    }

    // Value assignment

    optional& operator=(const T& value)
    requires requires(T& destination, const T& source) {
        T(source);
        destination = source;
    }
    {
        if (engaged)
            storage.value = value;
        else
            construct(value);

        return *this;
    }

    optional& operator=(T&& value)
    requires requires(T& destination, T& source) {
        T(std::move(source));
        destination = std::move(source);
    }
    {
        if (engaged)
            storage.value = std::move(value);
        else
            construct(std::move(value));

        return *this;
    }

    // Observers

    constexpr bool has_value() const noexcept {
        return engaged;
    }

    constexpr explicit operator bool() const noexcept {
        return engaged;
    }

    // Dereference operators

    T& operator*() & noexcept {
        return storage.value;
    }

    const T& operator*() const & noexcept {
        return storage.value;
    }

    T&& operator*() && noexcept {
        return std::move(storage.value);
    }

    const T&& operator*() const && noexcept {
        return std::move(storage.value);
    }

    T* operator->() noexcept {
        return __builtin_addressof(storage.value);
    }

    const T* operator->() const noexcept {
        return __builtin_addressof(storage.value);
    }

    // Value access

    T& value() & {

        if (!engaged)
            throw bad_optional_access{};

        return storage.value;
    }

    const T& value() const & {

        if (!engaged)
            throw bad_optional_access{};

        return storage.value;
    }

    T&& value() && {

        if (!engaged)
            throw bad_optional_access{};

        return std::move(storage.value);
    }

    const T&& value() const && {

        if (!engaged)
            throw bad_optional_access{};

        return std::move(storage.value);
    }

    // Value or fallback

    template<typename U>
    T value_or(U&& fallback) const & {

        if (engaged)
            return storage.value;

        return static_cast<T>(
            std::forward<U>(fallback)
        );
    }

    template<typename U>
    T value_or(U&& fallback) && {

        if (engaged)
            return std::move(storage.value);

        return static_cast<T>(
            std::forward<U>(fallback)
        );
    }

    // Reset

    void reset() noexcept {

        if (engaged) {

            storage.value.~T();

            engaged = false;

            storage.empty = 0;
        }
    }

    // Emplace

    template<typename... Args>
    T& emplace(Args&&... args) {

        reset();

        construct(
            std::forward<Args>(args)...
        );

        return storage.value;
    }

    // Swap

    void swap(optional& other) {

        if (engaged && other.engaged) {

            std::swap(
                storage.value,
                other.storage.value
            );

        } else if (engaged) {

            other.construct(
                std::move(storage.value)
            );

            reset();

        } else if (other.engaged) {

            construct(
                std::move(other.storage.value)
            );

            other.reset();
        }
    }

    // Nullopt comparison

    friend bool operator==(
        const optional& value,
        nullopt_t
    ) noexcept {
        return !value.engaged;
    }

    friend bool operator!=(
        const optional& value,
        nullopt_t
    ) noexcept {
        return value.engaged;
    }

    // Optional comparison

    friend bool operator==(
        const optional& a,
        const optional& b
    ) {

        if (a.engaged != b.engaged)
            return false;

        if (!a.engaged)
            return true;

        return a.storage.value == b.storage.value;
    }

    friend bool operator!=(
        const optional& a,
        const optional& b
    ) {
        return !(a == b);
    }
};


// Make optional

template<typename T>
optional<remove_reference_t<T>>
make_optional(T&& value) {

    return optional<remove_reference_t<T>>(
        std::forward<T>(value)
    );
}

} // namespace std