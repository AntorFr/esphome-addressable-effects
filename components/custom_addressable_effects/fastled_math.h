#pragma once

#include <cstdint>

#include "esphome/core/hal.h"
#include "esphome/core/helpers.h"

// Integer helpers ported from FastLED's lib8tion, so the effects ported from FastLED
// demos (Confetti, Pride, Sinelon) move the same way without pulling FastLED in.

namespace esphome {
namespace light {
namespace fx {

// scale8 / scale16: i * scale / 256 (or / 65536), with scale 255 (65535) meaning "unchanged".
inline uint8_t scale8(uint8_t i, uint8_t scale) { return (uint16_t(i) * (1 + uint16_t(scale))) >> 8; }
inline uint16_t scale16(uint16_t i, uint16_t scale) { return (uint32_t(i) * (1 + uint32_t(scale))) >> 16; }

inline uint8_t random8() { return random_uint32() & 0xFF; }
inline uint8_t random8(uint8_t lim) { return (uint16_t(random8()) * lim) >> 8; }
inline uint16_t random16(uint16_t lim) { return (uint32_t(random_uint32() & 0xFFFF) * lim) >> 16; }

// FastLED sin16_C: one turn = 0..65535, result -32767..32767.
inline int16_t sin16(uint16_t theta) {
  static const uint16_t BASE[] = {0, 6393, 12539, 18204, 23170, 27245, 30273, 32137};
  static const uint8_t SLOPE[] = {49, 48, 44, 38, 31, 23, 14, 4};
  uint16_t offset = (theta & 0x3FFF) >> 3;  // 0..2047
  if (theta & 0x4000)
    offset = 2047 - offset;
  uint8_t section = offset / 256;  // 0..7
  uint8_t secoffset8 = uint8_t(offset) / 2;
  int16_t y = SLOPE[section] * secoffset8 + BASE[section];
  if (theta & 0x8000)
    y = -y;
  return y;
}

// A sawtooth over 0..65535 at the given tempo; beats_per_minute_88 is in Q8.8 (256 = 1 BPM).
inline uint16_t beat88(uint16_t beats_per_minute_88) {
  return (uint32_t(millis()) * beats_per_minute_88 * 280) >> 16;
}
inline uint16_t beat16(uint16_t beats_per_minute) {
  if (beats_per_minute < 256)
    beats_per_minute <<= 8;
  return beat88(beats_per_minute);
}
inline uint8_t beat8(uint16_t beats_per_minute) { return beat16(beats_per_minute) >> 8; }

// A sine wave between low and high at the given tempo.
inline uint16_t beatsin88(uint16_t beats_per_minute_88, uint16_t low, uint16_t high) {
  uint16_t beatsin = sin16(beat88(beats_per_minute_88)) + 32768;
  return low + scale16(beatsin, high - low);
}
inline uint16_t beatsin16(uint16_t beats_per_minute, uint16_t low, uint16_t high) {
  uint16_t beatsin = sin16(beat16(beats_per_minute)) + 32768;
  return low + scale16(beatsin, high - low);
}

}  // namespace fx
}  // namespace light
}  // namespace esphome
