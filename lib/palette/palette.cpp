#include "palette.h"

namespace palette {

namespace {

uint8_t scaleChannel(uint8_t value, uint8_t level) {
    if (value == 0) return 0;
    const unsigned scaledValue = (static_cast<unsigned>(value) * level + 127) / 255;
    return scaledValue == 0 ? 1 : static_cast<uint8_t>(scaledValue);
}

}  // namespace

Rgb base(tou::Period period) {
    switch (period) {
        case tou::Period::SuperOffPeak:
            return {0, 255, 0};
        case tou::Period::OffPeak:
            return {255, 128, 0};
        case tou::Period::OnPeak:
            return {255, 0, 0};
    }
    return {255, 255, 255};
}

Rgb scaled(Rgb color, uint8_t level) {
    return {scaleChannel(color.r, level), scaleChannel(color.g, level), scaleChannel(color.b, level)};
}

}  // namespace palette
