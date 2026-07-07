#pragma once

#include "define.hpp"
#include <array>
#include <cstdint>

namespace domiso {

constexpr inline double pow(double x, int32_t n) {
    double r = 1;
    if (n < 0) {
        n = -n;
        x = 1.0 / x;
    }
    while (n != 0) {
        if ((n & 1) == 1) {
            r *= x;
        }
        x *= x;
        n >>= 1;
    }
    return r;
}

constexpr inline int32_t round(double x) {
    return (x >= 0.0) ? static_cast<int32_t>(x + 0.5)
                      : static_cast<int32_t>(x - 0.5);
}

constexpr std::array<uint32_t, 128> frequency = []() constexpr {
    std::array<uint32_t, 128> m;
    constexpr double semitone_ratio = 1.05946309435929526;
    for (int i = 0; i < 128; ++i) {
        m[i] = static_cast<uint32_t>(
            domiso::round(440.0 * domiso::pow(semitone_ratio, i - 69)));
    }
    return m;
}();

constexpr inline int32_t tick2ms(tick_t tick, uint8_t bpm = 120) {
    return tick * 60'000i64 / PPQN / bpm;
}

constexpr inline pitch_t to_pitch(const char *str, size_t len) {
    uint8_t pitch = 0;
    size_t i = 0;
    if (len > i) {
        switch (str[i]) {
        case 'C':
            pitch = 12;
            break;
        case 'D':
            pitch = 14;
            break;
        case 'E':
            pitch = 16;
            break;
        case 'F':
            pitch = 17;
            break;
        case 'G':
            pitch = 19;
            break;
        case 'A':
            pitch = 21;
            break;
        case 'B':
            pitch = 23;
            break;
        }
        ++i;
    }
    if (len > i) {
        if (str[i] == '-') {
            pitch -= OCTAVE;
            ++i;
            if (len > i && str[i] == '1')
                ++i;
        } else if (str[i] >= '0' && str[i] <= '9') {
            pitch += (str[i] - '0') * OCTAVE;
            ++i;
        }
        if (len > i) {
            if (str[i] == '#') {
                pitch += 1;
                ++i;
            } else if (str[i] == 'b') {
                pitch -= 1;
                ++i;
            }
        }
    }
    return pitch;
}
consteval inline pitch_t operator""_nt(const char *str, size_t len) {
    return to_pitch(str, len);
}

constexpr inline pitch_t to_pitch(const char n) {
    switch (n) {
    case '0':
        return -1;
    case '1':
        return 0;
    case '2':
        return 2;
    case '3':
        return 4;
    case '4':
        return 5;
    case '5':
        return 7;
    case '6':
        return 9;
    case '7':
        return 11;
    default:
        return 0;
    }
}

} // namespace domiso