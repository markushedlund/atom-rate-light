#include "glyphs.h"

namespace glyphs {

namespace {

// 3x5 digits, one string per row, '#' = lit.
const char* const kDigits[10][kSide] = {
    {"###", "#.#", "#.#", "#.#", "###"},  // 0
    {".#.", "##.", ".#.", ".#.", "###"},  // 1
    {"###", "..#", "###", "#..", "###"},  // 2
    {"###", "..#", ".##", "..#", "###"},  // 3
    {"#.#", "#.#", "###", "..#", "..#"},  // 4
    {"###", "#..", "###", "..#", "###"},  // 5
    {"###", "#..", "###", "#.#", "###"},  // 6
    {"###", "..#", ".#.", ".#.", ".#."},  // 7
    {"###", "#.#", "###", "#.#", "###"},  // 8
    {"###", "#.#", "###", "..#", "###"},  // 9
};

uint32_t digitAt(int digit, int leftCol) {
    uint32_t mask = 0;
    for (int row = 0; row < kSide; ++row) {
        for (int col = 0; col < 3; ++col) {
            if (kDigits[digit][row][col] == '#') mask |= 1u << (row * kSide + leftCol + col);
        }
    }
    return mask;
}

uint32_t leftBar() {
    uint32_t mask = 0;
    for (int row = 0; row < kSide; ++row) mask |= 1u << (row * kSide);
    return mask;
}

}  // namespace

uint32_t hourMask(int hour24) {
    int h = hour24 % 12;
    if (h == 0) h = 12;
    if (h < 10) return digitAt(h, 1);
    return leftBar() | digitAt(h - 10, 2);
}

}  // namespace glyphs
