#pragma once

#include <cstdint>

namespace domiso {

// 处理音乐的最小时间单位
using tick_t = uint32_t;

// 每四分音符 tick 数
constexpr tick_t PPQN = 120;

// 音高，每单位为一个半音，负数表示休止符
using pitch_t = int8_t;

// 中央 C，即 C4
constexpr pitch_t MidC = 60;

// 八度音高差
constexpr pitch_t OCTAVE = 12;

}