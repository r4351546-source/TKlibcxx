#pragma once

namespace std {

class strong_ordering {
private:
    signed char value;

    constexpr explicit strong_ordering(signed char v)
        : value(v) {}

public:
    static const strong_ordering less;
    static const strong_ordering equal;
    static const strong_ordering greater;

    constexpr bool operator==(const strong_ordering& other) const {
        return value == other.value;
    }

};

}