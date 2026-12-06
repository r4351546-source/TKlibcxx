#include "include/new"

//bad__alloc
const char* std::bad_alloc::what() const noexcept {
    return "std::bad_alloc";
}

//bad_array_new_length
const char* std::bad_array_new_length::what() const noexcept {
    return "std::bad_array_new_length";
}


//new_handler
namespace {

    std::new_handler current_handler = nullptr;

}

std::new_handler std::set_new_handler(
    std::new_handler handler
) noexcept {
    std::new_handler previous = current_handler;

    current_handler = handler;

    return previous;
}

std::new_handler std::get_new_handler() noexcept {
    return current_handler;
}

