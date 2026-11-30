// Period colors at a given brightness. Scaling a full-strength color down with
// FastLED's global brightness truncates small channels: at the dimmest level
// amber's green rounded to ~0 and amber looked red. Here each channel is scaled
// with rounding and never drops to 0 while it is lit, so hues stay apart.
#pragma once
#include <stdint.h>

#include "tou.h"

namespace palette {

struct Rgb {
    uint8_t r;
    uint8_t g;
    uint8_t b;
};

// Full-strength color for a period.
Rgb base(tou::Period period);

// `color` scaled to `level` (1-255), rounded, lit channels kept at least 1.
Rgb scaled(Rgb color, uint8_t level);

inline Rgb colorFor(tou::Period period, uint8_t level) { return scaled(base(period), level); }

}  // namespace palette
