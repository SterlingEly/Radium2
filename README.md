# Radium 2

**A radium dial watchface for Pebble — glowing tick marks, clean geometry, and a hidden clock.**

---

> **Technical contributors and AI collaborators:** Read [`PROJECT_CONTEXT.md`](./PROJECT_CONTEXT.md) before making any code changes. It contains the authoritative architecture, constants, platform table, build rules, and known traps for this project.

**Status:** v2.3.1 is live on the Rebble and Repebble stores. v2.4 is in development on `master` (see [In development](#in-development-v24)).

---

## The idea

Old radium dial watches are beautiful objects. The hour and minute markings glow independently of the hands, giving you a sense of time without needing to parse a needle position. Radium 2 brings that idea to Pebble: the right half of the screen fills with minute ticks, the left half with hour blocks, a thin outer ring tracks battery and steps — and in the center, optionally, a clean digital readout.

The face works on two levels. With the overlay on, it reads like a normal watchface: time, date, day. Shake it, and the overlay disappears to reveal the full radial display — a pure starburst of glowing geometry that tells time in a completely different way. Shake again to bring it back.

---

## Features (v2.3.1, live)

- **Radial time display** — right half: 60 minute ticks in groups of 5. Left half: 12 hour blocks (or 24 in 24h mode, each block split in two)
- **Overlay modes** — Always On, Shake, 1 min auto-hide, or Always Off (pure art mode)
- **4 configurable info lines** — Day, Date, Day+Date, Steps, Distance, Calories, Temp °F, Temp °C, Battery, Bluetooth status, Heart rate, Sunrise, Sunset, Daylight duration, or None
- **Solar Ring mode** — outer ring tracks daylight remaining and time until sunrise instead of steps and battery; stays alive on cached data if the phone disconnects
- **Live weather** — current conditions from Open-Meteo via phone, displayed with a custom icon
- **Outer ring** — battery level on the right, step count on the left, both filling from 6 o'clock toward 12
- **Leading tick highlights** — current hour and minute ticks glow brighter, independently colorable
- **Charging indicator** — battery icon swaps to a lightning bolt when on the charger
- **Bluetooth alert** — BT rune appears when phone connection is lost, with a double vibration
- **Heart rate** — live BPM on supported models
- **24h support** — each hour slot splits into two segments with a gap between
- **17 independently configurable color slots**
- **40 presets** in five rows (Dark, Dark+, Light, Color, Special)
- **B&W support** with optional invert toggle
- **All 7 platforms** — Aplite, Basalt, Chalk, Diorite, Emery, Flint, Gabbro

## In development (v2.4)

Not released. Sterling visually reviewed earlier overlay/ring iterations on Pebble Round 2; the current development build still needs complete device and phone validation.

- **Three overlay sizes** (Pebble Time 2 and Pebble Round 2) — Small, Medium (the old "large") and a new Large with the biggest system time font
- **Compact-layout polish** — 144×168 rectangular watches use the Small overlay in the current code. Wider info lines can switch to shorter text or a smaller font to fit without changing the clock size.
- **Overlay polish** — 60 / 70 / 90 px circles (Small / Medium / Large), TallBoy's icon set and spacing, and a bold time font on Small only (Medium and Large use the regular cuts)
- **New info lines** — UV index, air quality (US AQI), step pace %, typical steps, light left (daylight remaining / time to sunrise), sleep
- **Pace on the outer ring** — optionally color the steps arc by how you are pacing against a typical day (red → orange → yellow → green → blue → violet → magenta), and optionally show a marker where a typical day would have put you, in a color you choose (Colors → Lit → Outer Ring). The ring still fills by your step goal
- **Battery ring colors** (color watches, off by default) — optionally color the battery ring red / yellow / green by charge level (≤20% / ≤50% / above), with darker colors and a pale track on light themes. Affects the ring only
- **Bolder ring on the Pebble Round 2** — 8 px ring with a 6 px gap before the ticks (other watches keep 6 px / 2 px), and the Large overlay is the default there
- **Round-screen Quick View** — on round watches the face stays put and Quick View simply covers it
- **Fixes** — large-overlay option on the Pebble Round 2, aplite settings page, solar ring fallback

Air-quality data is CAMS ENSEMBLE data via Open-Meteo.

---

## Reading the face

```
         12
    ███░░░░░░░░░
  █               ░
 █    WEDNESDAY    ░
 █     10:42       ░
 █     MAR 09      ░
  █               ░
    ░░░████████
         6
```

- **Right half:** minutes, filling clockwise from the top toward the bottom — each group of 5 ticks = one 5-minute block
- **Left half:** hours, filling clockwise from the bottom toward the top — each block = 1 hour
- **Outer ring right:** battery, filling up from 6 toward 12
- **Outer ring left:** steps toward daily goal, filling up from 6 toward 12
- **Center:** configurable info lines and time, with optional overlay circle

---

## Overlay modes

| Mode | Behavior |
|---|---|
| Always On | Overlay always visible |
| Shake | Starts visible; shake toggles. Resets to visible on reboot |
| 1 min | Shake to show; auto-hides after 60 seconds |
| Always Off | Pure art mode — full starburst, no center hole |

---

## Platforms

| Platform | Watch | Screen | Notes |
|---|---|---|---|
| Aplite | Pebble Classic, Steel | 144×168 B&W | |
| Basalt | Pebble Time | 144×168 color | |
| Chalk | Pebble Time Round | 180×180 color | Round |
| Diorite | Pebble 2 (SE and HR) | 144×168 B&W | Heart rate on the HR model |
| Emery | Pebble Time 2 | 200×228 color | Heart rate; Medium overlay default, Large available in v2.4 |
| Flint | Pebble 2 Duo | 144×168 B&W | |
| Gabbro | Pebble Round 2 | 260×260 color | Round; Medium overlay in v2.3.1, Large is the default in v2.4 |

---

## History and credits

**~2015 — Original design (Sterling Ely)**
The concept was designed for the Pebble Time Round: a radial bar graph where filled wedge segments encode time, battery, and steps — readable as pure geometry without a digital readout.

**December 2015 — Prototype (MathewReiss)**
GitHub: [MathewReiss/radium](https://github.com/MathewReiss/radium)

**December 2016 — v1.0 release (MicroByte)**  
Original Radium: [Repebble](https://apps.repebble.com/en_US/application/584b212dce45dc907d00008f) · [Rebble](https://apps.rebble.io/en_US/application/584b212dce45dc907d00008f)

**March 2026 — Radium 2 (Sterling Ely and Claude)**
Full rebuild for all modern Pebble platforms. Adds color customization, 40 presets, 24h mode, 4 configurable info lines, live weather, solar ring, and health metrics.

---

## Store

- **Rebble:** https://apps.rebble.io/en_US/application/69a6531826cc4f0009c65926
- **Repebble:** https://apps.repebble.com/radium-2_69a6531826cc4f0009c65926

---

## Building

Build with the [Pebble SDK](https://developer.repebble.com/sdk/) or CloudPebble. There are no third-party code dependencies; weather, solar and air-quality readings need a paired phone with location and network access.

```
pebble build
pebble install --emulator basalt  # compact rectangular layout
pebble install --emulator gabbro  # large round layout
node tests/pkjs.js                # phone-side settings/data regression fixtures
```

Source files:
- `src/c/main.c` — all drawing, event handling, settings, health, weather and air-quality display
- `src/pkjs/config.js` — config page (data URL)
- `src/pkjs/index.js` — PebbleKit JS: platform detection, settings relay, weather / UV / air-quality / solar fetch
- `package.json` — message keys, target platforms, version

---

## License

MIT
