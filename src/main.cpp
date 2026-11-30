// ATOM Matrix rate light: the current hour (12-hour clock) on the 5x5 grid,
// colored by the SDG&E EV-TOU-5 period. Time comes from NTP over Wi-Fi.
//
// First boot (or after a long press): the grid glows purple and the ATOM
// opens a Wi-Fi network "RateLight-setup"; join it from a phone and pick the
// home network. Blue blinking center = waiting for the time.
// Button: short press cycles brightness; hold 3 s to forget Wi-Fi.
#include <Arduino.h>
#include <FastLED.h>
#include <WiFi.h>
#include <WiFiManager.h>
#include <time.h>

#include "glyphs.h"
#include "palette.h"
#include "tou.h"

namespace {

constexpr int kLedPin = 27;
constexpr int kButtonPin = 39;  // active low
constexpr int kLedCount = glyphs::kSide * glyphs::kSide;
// M5Stack warns the Matrix overheats above brightness 20.
constexpr uint8_t kBrightness[] = {3, 8, 20};
constexpr int kBrightnessLevels = sizeof kBrightness / sizeof kBrightness[0];
// Quarter turns clockwise, to keep digits upright however the ATOM sits.
constexpr int kRotation = 0;
constexpr char kTimezone[] = "PST8PDT,M3.2.0,M11.1.0";
constexpr char kSetupNetwork[] = "RateLight-setup";
constexpr uint32_t kLongPressMs = 3000;
constexpr int kFirstValidYear = 2025;

constexpr palette::Rgb kSetupColor = {160, 0, 255};
constexpr palette::Rgb kSyncColor = {0, 0, 255};

CRGB leds[kLedCount];
int brightnessLevel = 1;

// Brightness is applied per color (palette::scaled), not via FastLED's
// global brightness, so dim amber doesn't collapse into red.
CRGB atLevel(palette::Rgb color) {
    const palette::Rgb c = palette::scaled(color, kBrightness[brightnessLevel]);
    return CRGB(c.r, c.g, c.b);
}

int ledIndex(int row, int col) {
    const int n = glyphs::kSide - 1;
    for (int i = 0; i < kRotation; ++i) {
        const int r = row;
        row = col;
        col = n - r;
    }
    return row * glyphs::kSide + col;
}

void draw(uint32_t mask, palette::Rgb rgb) {
    const CRGB color = atLevel(rgb);
    for (int row = 0; row < glyphs::kSide; ++row) {
        for (int col = 0; col < glyphs::kSide; ++col) {
            leds[ledIndex(row, col)] = glyphs::lit(mask, row, col) ? color : CRGB::Black;
        }
    }
    FastLED.show();
}

constexpr uint32_t kCenterDot = 1u << 12;
constexpr uint32_t kAllLeds = (1u << kLedCount) - 1;

void onSetupPortal(WiFiManager*) { draw(kAllLeds, kSetupColor); }

void forgetWifiAndRestart() {
    WiFiManager wm;
    wm.resetSettings();
    ESP.restart();
}

// Short press: next brightness. Long press: forget Wi-Fi.
void handleButton() {
    static uint32_t pressedAt = 0;
    const bool down = digitalRead(kButtonPin) == LOW;
    if (down && pressedAt == 0) pressedAt = millis();
    if (down && pressedAt && millis() - pressedAt >= kLongPressMs) forgetWifiAndRestart();
    if (!down && pressedAt) {
        brightnessLevel = (brightnessLevel + 1) % kBrightnessLevels;
        pressedAt = 0;
    }
}

bool localNow(tm* out) {
    const time_t now = time(nullptr);
    localtime_r(&now, out);
    return out->tm_year + 1900 >= kFirstValidYear;
}

// Once a minute on serial, so the clock can be checked against a phone.
void logTime(const tm& t, tou::Period period) {
    static int lastMinute = -1;
    if (t.tm_min == lastMinute) return;
    lastMinute = t.tm_min;
    static const char* const kNames[] = {"super-off-peak", "off-peak", "on-peak"};
    Serial.printf("%04d-%02d-%02d %02d:%02d %s %s\n", t.tm_year + 1900, t.tm_mon + 1, t.tm_mday,
                  t.tm_hour, t.tm_min, t.tm_isdst ? "PDT" : "PST", kNames[static_cast<int>(period)]);
}

}  // namespace

void setup() {
    Serial.begin(115200);
    pinMode(kButtonPin, INPUT);
    FastLED.addLeds<WS2812, kLedPin, GRB>(leds, kLedCount);
    draw(kCenterDot, kSetupColor);

    WiFiManager wm;
    wm.setAPCallback(onSetupPortal);
    wm.autoConnect(kSetupNetwork);
    configTzTime(kTimezone, "pool.ntp.org", "time.google.com");
}

void loop() {
    handleButton();
    tm t;
    if (localNow(&t)) {
        const tou::Period period = tou::periodAt({t.tm_year + 1900, t.tm_mon + 1, t.tm_mday, t.tm_hour});
        draw(glyphs::hourMask(t.tm_hour), palette::base(period));
        logTime(t, period);
    } else {
        draw(millis() / 500 % 2 ? kCenterDot : 0, kSyncColor);
    }
    delay(50);
}
