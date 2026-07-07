#pragma once

#include "note_stream.hpp"
#include <string_view>
#include "lib/ctre.hpp"
#include "define.hpp"

#include <iostream>

namespace domiso {

NoteStream parser(std::string_view s) {
    constexpr auto note_re = ctll::fixed_string{
        R"re((?:\+*-*)*[0-7][#b]?(?:\.*-*/*)*(?=(?:[\s\|:\)]|$)))re"};
    constexpr auto bpm_re =
        ctll::fixed_string{R"re(bpm *= *[1-9][0-9]*(?=\s|$))re"};
    constexpr auto base_re = ctll::fixed_string{
        R"re([1-7] *= *[A-G](?:(?:-1)|[0-9])?[#b]?(?=\s|$))re"};
    // constexpr auto parentheses_re = ctll::fixed_string{R"re(\(|\))re"};
    // constexpr auto skip_re = ctll::fixed_string{R"re(\s+|\S+)re"};

    NoteStream ns;
    tick_t tick_cnt = 0;
    auto base = MidC;
    size_t it = 0, ed = s.length();
    while (it < ed) {
        const auto lit = it;
        if (auto note_s = ctre::starts_with<note_re>(s.begin() + it, s.end());
            (bool)note_s) {
            std::cout << note_s.to_view() << ' ';

            Note note;
            note.start = tick_cnt;

            while (s[it] == '+' || s[it] == '-') {
                if (s[it] == '+') {
                    note.pitch += OCTAVE;
                } else {
                    note.pitch -= OCTAVE;
                }
                ++it;
            }

            if (to_pitch(s[it]) >= 0) {
                note.pitch += to_pitch(s[it]) + base - MidC;
            } else {
                note.pitch = -100;
            }
            ++it;

            if (s[it] == '#') {
                note.pitch += 1;
                ++it;
            } else if (s[it] == 'b') {
                note.pitch -= 1;
                ++it;
            }

            while (s[it] == '/' || s[it] == '-' || s[it] == '.') {
                if (s[it] == '/') {
                    note.duration /= 2;
                } else if (s[it] == '-') {
                    note.duration += PPQN;
                } else {
                    note.duration += note.duration / 2;
                }
                ++it;
            }
            tick_cnt += note.duration;

            ns.notes.push_back(note);

            it = lit + note_s.to_view().length();
        } else if (auto bpm_s =
                       ctre::starts_with<bpm_re>(s.begin() + it, s.end());
                   (bool)bpm_s) {
            std::cout << bpm_s.to_view() << '\n';
            it = lit + bpm_s.to_view().length();
        } else if (auto base_s =
                       ctre::starts_with<base_re>(s.begin() + it, s.end());
                   (bool)base_s) {
            std::cout << base_s.to_view() << '\n';

            const auto sit = it;
            pitch_t b = -to_pitch(s[it]);
            do
                ++it;
            while (s[it] == ' ' || s[it] == '=');
            b +=
                to_pitch(s.data() + it, base_s.to_view().length() - (it - sit));
            base = b;

            it = lit + base_s.to_view().length();
        } else {
            while (it < ed && !std::isspace(s[it]))
                ++it;
            while (it < ed && std::isspace(s[it]))
                ++it;
        }
    }

    return ns;
}

} // namespace domiso