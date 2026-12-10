
#pragma once

namespace std {
namespace __allocator_traits_detail {

template<typename...>
using void_t = void;

template<typename Alloc, typename = void>
struct pointer {
    using type = typename Alloc::value_type*;
};

template<typename Alloc>
struct pointer<Alloc, void_t<typename Alloc::pointer>> {
    using type = typename Alloc::pointer;
};

template<typename Alloc, typename = void>
struct difference_type {
    using type = ptrdiff_t;
};

template<typename Alloc>
struct difference_type<
    Alloc,
    void_t<typename Alloc::difference_type>
> {
    using type = typename Alloc::difference_type;
};

template<typename Alloc, typename = void>
struct size_type {
    using type = size_t;
};

template<typename Alloc>
struct size_type<
    Alloc,
    void_t<typename Alloc::size_type>
> {
    using type = typename Alloc::size_type;
};


template<typename Alloc, typename U, typename = void>
struct rebind {
    using type = void;
};

template<
    template<typename, typename...> class Alloc,
    typename T,
    typename... Args,
    typename U
>
struct rebind<Alloc<T, Args...>, U, void> {
    using type = Alloc<U, Args...>;
};


template<typename Alloc, typename U>
struct rebind<
    Alloc,
    U,
    void_t<typename Alloc::template rebind<U>::other>
> {
    using type = typename Alloc::template rebind<U>::other;
};

template<typename Alloc, typename = void>
struct pocca {
    using type = false_type;
};

template<typename Alloc>
struct pocca<
    Alloc,
    void_t<typename Alloc::propagate_on_container_copy_assignment>
> {
    using type =
        typename Alloc::propagate_on_container_copy_assignment;
};

template<typename Alloc, typename = void>
struct pocma {
    using type = false_type;
};

template<typename Alloc>
struct pocma<
    Alloc,
    void_t<typename Alloc::propagate_on_container_move_assignment>
> {
    using type =
        typename Alloc::propagate_on_container_move_assignment;
};

template<typename Alloc, typename = void>
struct pocs {
    using type = false_type;
};

template<typename Alloc>
struct pocs<
    Alloc,
    void_t<typename Alloc::propagate_on_container_swap>
> {
    using type = typename Alloc::propagate_on_container_swap;
};

template<typename Alloc, typename = void>
struct is_always_equal {
    using type = is_empty<Alloc>;
};

template<typename Alloc>
struct is_always_equal<
    Alloc,
    void_t<typename Alloc::is_always_equal>
> {
    using type = typename Alloc::is_always_equal;
};

} //namespace __allocator_traits_detail
} //namespace std
