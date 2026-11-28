#pragma once
#include "include/cstddef"

namespace std {
    template<typename Type>
    class allocator {
        public:
        using value_type = Type;

        [[nodiscard]] Type* allocate(std::size_t n) {
            if(
            n > static_cast<std::size_t>(-1) / sizeof(Type)
            ) {

            }
        }
    };

};