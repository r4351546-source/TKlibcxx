
#pragma once

#include "allocator_traits_impl.h"

namespace std {

template<typename Alloc>
struct allocator_traits {

    using allocator_type = Alloc;

    using value_type = typename Alloc::value_type;

    using pointer =
        typename __allocator_traits_detail::pointer<Alloc>::type;

    using const_pointer =
        typename pointer_traits<pointer>::template rebind<
            const value_type
        >;

    using void_pointer =
        typename pointer_traits<pointer>::template rebind<void>;

    using const_void_pointer =
        typename pointer_traits<pointer>::template rebind<const void>;

    using difference_type =
        typename __allocator_traits_detail::difference_type<Alloc>::type;

    using size_type =
        typename __allocator_traits_detail::size_type<Alloc>::type;

    using propagate_on_container_copy_assignment =
        typename __allocator_traits_detail::pocca<Alloc>::type;

    using propagate_on_container_move_assignment =
        typename __allocator_traits_detail::pocma<Alloc>::type;

    using propagate_on_container_swap =
        typename __allocator_traits_detail::pocs<Alloc>::type;

    using is_always_equal =
        typename __allocator_traits_detail::is_always_equal<Alloc>::type;

    template<typename U>
    using rebind_alloc =
        typename __allocator_traits_detail::rebind<Alloc, U>::type;

    template<typename U>
    using rebind_traits = allocator_traits<rebind_alloc<U>>;


    //C++23 allocation_result

    struct allocation_result {
        pointer ptr;
        size_type count;
    };


    //allocation

    [[nodiscard]]
    static pointer allocate(Alloc& alloc, size_type n) {
        return alloc.allocate(n);
    }

    [[nodiscard]]
    static pointer allocate(
        Alloc& alloc,
        size_type n,
        const_void_pointer hint
    ) {
        if constexpr (requires {
            alloc.allocate(n, hint);
        }) {
            return alloc.allocate(n, hint);
        } else {
            return alloc.allocate(n);
        }
    }

    //C++23
    [[nodiscard]]
    static allocation_result allocate_at_least(
        Alloc& alloc,
        size_type n
    ) {
        if constexpr (requires {
            alloc.allocate_at_least(n);
        }) {
            auto result = alloc.allocate_at_least(n);

            return {
                result.ptr,
                static_cast<size_type>(result.count)
            };
        } else {
            return {
                alloc.allocate(n),
                n
            };
        }
    }

    static void deallocate(
        Alloc& alloc,
        pointer ptr,
        size_type n
    ) noexcept {
        alloc.deallocate(ptr, n);
    }


    //construction

    template<typename T, typename... Args>
    static void construct(
        Alloc& alloc,
        T* ptr,
        Args&&... args
    ) {
        if constexpr (requires {
            alloc.construct(ptr, static_cast<Args&&>(args)...);
        }) {
            alloc.construct(ptr, static_cast<Args&&>(args)...);
        } else {
            ::new (static_cast<void*>(ptr))
                T(static_cast<Args&&>(args)...);
        }
    }


    //destruction

    template<typename T>
    static void destroy(Alloc& alloc, T* ptr) {
        if constexpr (requires {
            alloc.destroy(ptr);
        }) {
            alloc.destroy(ptr);
        } else {
            ptr->~T();
        }
    }


    //container operations

    static size_type max_size(const Alloc& alloc) noexcept {
        if constexpr (requires {
            alloc.max_size();
        }) {
            return alloc.max_size();
        } else {
            return static_cast<size_type>(-1) / sizeof(value_type);
        }
    }

    static Alloc select_on_container_copy_construction(
        const Alloc& alloc
    ) {
        if constexpr (requires {
            alloc.select_on_container_copy_construction();
        }) {
            return alloc.select_on_container_copy_construction();
        } else {
            return alloc;
        }
    }

};

}
