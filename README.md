# Radium 2

**A radium dial watchface for Pebble — glowing tick marks, clean geometry, and a hidden clock.**

---

> **Technical contributors and AI collaborators:** Read [`PROJECT_CONTEXT.md`](./PROJECT_CONTEXT.md) before making any code changes. It contains the authoritative architecture, constants, platform table, build rules, and known traps for this project.

**Status:** v2.3.1 is live on the Pebble App Store and the Rebble App Store (links under [Store](#store)). v2.4 is in development on `main` (see [In development](#in-development-v24)).

---

## The idea

Old radium dial watches are beautiful objects. The hour and minute markings glow independently of the hands, giving you a sense of time without needing to parse a needle position. Radium 2 brings that idea to Pebble: the right half of the screen fills with minute ticks, the left half with hour blocks, a thin outer ring tracks battery and steps — and in the center, optionally, a clean digital readout.

The face works on two levels. With the overlay on, it reads like a normal watchface: time, date, day. Shake it, and the overlay disappears to reveal the full radial display — a pure starburst of glowing geometry that tells time in a completely different way. Shake again to bring it back. (That is Shake mode, the default. 1 min, an option since v2.4, shows the starburst at rest and the time and info lines for a minute when the face opens and after each shake.)

---

## Features (v2.3.1, live)

- **Radial time display** — right half: 60 minute ticks in groups of 5. Left half: 12 hour blocks (or 24 in 24h mode, each block split in two)
- **Overlay modes** — Always On, Shake, 1 min auto-hide, or Always Off (pure art mode)
- **4 configurable info lines** — Day, Date, Day+Date, Steps, Distance, Calories, Temp °F, Temp °C, Battery, Bluetooth status, Heart rate, Sunrise, Sunset, Daylight duration, or None
- **Sunrise & Sunset ring** — outer ring tracks daylight remaining and time until sunrise instead of steps and battery; stays alive on cached data if the phone disconnects
- **Live weather** — current conditions from Open-Meteo via phone, displayed with a custom icon
- **Outer ring** — battery level on the right, step count on the left, both filling from 6 o'clock toward 12
- **Leading tick highlights** — current hour and minute ticks glow brighter, independently colorable
- **Charging indicator** — battery icon swaps to a lightning bolt when on the charger
- **Bluetooth alert** — double vibration when the phone connection is lost (switch "Buzz on Bluetooth loss", on by default; never during Quiet Time); the Bluetooth info line, if chosen, shows the BT rune
- **Heart rate** — live BPM on the Pebble Time 2 and Pebble 2 HR (the only models with the sensor)
- **24h support** — each hour slot splits into two segments with a gap between
- **17 independently configurable color slots**
- **40 presets** in five rows (Dark, Dark+, Light, Color, Special); v2.4 narrows these to 32 (see below)
- **B&W support** with optional invert toggle
- **All 7 platforms** — Aplite, Basalt, Chalk, Diorite, Emery, Flint, Gabbro

## In development (v2.4)

Not yet released; not yet device-tested.

- **Three overlay sizes** (Pebble Time 2 and Pebble Round 2) — Small, Medium (the old "large") and a new Large with the biggest system time font
- **Overlay polish** — 60 / 70 / 90 px circles (Small / Medium / Large), TallBoy's icon set and spacing, and a bold time font on Small only (Medium and Large use the regular cuts)
- **New info lines** — UV index, air quality (US AQI), step pace %, typical steps, day/night left (daylight remaining / time to sunrise), sleep
- **Live preview** — the settings page shows the face at the top, drawn by the face's own code, and redraws it as you change things (sample data; see `tools/preview/README.md`)
- **Pace on the outer ring** — optionally color the steps arc by how you are pacing against a typical day (red → orange → yellow → green → blue → violet → magenta), and optionally show a marker where a typical day would have put you, in a color you choose (Colors → Lit → Outer Ring). The ring still fills by your step goal
- **Battery ring colors** (color watches, on by default since 2026-12-09) — optionally color the battery ring red / yellow / green by charge level (≤20% / ≤50% / above), with darker shades on light themes. Recolors only the lit part of the battery ring; the unfilled track keeps the theme's color
- **Per-platform ring and gap** — Pebble Round 2 8 px ring / 6 px gap (Large overlay is the default there); Pebble Time 2 6 / 4; Pebble Time Round and the 144×168 watches 4 / 3. The 144×168 watches offer the Small overlay only
- **Info lines that fit** — every info line has up to four forms, longest first, and the face draws the longest one that fits the overlay circle at that line (WEDNESDAY, then WED; 100F · UV 11 · AQI 42, then 100F · UV 11, then 100F). Lines that already fit look the same
- **Same info options as TallBoy** — one grouped list with the same names (Time & date, Activity, Body, Weather & air, Sun & light, Combos, Device), and on the inner lines an extra, "+ if there's room": a second related reading, like steps with pace, that joins the line when both fit the circle and drops when they don't. A few combos that shrink as a whole stay single options (Temp · UV · AQI, Sunrise · sunset, Active · resting cal). Weather, Typical day and Total calories are options too. Options a watch can't show (heart rate without a sensor, health on the original Pebble) are left out
- **Units** — °F or °C and miles or km are settings of their own (Info Lines section); the old Temp (C) choice carries over
- **Outer ring choice** — Steps & Battery or Sunrise & Sunset, in the Outer Ring section, as in v2.3.1
- **Settings page** — laid out like TallBoy's, from a shared kit, in a radium-dial theme; Show reads On / Off / Shake / 1 min
- **32 color presets and a new default** — four rows (Dark, Light, Color, Special) in spectrum order. The default is Radium: green hours, cyan minutes, white tips; the old all-green look is the Classic preset. Unlit tracks are kept at strong contrast from lit for e-paper
- **"1 min" mode** — the full starburst at rest, the time and info lines for a minute after a shake (Shake stays the default)
- **Launch** — the face opens on an empty dial when you pick it in the watchface list or open it from the phone, then fills once, everything moving clockwise and staggered like Bar Graph's: the unlit ticks first (0 to 0.6 s), then the lit hours, minutes and steps, with battery or daylight draining from full to their level (0.4 to 1.0 s); then the info circle grows in (0.4 s), 1.4 s in all, at a flat speed and 20 frames a second. Coming back to it (from the menu, Timeline or an app), the unlit ticks are already there and ride in with the watch's own opening animation, and only the lit parts fill (0 to 0.6 s) before the circle, 1.0 s in all. Either way the timing starts when the watch says the face has landed, timed by the clock, so the same on every watch
- **Four info lines by default** — temperature, day and date, typical steps and steps (battery and the Bluetooth rune on the original Pebble)
- **"08:04" or "8:04"** — 12-hour time with or without the leading zero (on by default); the choice is hidden when the watch is set to 24-hour
- **Black-and-white 24h** — each two-hour slot is cut in two, one half per hour, as on color watches
- **Lost-phone mark dropped** — the floating rune is gone; choose the Bluetooth info line to see it
- **Round-screen Quick View** — on round watches the face stays put and Quick View simply covers it
- **Fixes** — large-overlay option on the Pebble Round 2, aplite settings page, Sunrise & Sunset ring fallback

Weather, UV and air quality data from Open-Meteo. Air quality data is CAMS ENSEMBLE (Copernicus Atmosphere Monitoring Service) via Open-Meteo.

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

- **Right half (12→6 o'clock):** minutes, filling clockwise from the top — each group of 5 ticks = one 5-minute block
- **Left half (6→12 o'clock):** hours, filling clockwise from the bottom — each block = 1 hour
- **Outer ring right:** battery, filling up from 6 toward 12
- **Outer ring left:** steps toward daily goal, filling up from 6 toward 12
- **Center:** configurable info lines and time, with optional overlay circle

---

## Overlay modes

The settings page calls these On, Off, Shake and 1 min (before v2.4: Always On, Always Off, Shake, 1 min auto-hide).

| Mode | Behavior |
|---|---|
| On | Overlay always visible |
| Shake | Starts visible; shake toggles. Resets to visible on reboot |
| 1 min | Shows for a minute when the face opens; then shake to show it again, and it hides after 60 seconds |
| Off | Pure art mode — full starburst, no center hole |

---

## Permissions

The Pebble phone app asks for these when the face is installed. It has no place for a note on each, so this is what they are for:

- **Health:** steps, distance, calories, heart rate and sleep for the info lines and the pace ring. Read on the watch.
- **Location:** weather, UV, air quality, sunrise and sunset. Only a position rounded to two decimals (about 1 km) is sent to Open-Meteo, about every 30 minutes.
- **Internet:** Open-Meteo only (`api.open-meteo.com` and `air-quality-api.open-meteo.com`), declared that narrowly in the manifest. No account, ads or tracking.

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

Sterling Ely designed Radium in 2015 and has been its designer from the start. Mathew Reiss and MicroByte built the original from his design, and in 2026 Sterling and Claude rebuilt, updated and improved it as Radium 2. Thank you, Mathew and MicroByte.

- **December 2015 — design (Sterling Ely):** begun the night of December 3 for the Pebble Time Round, a radial bar graph whose wedges encode time, battery and steps. Posted on December 9 as "Watchface Design Concept: "Radium" Radial Bar Graph" on the Pebble Forums and Reddit, asking developers to help build it. Sterling presented it at the first Pebble LA meetup on December 10.
- **December 2015 — prototype (Mathew Reiss):** built the same afternoon it was posted, December 9: [MathewReiss/radium](https://github.com/MathewReiss/radium). This repository is a fork of it, and the prototype's seven commits are kept in its history.
- **December 2015 – December 2016 — implementation (MicroByte):** MicroByte carried the build forward from December 2015, with Sterling reviewing it, and released Radium v1.0 for Pebble Time and Time Round on December 9, 2016, a year to the day after the concept post. MicroByte's source code has not been published; the only public Radium code from that era is Mathew Reiss's prototype.
- **The original is still listed:** [Pebble App Store](https://apps.repebble.com/radium_584b212dce45dc907d00008f) · [Rebble App Store](https://apps.rebble.io/en_US/application/584b212dce45dc907d00008f).
- **February–March 2026 — Radium 2 (Sterling Ely and Claude):** the rebuild started on February 28; v2.1, the first public release, came on March 11 for all seven platforms. Sterling designed and directed; Claude implemented.
- **March–May 2026:** v2.2 (March 31: info lines, weather), v2.3 (April 14: the Sunrise & Sunset ring), v2.3.1 (May 24), the live version.
- **October–December 2026:** v2.4 work, unreleased: three overlay sizes, UV, air quality and pace, info lines shared with TallBoy, the 32 shared presets, the launch animation, installs from the phone, and a live preview on the settings page.

The full dated timeline, with where each date comes from, is in [docs/timeline.md](docs/timeline.md).

---

## Store

Radium 2:

- **Pebble App Store:** https://apps.repebble.com/radium-2-radial-bar-graph_69a6531826cc4f0009c65926
- **Rebble App Store:** https://apps.rebble.io/en_US/application/69a6531826cc4f0009c65926

The original Radium (MicroByte, 2016):

- **Pebble App Store:** https://apps.repebble.com/radium_584b212dce45dc907d00008f
- **Rebble App Store:** https://apps.rebble.io/en_US/application/584b212dce45dc907d00008f

---

## Releasing

How a release is made: [`docs/RELEASING.md`](docs/RELEASING.md).

## Building

Built with the Pebble SDK or CloudPebble. No external dependencies. The December 2026 build fix (`wscript`, manifest permissions) was checked on SDK 4.47.3 (source-built) for all seven platforms; see `PROJECT_CONTEXT.md` for what has and has not been run on a device.

For how the info lines are measured and fitted, see `docs/info-line-audit.md` and `docs/info-line-curation-plan.md`. `PROJECT_CONTEXT.md` is the rebuild-grade technical record.

```
pebble build
pebble install --emulator basalt
```

Source files:
- `src/c/main.c` — all drawing, event handling, settings, health, weather and air-quality display
- `src/pkjs/config.js` — config page (data URL)
- `src/pkjs/index.js` — PebbleKit JS: platform detection, settings relay, weather / UV / air-quality / solar fetch
- `package.json` — message keys, target platforms, version

---

## License

Copyright © 2026 Sterling Ely.

- **Code** (the C and JavaScript source and the build files) is licensed under the GNU General Public License, version 3 or (at your option) any later version. The full text is in [`LICENSE`](LICENSE).
- **Images and written material** (icons, screenshots and the Markdown documents) are licensed under [Creative Commons Attribution-ShareAlike 4.0 International](https://creativecommons.org/licenses/by-sa/4.0/) (CC BY-SA 4.0).

Both licenses let anyone share and adapt the work, as long as they credit the author and release their version under the same terms.

Radium 2 grew out of Mathew Reiss's 2015 Radium prototype (see "History and credits"), which was published without a license. Radium 2 is a full rewrite: none of the prototype's code, beyond a few standard Pebble boilerplate lines, or its bundled fonts are in this repository.
