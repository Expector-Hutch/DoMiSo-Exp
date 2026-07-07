#pragma once

#include <vector>
#include <cstdint>
#include <array>
#include "utiles.hpp"
#include "define.hpp"

namespace domiso {

struct Note {
    tick_t start = 0, duration = PPQN;
    pitch_t pitch = MidC;
    Note() {
    }
    Note(tick_t start, tick_t duration, uint8_t pitch)
        : start(start), duration(duration), pitch(pitch) {
    }
};

struct NoteStream {
    std::vector<Note> notes;
};

} // namespace domiso