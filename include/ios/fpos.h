#pragma once

#include <include/cwchar>
#include <include/ios/streamoff.h>

namespace std {

template<typename State>
class fpos {

private:
    streamoff position;
    State conversion_state;

public:
    //constructors
    constexpr fpos() noexcept
        : position(0), conversion_state{} {}

    constexpr fpos(streamoff pos) noexcept
        : position(pos), conversion_state{} {}

    //position
    constexpr operator streamoff() const noexcept {
        return position;
    }

    constexpr streamoff operator-(const fpos& other) const noexcept {
        return position - other.position;
    }

    constexpr fpos& operator+=(streamoff offset) noexcept {
        position += offset;
        return *this;
    }

    constexpr fpos& operator-=(streamoff offset) noexcept {
        position -= offset;
        return *this;
    }

    constexpr State state() const noexcept {
    return conversion_state;
    }   

    constexpr void state(const State& new_state) noexcept {
    conversion_state = new_state;
    }
    //comparison
    constexpr bool operator==(const fpos& other) const noexcept {
        return position == other.position;
    }

    constexpr bool operator!=(const fpos& other) const noexcept {
        return !(*this == other);
    }
};

}