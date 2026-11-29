#pragma once

#include "include/cstddef"
#include "include/new"

namespace std {

    template<typename Type>
    class allocator {
    public:

        using value_type = Type;
        using size_type = size_t;
        using difference_type = ptrdiff_t;

        constexpr allocator() noexcept = default;

        constexpr allocator(const allocator&) noexcept = default;

        template<typename U>
        constexpr allocator(const allocator<U>&) noexcept {}

        constexpr allocator& operator=(
            const allocator&
        ) noexcept = default;

        constexpr ~allocator() = default;

        [[nodiscard]]
        Type* allocate(size_type n) {

            constexpr size_type max_size =
                static_cast<size_type>(-1) / sizeof(Type);

            if (n > max_size) {
                throw bad_array_new_length{};
            }

            return static_cast<Type*>(
                ::operator new(n * sizeof(Type))
            );
        }

        void deallocate(
            Type* ptr,
            size_type
        ) noexcept {

            ::operator delete(ptr);
        }
    };

}
