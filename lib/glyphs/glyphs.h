// 5x5 bitmaps for the ATOM Matrix. Bit (row * 5 + col) is lit; row 0 is the
// top row, col 0 the left column, as the ATOM sits with its USB port down.
#pragma once
#include <stdint.h>

namespace glyphs {

constexpr int kSide = 5;

// The 12-hour clock hour for a 0-23 hour: 1-9 as a centered 3x5 digit;
// 10-12 as a thin "1" in the left column, a gap, then a 3x5 digit.
uint32_t hourMask(int hour24);

inline bool lit(uint32_t mask, int row, int col) { return mask >> (row * kSide + col) & 1u; }

}  // namespace glyphs
