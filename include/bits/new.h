#pragma once
#include "include/cstddef"
#include "include/exception"

namespace std {

    using new_handler = void (*)();

    new_handler set_new_handler(new_handler handler) noexcept;
    new_handler get_new_handler() noexcept;

    struct nothrow_t {
        explicit nothrow_t() = default;
    };
    inline constexpr nothrow_t nothrow{};

    enum class align_val_t : size_t {};

    class bad_alloc : public exception {
    public:
        bad_alloc() noexcept = default;
        bad_alloc(const bad_alloc&) noexcept = default;
        bad_alloc& operator=(const bad_alloc&) noexcept = default;
        ~bad_alloc() noexcept override = default;
        const char* what() const noexcept override;
    };

    class bad_array_new_length : public bad_alloc {
    public:
    bad_array_new_length() noexcept = default;

    bad_array_new_length(
        const bad_array_new_length&
    ) noexcept = default;

    bad_array_new_length& operator=(
        const bad_array_new_length&
    ) noexcept = default;

    ~bad_array_new_length() noexcept override = default;

    const char* what() const noexcept override;
};
    
};

//allocations

//new
void* operator new(std::size_t size);
void* operator new[](std::size_t size);

//delete
void operator delete(void* ptr) noexcept;
void operator delete[](void* ptr) noexcept;


//deallocations
void operator delete(void* ptr, std::size_t size) noexcept;
void operator delete[](void* ptr, std::size_t size) noexcept;

//nothrow allocations
void* operator new(
    std::size_t size,
    const std::nothrow_t&
) noexcept;

void* operator new[](
    std::size_t size,
    const std::nothrow_t&
) noexcept;

void operator delete(
    void* ptr,
    const std::nothrow_t&
) noexcept;

void operator delete[](
    void* ptr,
    const std::nothrow_t&
) noexcept;


//placament new
inline void* operator new(
    std::size_t,
    void* ptr
) noexcept {
    return ptr;
}

//placement new for massives
inline void* operator new[](
    std::size_t,
    void* ptr
) noexcept {
    return ptr;
}

//placement delete
inline void operator delete(
    void*,
    void*
) noexcept {}

//placement delete fro massives
inline void operator delete[](
    void*,
    void*
) noexcept {}

