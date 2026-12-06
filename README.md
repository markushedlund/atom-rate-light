# ATOM rate light

A glanceable electricity-price clock for San Diego Gas & Electric's **EV-TOU-5**
rate, on an [M5Stack ATOM Matrix](https://docs.m5stack.com/en/core/ATOM%20Matrix)
(ESP32, 5×5 RGB LEDs).

The grid shows the **current hour** (12-hour clock), colored by the rate period:

| Color | Period | When |
|---|---|---|
| Green | Super off-peak | Every day 12am–6am; weekdays also 10am–2pm; weekends and SDG&E holidays 12am–2pm |
| Amber | Off-peak | The rest |
| Red | On-peak | Every day 4pm–9pm |

Hours 1–9 are a centered 3×5 digit; 10–12 are a thin "1" in the left column plus a
3×5 digit. The ATOM gets the time over NTP (Pacific time, DST built in) and works out
the period and SDG&E's 8 holidays itself: no server, no account, just Wi-Fi.

> Rates as published on sdge.com in November 2026, when the weekday 10am–2pm
> super-off-peak window became year-round. Tariffs change; check yours.

## Build and flash

Needs [PlatformIO](https://platformio.org/) (`pipx install platformio` or
`uv tool install platformio`).

```bash
pio run -e atom -t upload     # build + flash (ATOM on USB)
pio test -e native            # rate/holiday, glyph and color tests on the host
```

## Use

- **Wi-Fi setup:** with no saved network the grid turns purple and the ATOM opens a
  `RateLight-setup` network. Join it from a phone and pick your Wi-Fi (via
  [WiFiManager](https://github.com/tzapu/WiFiManager); credentials stay on the device).
  A blinking blue dot means it's waiting for the time.
- **Button** (the whole LED face): a short press cycles three brightness levels. Hold it
  3 s to forget Wi-Fi.
- **Serial (115200):** logs the time and period once a minute, to check the clock.
- **Orientation:** set `kRotation` in `src/main.cpp` (quarter turns clockwise).

## Notes

- **Colors:** `lib/palette/` scales each color itself with rounding. FastLED's global
  brightness truncated amber's green at the dimmest level, so it looked red. Brightness
  tops out at 20/255: M5Stack warns the Matrix overheats above that.
- **Calibrating colors by eye:** `pio run -e calibrate -t upload` shows red | amber | green
  columns. Send `a R G B`, `r R G B`, `g R G B` or `l N` (level 1–20) over serial at
  115200 to retune live.
- **Holidays:** `lib/tou/` computes them. Per SDG&E's Electric Rule 1, a holiday on a
  Sunday is observed the following Monday; one on a Saturday is not moved to Friday. `uv run tools/gen_holidays.py` regenerates
  `test/test_tou/expected_holidays.h` from [python-holidays](https://github.com/vacanza/holidays);
  the native test checks every day from 2024 to 2040 against it.

## License

MIT, see [LICENSE](LICENSE).
