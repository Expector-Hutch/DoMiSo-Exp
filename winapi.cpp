#include "winapi.hpp"
#include <windows.h>

namespace winapi {

bool beep(uint32_t frequencyHz, uint32_t durationMs) {
    return ::Beep(frequencyHz, durationMs) != 0;
}

} // namespace winapi