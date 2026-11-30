// Color calibration build (pio run -e calibrate -t upload): red, amber and
// green as full-height columns, retuned live over serial so the period
// colors can be judged by eye on the real LEDs. No Wi-Fi.
#include <Arduino.h>
#include <FastLED.h>

#include "palette.h"

namespace {

constexpr int kLedPin = 27;
constexpr int kSide = 5;
CRGB leds[kSide * kSide];

palette::Rgb red = palette::base(tou::Period::OnPeak);
palette::Rgb amber = palette::base(tou::Period::OffPeak);
palette::Rgb green = palette::base(tou::Period::SuperOffPeak);
uint8_t level = 8;

void fillColumn(int col, palette::Rgb color) {
    const palette::Rgb c = palette::scaled(color, level);
    for (int row = 0; row < kSide; ++row) leds[row * kSide + col] = CRGB(c.r, c.g, c.b);
}

void render() {
    FastLED.clear();
    fillColumn(0, red);
    fillColumn(2, amber);
    fillColumn(4, green);
    FastLED.show();
    const palette::Rgb a = palette::scaled(amber, level);
    Serial.printf("level %u | red %u,%u,%u | amber %u,%u,%u -> %u,%u,%u | green %u,%u,%u\n", level, red.r,
                  red.g, red.b, amber.r, amber.g, amber.b, a.r, a.g, a.b, green.r, green.g, green.b);
}

void handleLine(const String& line) {
    int r, g, b;
    char which;
    if (sscanf(line.c_str(), "%c %d %d %d", &which, &r, &g, &b) == 4) {
        const palette::Rgb c{static_cast<uint8_t>(r), static_cast<uint8_t>(g), static_cast<uint8_t>(b)};
        if (which == 'a') amber = c;
        if (which == 'r') red = c;
        if (which == 'g') green = c;
    } else if (sscanf(line.c_str(), "l %d", &r) == 1 && r >= 1 && r <= 20) {
        level = static_cast<uint8_t>(r);
    }
    render();
}

}  // namespace

void setup() {
    Serial.begin(115200);
    FastLED.addLeds<WS2812, kLedPin, GRB>(leds, kSide * kSide);
    render();
}

void loop() {
    if (Serial.available()) handleLine(Serial.readStringUntil('\n'));
}
