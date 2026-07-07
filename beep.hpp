#pragma once

#include "winapi.hpp"
#include "note_stream.hpp"
#include <cstdint>
#include <vector>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <stop_token>
#include <iostream>

namespace domiso {

class BeepPlayer {
    NoteStream _notes;
    size_t _note_idx = 0;

    mutable std::mutex _mutex;
    std::condition_variable _cv;
    std::jthread _player;
    enum class State {
        Idle,
        Playing,
        Paused
    } _state = State::Idle;

    void _play_notes() {
        _player = std::jthread([this](std::stop_token stoken) {
            while (!stoken.stop_requested()) {
                std::unique_lock lock(_mutex);
                _cv.wait(lock, [this, &stoken]() {
                    return stoken.stop_requested() || _state == State::Playing;
                });

                if (stoken.stop_requested()) {
                    break;
                }

                if (_note_idx >= _notes.notes.size()) {
                    _state = State::Idle;
                    break;
                }

                const auto &note = _notes.notes[_note_idx];
                lock.unlock();

                if (note.pitch >= 0)
                    winapi::beep(frequency[note.pitch], tick2ms(note.duration));

                lock.lock();
                ++_note_idx;
            }
        });
    }

  public:
    BeepPlayer() = default;
    BeepPlayer(const BeepPlayer &) = delete;
    BeepPlayer &operator=(const BeepPlayer &) = delete;

    void set_notes(NoteStream notes) {
        stop();
        std::lock_guard lock(_mutex);
        _notes = notes;
    }

    void play() {
        bool call_play = false;
        {
            std::lock_guard lock(_mutex);
            switch (_state) {
            case State::Idle: {
                _note_idx = 0;
                _state = State::Playing;
                call_play = true;
            } break;
            case State::Paused: {
                _state = State::Playing;
                _cv.notify_all();
            } break;
            default:
            }
        }
        if (call_play)
            _play_notes();
    }

    void pause() {
        std::lock_guard lock(_mutex);
        switch (_state) {
        case State::Playing: {
            _state = State::Paused;
        } break;
        default:
        }
    }

    void stop() {
        {
            std::lock_guard lock(_mutex);
            _state = State::Idle;
            _cv.notify_all();
        }
        if (_player.joinable()) {
            _player.request_stop();
            _player.join();
        }
        _note_idx = 0;
    }

    [[nodiscard]] bool is_playing() const {
        std::lock_guard lock(_mutex);
        return _state == State::Playing;
    }

    [[nodiscard]] size_t progress() const {
        std::lock_guard lock(_mutex);
        return _note_idx;
    }

    [[nodiscard]] size_t total() const {
        std::lock_guard lock(_mutex);
        return _notes.notes.size();
    }
};

} // namespace domiso
