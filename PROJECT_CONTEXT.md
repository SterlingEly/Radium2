# Radium 2 — Project Context

**This is the authoritative technical continuity document for this repository.**
Read this before making any code changes.

---

## Purpose

Radium 2 is a Pebble watchface built around a radial bar graph concept. The entire screen is a starburst of wedge-shaped tick marks radiating from center — minutes on the right half (filling clockwise from 12 o'clock), hours on the left half (filling clockwise from 6 o'clock). An optional center overlay shows digital time and up to four configurable info lines. A Sunrise & Sunset ring (called the solar ring in the code) tracks daylight instead of steps and battery.

Sterling Ely designed Radium in December 2015 and is its designer throughout. The original was built from his design by Mathew Reiss (prototype, December 2015) and MicroByte (v1.0, December 2016); see "Timeline and predecessors" below. Radium 2 is a from-scratch rebuild by Sterling Ely and Claude (2026), targeting all seven Pebble platforms.

---

## Timeline and predecessors

Sterling Ely is Radium's designer, from the 2015 original on. Main milestones (the full dated timeline, with sources, is in `docs/timeline.md`; the README's "History and credits" has the same list):

| When | What |
|---|---|
| night of 3 December 2015 | Sterling starts the design for the Pebble Time Round. |
| 9 December 2015 | Concept posted on the Pebble Forums and Reddit; Mathew Reiss builds a prototype that afternoon: [MathewReiss/radium](https://github.com/MathewReiss/radium), which this repository forks. |
| 10 December 2015 | Sterling presents it at the first Pebble LA meetup. |
| December 2015 – May 2016 | MicroByte carries the build forward, with Sterling reviewing it. |
| 9 December 2016 | Radium v1.0 released by MicroByte (source not published). |
| 28 February 2026 | Radium 2 rebuild starts (Sterling Ely and Claude). |
| 11 March 2026 | v2.1, first public release; then v2.2 (March 31), v2.3 (April 14), v2.3.1 (May 24, live). |
| October – December 2026 | v2.4 work (unreleased); builds 1–18 from December 21. |

The original is still listed: [Pebble App Store](https://apps.repebble.com/radium_584b212dce45dc907d00008f) · [Rebble App Store](https://apps.rebble.io/en_US/application/584b212dce45dc907d00008f). The store listing thanks Mathew Reiss and MicroByte and links it.

## Current Status

**LIVE** — update as work progresses.

| | |
|---|---|
| Live (public) version | v2.3.1 |
| Store (Pebble App Store) | https://apps.repebble.com/radium-2-radial-bar-graph_69a6531826cc4f0009c65926 (older routes that reach the same listing: https://apps.repebble.com/radium-2_69a6531826cc4f0009c65926 and https://apps.repebble.com/69a6531826cc4f0009c65926) |
| Store (Rebble App Store) | https://apps.rebble.io/en_US/application/69a6531826cc4f0009c65926 |
| Predecessor: original Radium (MicroByte, 2016) | Pebble App Store https://apps.repebble.com/radium_584b212dce45dc907d00008f · Rebble App Store https://apps.rebble.io/en_US/application/584b212dce45dc907d00008f · source not public (see Related Projects) |
| Repo | https://github.com/SterlingEly/Radium2 (branch: `main`; renamed from `master` by Sterling on 2026-12-31, so older entries below say `master`) |
| Next public version | **v2.4** — unreleased; `main` holds internal v2.34 (build 29). Builds 9 to 29 were made on the side branch `claude/project-thread-30dkkr` and merged into the default branch (then `master`, now `main`) on 2026-12-31 on Sterling's word ("Yes, merge all three"); the build table's "Side branch" notes describe where each was built. |
| GitHub releases | v2.1, v2.2, v2.3, v2.3.1 (v2.3.1 release created 2026-09-28 on commit `91eda9f`) |

### Versions and test builds (Sterling's rule, 2026-12-21)

- **Public version** changes only when Sterling puts a new version in the store. The store has v2.3.1 (checked by Sterling 2026-12-21), so the next release is **2.4** (Sterling may skip to 2.5 given how much changed; his call).
- **Internal version** is the development checkpoint and moves with the work (commits), so it runs ahead of the public number. Both are tracked and both can be referred to. Internal is now **v2.37** (2027-01-01, settings page switches fixed, build 31; v2.36 2027-01-01, the line under the name on the settings page, build 30; v2.35 2027-01-01, self review before round 3; v2.34 2026-12-31, package without the phone-code source map, preview; v2.33 2026-12-31, 20 fps launch frames, preview; v2.32 earlier that day, launch frames draw only what changed, 30 fps, preview; v2.31 earlier that day, 0.6 s laps, preview; v2.30 earlier that day, flat-speed fills, preview; v2.29 earlier that day, fresh-launch and coming-back intros split by launch reason, 0.8 s cycles, preview; v2.28 earlier that day, unlit pre-loaded and started on the landed signal, preview to compare; v2.27 earlier that day, launch starts on the landed signal, from black, preview; v2.26 on 2026-12-30, unlit parts pre-loaded, only the lit parts fill, preview to compare; v2.25 earlier that day, 0.25 s empty dial, preview; v2.24 on 2026-12-29, 0.2 s empty dial before the launch, preview; v2.23 on 2026-12-28, gentler ease-out and rounded lit units, preview; v2.22 earlier that day, staggered launch, 0.75 s fills overlapping 0.25 s, preview; v2.21 earlier that day, 0.1 s hold and 1 s fill, no slivers, preview; v2.20 earlier that day, 0.3 s hold, battery drains again, all clockwise, preview; v2.19 earlier that day, the launch fills once, preview; v2.18 on 2026-12-25, preview sample weather, preview; v2.17 on 2026-12-24, live preview on the settings page, preview; v2.16 earlier that day, main plus extra on the inner lines, preview; v2.15 earlier that day,2026-12-24, intro laps at a steady pace, preview; v2.14 on 2026-12-23, smoother info circle, preview; v2.13 on 2026-12-22, each tick drawn once on round watches; v2.12 earlier that day, lighter info circle frames; v2.11 earlier that day, slower info pop; v2.10 earlier that day, permissions explained, rounded position for weather; v2.9 earlier that day, Time section moved lower in the settings; v2.8 earlier that day, leading zero switch and picker headings; v2.7 earlier that day, settings kit 8; v2.6 on 2026-12-21; it was v2.5 (the 2026-10-14 overlay-pass label in main.c) before the December work was counted).
- **Test builds** handed over for watch testing are numbered per face, starting at 1, and named `Radium 2 - v2.4 - int v<internal> - build N - <commit>.pbw`. Add a row here for every build handed over.
- **Previews and mockups use 12-hour time** (Sterling, 2026-12-23: "I meant when you do proviews and mockups"): the face itself follows the watch's 12/24-hour setting and keeps doing so, but screenshots, comparison images and store art default to 12-hour. The emulator starts in 24-hour: run `pebble emu-time-format --format 12h` for each platform before shooting.

| Build | Date | Public / internal | Commit | Notes |
|---|---|---|---|---|
| 1 | 2026-12-21 | v2.4 / v2.6 | `a7b7cd2` | First build installed on the watch from the phone. |
| 2 | 2026-12-22 | v2.4 / v2.7 | `a20279b` | Settings kit 8: presets four across, color tree with +/- boxes on the left and group lines. |
| 3 | 2026-12-22 | v2.4 / v2.8 | `ece30b4` | Leading zero is one switch; info line picker headings keep only the leading rule. |
| 4 | 2026-12-22 | v2.4 / v2.9 | `81f2d9e` | Time section (Leading zero) moved down, just above Alerts. |
| 5 | 2026-12-22 | v2.4 / v2.10 | `fd9d335` | Open-Meteo gets a rounded position (about 1 km); permissions explained in the listing and README. |
| 6 | 2026-12-22 | v2.4 / v2.11 | `2486cbf` | Info pop 0.4 s (was 0.35 s). |
| 7 | 2026-12-22 | v2.4 / v2.12 | `3b55b69` | Info circle frames copy whole rows instead of single pixels (smoother pop on Round 2). |
| 8 | 2026-12-22 | v2.4 / v2.13 | `f0c0a34` | Round: each tick drawn once a frame (lighter launch laps; same pixels). |
| 9 | 2026-12-23 | v2.4 / v2.14 | `b6c42d6` | Preview: info circle frames draw only the circle (about 12 frames a pop instead of 3 or 4). Side branch, not master, until Sterling's go. |
| 10 | 2026-12-24 | v2.4 / v2.15 | `7d27bc5` | Preview: intro laps at a steady 10 frames a second (slower steady pace where a watch can't keep up). Side branch. |
| 11 | 2026-12-24 | v2.4 / v2.16 | `37a8ebd` | Preview: main plus extra on lines 2 and 3 ("+ if there's room"), settings kit 10; nine combos split into a value and an extra. Side branch. |
| 12 | 2026-12-24 | v2.4 / v2.17 | `d5c9b37` | Preview: live preview at the top of the settings page, all seven watches (tools/preview, shared with TallBoy and Bar Graph). Side branch. |
| 13 | 2026-12-25 | v2.4 / v2.18 | `28b8644` | Preview: sample weather is clear, so the Weather line's fit matches the watch. Side branch. |
| 14 | 2026-12-28 | v2.4 / v2.19 | `684f203` | Preview: the launch fills once, unlit with lit, 1.2 s (was 3.25 s with two laps); fixes the Time and Time Round reset when the info lines first draw. Side branch. |
| 15 | 2026-12-28 | v2.4 / v2.20 | `747e4ff` | Preview: 0.3 s hold on the empty dial (1.5 s in all); battery and daylight drain from full again; every edge moves clockwise. Side branch. |
| 16 | 2026-12-28 | v2.4 / v2.21 | `465d2d3` | Preview: 0.1 s on the empty dial, 1 s fill (1.5 s in all); no dark slivers on the empty dial. Side branch. |
| 17 | 2026-12-28 | v2.4 / v2.22 | `e98081e` | Preview: staggered launch, each fill 0.75 s overlapping 0.25 s (unlit 0.1–0.85 s, lit 0.6–1.35 s), 1.75 s with the pop. Side branch. |
| 18 | 2026-12-28 | v2.4 / v2.23 | `4eda1d3` | Preview: gentler ease-out and rounded lit hours and minutes, so the last hour lands before the info circle, not with it. Side branch. |
| 19 | 2026-12-29 | v2.4 / v2.24 | `1c84e4b` | Preview: 0.2 s empty dial before the launch (was 0.1 s), so the watch's opening animation no longer hides half the unlit fill. Side branch. |
| 20 | 2026-12-30 | v2.4 / v2.25 | `fb80930` | Preview: 0.25 s empty dial before the launch (was 0.2 s); 1.9 s launch. Side branch. |
| 21 | 2026-12-30 | v2.4 / v2.26 | `0e07779` | Preview to compare with build 20: unlit parts whole from the first frame (they ride in with the watch's opening animation), 0.25 s still, then only the lit parts fill; 1.4 s launch (`LAUNCH_PRELOAD_UNLIT 1`). Side branch. |
| 22 | 2026-12-31 | v2.4 / v2.27 | `429c048` | Preview: launch clock starts when the watch says the face has landed (focus signal), no hold; everything from black, staggered, 1.65 s after landing. Side branch. |
| 23 | 2026-12-31 | v2.4 / v2.28 | `a75cd51` | Preview to compare with build 22: started on the landed signal, unlit parts pre-loaded (they ride in with the watch's opening animation), then only the lit parts fill; 1.15 s from landing (`LAUNCH_PRELOAD_UNLIT 1`). Side branch. |
| 24 | 2026-12-31 | v2.4 / v2.29 | `84a361e` | Preview: intro split by launch reason. Fresh (watchface list, phone): from black, unlit 0-0.8 s, lit 0.6-1.4 s, pop, 1.8 s. Otherwise: unlit pre-loaded, lit 0-0.8 s, pop, 1.2 s. Both start on the landed signal. Side branch. |
| 25 | 2026-12-31 | v2.4 / v2.30 | `5acf44a` | Preview: build 24's split intro with flat-speed fills (no ease-out). Side branch. |
| 26 | 2026-12-31 | v2.4 / v2.31 | `4651bb8` | Preview: 0.6 s laps with 0.2 s overlap at flat speed; fresh launch 1.4 s, coming back 1.0 s. Side branch. |
| 27 | 2026-12-31 | v2.4 / v2.32 | `603681a` | Preview: each launch fill frame draws only what changed (IncrState in main.c), 30 fps pace; Round 2 emulator 15-30 ms a frame (was 80-170). Same timing as build 26. Side branch. |
| 28 | 2026-12-31 | v2.4 / v2.33 | `f61c379` | Preview: launch fill at 20 fps (50 ms), late only past half a step; still drawing only what changed. Side branch. |
| 29 | 2026-12-31 | v2.4 / v2.34 | `d0a712f` | Preview: the .pbw leaves out the phone code's source map (0.67 MB, was 1.1); one shadowed name renamed in the info line fit. Same face. Side branch. |
| 30 | 2027-01-01 | v2.4 / v2.36 | `26409df` | Self review before round 3 and the settings page's line under the name (kit 11). Watch face unchanged apart from the cleanup in the CHANGELOG. |
| 31 | 2027-01-01 | v2.4 / v2.37 | `255774f` | Settings page: switches keep their 44 px size (kit 12). Watch face unchanged. |

### Versioning rule
Sterling increments the version number **only on official store releases.** Everything on `main` after v2.3.1 is "v2.4 (unreleased)" regardless of how many internal iterations it took. `package.json` still says `2.3.0` (it lags the live v2.3.1) — set it to the real number when v2.4 ships.

### v2.4 (unreleased) — on main; built, not fully device-tested
`main` builds for all seven platforms with SDK 4.47.3 and renders correctly in the emulator, with and without Timeline Quick View (2026-12-03). The items below were written 2026-10-13 and 2026-10-14 without a build; treat each item as unverified until Sterling has run it on a watch. (Sterling began testing the Round 2 / Time 2 builds on the evening of 2026-10-13; results not yet recorded here, except where noted.)

**Settings page and default (2026-12-04, at Sterling's request).** Sterling (2026-12-04): the faces' settings pages should share layout and options "like the siblings they are", themed per face ("radium's settings pages echo the namesake of old school radium watches"); the default for all faces is "the '1 min' setting that defaults to the art/full time at rest and then pulls up the detailed info line views for 1 min upon a shake".
- `config.js` is built on `src/pkjs/settings_kit.js` (shared with TallBoy, Bar Graph 2 and Monogram; identical copies, kit version in its header, now 2). The kit holds the info-line catalog and picker, the page building blocks, the color picker with its cascading group swatches, and the 32 color presets every face shares (`THEMES`, named for Radium's slots); `config.js` takes the presets from it as they are, and keeps the color tree and the Radium sections. Section order: Info Display, Info Lines (+ units), Presets, Colors (Display on black & white), Outer Ring, Health. Theme: dark dial, pale green lume (#aaffaa), aged-lume headings.
- Show labels: On / Off / Shake / 1 min (values unchanged: 0 on, 1 off, 2 shake, 3 one minute).
- Default `OverlayMode` was `OVERLAY_AUTO` ("1 min") in `prv_default_settings` and pre-checked on the page (it was `OVERLAY_SHAKE`). Saved settings keep their value. **Back to `OVERLAY_SHAKE` on 2026-12-10** (Sterling: "1 min" "reads as a bug if you don't know what's up"; the info overlay is on after the launch).
- Overlay size on the page: emery and gabbro offer Small / Medium / Large; chalk offers Small (default) / Medium, keyed on the SDK platform name (`watchPlatform`), since `index.js` passes chalk as `'color'`. The 144x168 rects offer none (the watch draws Small only).
- Values a page doesn't show are sent back as saved (InvertBW on color watches; the pace marker color and battery override are left out on black & white).
- Checked with a page-regression harness (jsdom): 96 cases of saved settings × platform, old page against new; the only difference is the new default when nothing was saved. `node tests/pkjs.test.js` passes.

**Launch animation, single fill (2026-12-28, build 14, preview).** Sterling, after wearing the lapping intro: "the initial fill reads well and then the fast lap spins after just kinda read as blinking… So maybe it should just fill once and stop… but much like bar graph, I think the unlit parts should fill the same way"; the fill should be one to two times the info pop, "making the total radium intro 1-1.5 sec". Now: the face opens empty; over `LAUNCH_T_FILL` (800 ms) every part fills clockwise from where it starts on Bar Graph's cubic ease-out, so all land on one frame: the unlit ticks sweep the whole half (minutes from 12, hours from 6), the lit ticks cover only their share, and each ring half's unlit track sweeps out from its fill's start (battery, daylight and steps from 6, night from 12) while the fill grows to its value (build 14 only; see build 15 below). Then the 400 ms info pop: 1.2 s in all (build 14), 1.5 s from build 15, which adds `LAUNCH_T_HOLD` (300 ms on the empty dial; Sterling: "Add the 0.3 s hold") and puts battery, daylight and night back to draining from full over their whole unlit track (Sterling, of build 14: "The battery fills in the wrong direction now. That was not supposed to change"). **Rule (Sterling, 2026-12-28): "All movement should be clockwise."** Draining keeps the right half's and night's moving edges clockwise; only the steps track sweeps out. Build 16: hold 100 ms and fill 1000 ms (Sterling: "reduce empty time to .2 or .1 and give that time to the spin up"), and `prv_cover_sector` is one `graphics_fill_radial` per half (a pie past the screen corners) instead of 20° triangles, whose seams let slivers of unlit tick through on the empty dial. Build 17: staggered like Bar Graph's (Sterling picked "Both staggered" from mockups of each face both ways, 2026-12-28, then "make each even longer and overlap less… maybe something like .75 sec each with .25 sec overlap"): `LaunchFrame.sweep` (unlit, `LAUNCH_T_UNLIT` 750 ms from the hold's end) and `LaunchFrame.lit` (lit ticks and ring fills, `LAUNCH_T_LIT` 750 ms from `LAUNCH_T_LIT_AT` 500 ms), landing at 1.35 s, 1.75 s with the pop. The mockup he picked from used 500 ms unlit and 700 ms lit from 300 ms. Bar Graph uses the same timing. Build 18: `prv_ease_out` is quadratic (was cubic, whose tail sat nearly still) and the lit minutes and hour units are rounded, not truncated (truncated, the last hour lit only when the curve reached 1000, on the pop's first frame: Sterling's "slight stutter right at the transition of time fill to info circle"). Build 13's total was 3.25 s (150 ms unlit, 2.7 s fill with `LAUNCH_LAPS` 2 extra laps, 400 ms pop). `LaunchFrame` is `minutes`, `hour_units`, `sweep` (0..1000) and `overlay`; the lap tips and their B&W colors are gone. The ticks are all drawn and the background goes back over the sectors the sweep hasn't reached (`prv_cover_sector`, wedges of at most 20°, launch only), so the tick drawing code is unchanged; the rect ring's tracks and fills are now runs along each half's path (`prv_ring_rect_run`, pixel-identical when whole). The fill keeps the steady 10-frames-a-second pace (`LAUNCH_PACE_*`, was `LAUNCH_LAP_*`), its settle window cut from 500 to 200 ms for the shorter fill. Same build: the Time Round and Time emulators hard-faulted (a reset to the sad-watch screen) the first time the info circle drew its lines, from builds 9 to 13: `draw_layer` → `draw_info_line` → the firmware's text layout ran past the app stack (fault address about 1.7 KB below `draw_layer`'s frame). `draw_info_line`'s form buffers and `prv_field_forms`' scratch are now static (stack 536 → 272 and 160 → 96 bytes, `-fstack-usage`); keep big locals off that path. The paragraph below describes the lapping version it replaced.

**Launch animation (2026-12-08, designed with Sterling on emulator previews; built 7/7, emulator only).** When the face opens it builds itself: the hour slots, minute ticks and outer ring start unlit and fill clockwise on one smootherstep curve (slow, fast, slow); the tips run `LAUNCH_LAPS` (2) extra laps as lone lit tips and everything lands together 2.85 s in (on B&W, since 2026-12-11, the lone tip is white over unlit ticks and a dark gray gap over lit ones; before, B&W had no tip and its dial sat still through the laps); the info circle grows in with a slight overshoot the moment the tips land (it waited 0.9 s until 2026-12-12, when Sterling asked for it right after the last lap), so the launch takes 3.2 s. Battery and daylight drain from full, steps fill from empty, the pace notch rolls in; colors stay at their real values. All timing is in the `LAUNCH_*` constants; the code is the "LAUNCH ANIMATION" section of `main.c`, and `draw_layer` reads every animated value from one `LaunchFrame`, which is the finished face when no launch runs. The timer redraws every 33 ms and places each frame by real elapsed time, so a slow draw drops frames rather than stretching the launch. The grow-in is an "iris": the face under the circle is saved before the circle is drawn and put back outside the growing disc afterwards (one byte a pixel for the square around the circle, one bit on black and white: about 41 KB on gabbro at Large, 18 to 25 KB on the other color watches, 2.3 KB on aplite and diorite; held only while the circle grows, and if the heap can't spare it plus a 4 KB margin, the circle appears whole once grown). Shakes are ignored during the launch, and the "1 min" timer counts from its end. Sterling chose eased (not linear) outer rings so every part follows the same curve and start and stop points (2026-12-08). An earlier lab version of the curve stalled for a frame from fixed-point rounding (a visible stutter); the shipped curve keeps fine steps in 32-bit maths (the SDK can't link 64-bit division). Not yet on a watch.

**Fixes**
- Large-overlay option now appears on gabbro: `index.js` was passing `'chalk'` through and never `'gabbro'` (the v2.3.1 fix only changed `config.js`, so only emery was actually fixed). chalk now correctly gets the plain `'color'` UI. Saves made while the option was hidden stored "Small", so on first opening settings it may show Small — pick the size you want and save.
- Round platforms (gabbro, chalk) ignore Quick View: `draw_layer` uses `layer_get_bounds` instead of `layer_get_unobstructed_bounds`, so Quick View just covers the face instead of shrinking/moving it. Rect platforms (emery) still fit to the unobstructed area (Sterling is reviewing whether he likes that — see TODO).
- Aplite config page: `applyPlatform()` treated `'aplite'` as a color platform (shown color pickers, hid the invert toggle) ever since `index.js` started passing `'aplite'` in v2.3.1. Fixed.
- Solar-mode ring fallback: with Sunrise & Sunset selected but no solar data cached yet, the ring drew the steps value with solar-night geometry. It now falls back to Steps & Battery completely (`solar_active = RING_SOLAR && prv_solar_present()`).
- Stale `FIELD_HEART_RATE` comment corrected (HR is emery and diorite HR model only).
- Weather fetch (2026-12-04): `index.js` sent whatever the forecast reply held, so a missing temperature reached the watch as 0°, and an HTTP error page could be read as data. `getJSON` now fails on a non-2xx reply or a non-object body, and `addForecast` / `addAqi` add a value only when it is a real number (sunrise and sunset only as a pair); nothing usable means no message, and the watch keeps its last values. Covered by section 5 of `tests/pkjs.test.js`.

**Three overlay sizes** (emery and gabbro): Small / Medium / **Large**. Stored `OverlaySize` value 1 used to be "large" and is now **Medium** with an identical look, so no saved setting changes meaning; Medium remains the default on emery. The new **Large** (value 2) uses `FONT_KEY_LECO_60_NUMBERS_AM_PM` (biggest system LECO, regular cut; emery/gabbro only, SDK 4.9.148+), the same GOTHIC_24_BOLD lines and 16px icons as Medium, and a **90px-radius** circle (`OVERLAY_LARGE_R`; history 84 emery / 100 gabbro → 80 / 94 → 80 → 86 → 91 → 85 → 90 — see the final-state section below). The Large line spacing and nudges were a first estimate scaled from Medium and have been tuned on device since (top lines +4 on 2026-10-16); expect further tweaks. **Gabbro now defaults to Large** (emery stays on Medium). Elsewhere Large is clamped to Medium. The settings page has a three-way selector in place of the old checkbox.

**New info-line fields** (2026-10, old IDs 15–20): UV index, Air quality (US AQI), Step pace %, Typical steps, Light left, Sleep.

**Lost-phone mark dropped, "Day/night left"** (2026-12-10, built 7/7, emulator only). No standalone lost-phone mark: neither the rune in a spare info line (2026-12-06) nor the disc at rest. Bluetooth shows only on a Bluetooth or Battery · Bluetooth line someone picks (Sterling: "Drop from all. Looks ugly floating alone and BT disconnects a lot... Folks can add an info line or keep wondering"). This settles RAD-CD-17. "Light left" is labelled "Day/night left" in the pickers (settings kit 7), since by night it counts to sunrise; the field ID (23) and its forms are unchanged.

**Two more combos and a pace icon** (2026-12-10, built 7/7, emulator only). "Day & date · temp" (34) and "Steps · pace" (35) join the shared option list, offered on the inner lines (Sterling: "include appropriate combos that will fit"). Pace draws a small gauge (`draw_pace_icon()`, pixel rows shared with TallBoy) instead of the steps footprints. Radium needs no per-watch cap on its four lines: they sit in the info circle, whose radius (60/70/90) is the same on every watch, unlike TallBoy's wide lines, which are capped per screen.

**Info lines shared with TallBoy, fit to their space** (2026-12-04, built 7/7, emulator only). Radium now offers TallBoy v3.71's option list, with the same names and IDs (0–33), including its combos (Temp · UV · AQI, Steps · distance and so on, offered on the inner lines). Each option writes up to four forms, longest first, and the watch draws the first that fits the overlay circle at that line, dropping the icon before falling back to the shortest form (see "Info lines: forms and fit" below). The old IDs were renumbered, and "Temp (F)" / "Temp (C)" became one Temperature option plus a °F / °C setting; saved settings are converted on the watch and on the phone. New: a Distance unit setting (miles or km; before, the watch picked from its language), Day and Day & date on the outer lines (they shrink to `WED` and `WED 30`), Weather, Typical day, Total calories, a moon for Light left at night. Apart from these, every line that fit before draws exactly as before.

**Pace** (steps vs. a typical day: same-weekday average, last 4 weeks, via the SDK):
- *Color steps by pace* (color platforms): the lit steps arc takes the pace color; fill length is still steps ÷ goal. Medium palette, brightest/boldest hue per step (≤30% red, ≤60% orange, ≤90% yellow, ≤200% green, ≤400% blue, ≤700% violet, beyond magenta — same thresholds as TallBoy).
- *Pace marker on ring*: a notch on the steps arc where a typical day would have put you (typical-so-far ÷ goal).
- Both **default on** (Sterling's decision, 2026-10-13, committed by him in `main.c`; the settings page shows them checked to match). Apply only in Steps & Battery ring mode, and fall back silently (preset color / no marker) when there is no usable typical-steps history. A freshly set-up watch has no history, so pace shows nothing for about a week.
- **Pace marker color** (color platforms, added 2026-10-14): a color picker on the settings page (`PaceMarkerColor`). Until the config page has sent one (`MarkerSet` false) the marker follows `TimeColor`; choosing a preset in the config page sets the picker to that preset's time-text color. B&W platforms have no picker.

**Battery ring color override** (color platforms, added 2026-10-14; `BattColorOverride`, **default on** since 2026-12-09 at Sterling's word, off before): an optional setting that colors the battery **ring** by level — ≤20% red, ≤50% yellow, otherwise green. It applies to the ring only and only in Steps & Battery mode; the info-line battery text keeps the theme's line colors (an earlier version that also recolored the info line was rejected by Sterling). On light backgrounds (`prv_is_light`: R+G+B ≥ 6 of 9) the bright hues wash out, so `prv_batt_level_color` uses darker lit colors (DarkCandyAppleRed / WindsorTan / JaegerGreen); on dark backgrounds the lit colors are Red / Yellow / Green. Since 2026-12-07 it recolors the **lit arc only**, like the pace override: the unfilled track keeps the theme's dim color (Sterling, 2026-12-06: "the less we can mess with a theme with an override the better"). Before, it also replaced the track with a pale tint (light themes) or dark shade (dark themes) of the level's hue. B&W platforms have no such option.

**Ring and gap (gabbro):** `RING_THICK` is **8** and `RING_GAP` is **6** on gabbro (Sterling, 2026-10-17; it was 6 / 4 after 2026-10-14, and 6 / 2 before). Everywhere else they stay 6 / 2. On gabbro the ring spans radius 122..130 and the ticks end at 130 − 8 − 6 = 116. Both are per-platform `#define`s; making thickness/gap user-configurable is still only a candidate. `MARKER_EXTRA` (gabbro 3, others 2) sets how far the pace notch reaches past the ring: ring + 3 = halfway across gabbro's 6px gap (Sterling, 2026-10-17).

**Ring and gap, per platform (current, 2026-11-04):** these replace the 2026-10-17 statement above ("everywhere else 6 / 2"). The top of `main.c` has one explicit block per platform (Sterling, 2026-11-04: define ring, gap, marker width and overlay radii per platform, "aim for parity, tweak as needed", instead of global constants with modifiers):

| Platform | `RING_THICK` | `RING_GAP` | `MARKER_W` | Overlay radii S / M / L | Notes |
|---|---|---|---|---|---|
| gabbro (260x260 round) | 8 | 6 | 3 | 60 / 70 / 90 | ticks end at 130-8-6 = 116 |
| emery (200x228) | 6 | 4 | 5 | 60 / 70 / 90 | inset 10/side leaves a 180 px interior against the 181 px Large circle; 8/6 was tried and rejected (below) |
| chalk (180x180 round) | 4 | 3 | 3 | 60 / 70 (Large unused) | |
| aplite, basalt, diorite, flint (144x168) | 4 | 3 | 3 | 60 only | Small overlay only, see below |

`MARKER_EXTRA = RING_GAP / 2` everywhere (integer division), so the pace notch reaches ring + half the gap: gabbro 3, emery 2, chalk and 144x168 1. `MARKER_W` is the notch width in px on rectangular screens (round screens draw a ~3 degree arc). **Not device-tested as a set**: Sterling reviewed emery's final 6/4 and gabbro's 8/6 on watches; the 4/3 values for chalk and the 144x168 watches are unverified (commit `3c4b664`: "Not yet device-tested").

**144x168 watches get the Small overlay only (2026-11-04, `3acc740`):** Sterling: Medium "is too big on the 144x168 screens (141px circle on 144px)". The draw code forces Small on non-round platforms without LECO_60, so an already-saved Medium value cannot render; chalk keeps Small and Medium; emery and gabbro are unchanged. The config page for these platforms should not offer Medium (verify in `config.js`; not re-checked in this pass).

**Data fetch**: `index.js` does one location lookup, then forecast (now with `uv_index`) then air-quality (`us_aqi`), and sends everything in a **single** AppMessage. If one request fails the other's data is still sent.

**Overlay alignment pass (2026-10-14, labeled "v2.5" in the `main.c` comments; unreleased, uncompiled — fold into whichever public number Sterling picks, per the versioning rule):**
- **Icons are now TallBoy's** — same pixel art, and the same icon-to-text relation: small tier = 12px icon, 3px gap, Gothic 18 Bold, 20px text box, icon top 4px below the box top; large tier = 16px icon, 4px gap, Gothic 24 Bold, 28px text box, icon top 9px below the box top (`SMALL_/LARGE_ICON_W`, `_ICON_GAP`, `_ICON_DY`, `_BOX_H`). Replaces the old 11px/14px set. The BT disconnected rune is centered and no longer has the "!" dot. `draw_weather_icon` (type 0–5) is kept as the dispatcher.
- **Circles standardized** to **60 / 70 / 80** (`OVERLAY_SMALL_R / MEDIUM_R / LARGE_R`) on every platform; the per-platform `#if` for Large is gone. Small was 58. Side effect: gabbro Large dropped from 94 to 80. (Large was later raised to **90** — see the final-state section below.)
- **Fonts (as of 2026-10-14; Large was reverted to regular on 2026-10-16):** Small = `LECO_36_BOLD_NUMBERS` (already bold), Large = `LECO_60_BOLD_NUMBERS_AM_PM` (was the regular cut). Medium = regular `LECO_42_NUMBERS` — **Pebble has no Leco 42 bold** (system bold Lecos are 20, 26_AM_PM, 32, 36, 38, 60_BOLD_NUMBERS_AM_PM). A 3×3 overstrike hack for Medium was tried and removed the same day at Sterling's request; Sterling found the bold Large too heavy on device and reverted it; he has not asked for Medium to become `LECO_38_BOLD_NUMBERS` (a downsize close to Small's 36).
- **Next Gothic Bold size up** from 24 is `GOTHIC_28_BOLD` (then 36) — not implemented; it would need a ≈20px icon set and probably a bigger circle.

**Final state after device review (Sterling, 2026-10-16 / 2026-10-17; code on `master` at `d3ae670`, uncompiled except for what Sterling has run on a Round 2):**
- **Fonts:** Small `LECO_36_BOLD_NUMBERS` (no regular 36 exists), Medium `LECO_42_NUMBERS` regular, Large `LECO_60_NUMBERS_AM_PM` **regular** (reverted from bold 2026-10-16, commit `783ce91`). TODO 2b is resolved for Large.
- **Circles are radii 60 / 70 / 90** (diameters 120 / 140 / 180). `OVERLAY_*_R` are passed to `graphics_fill_circle`, which draws 2r+1 px across — they are radii, not diameters (Sterling remembered "70/80/90"; the real values were 60/70/80 until Large moved). Large's path: 80 → 86 (commit `82dbb7d`, "+6px" read as +6 radius) → 91 (`615b57d`, "+10px" stacked on 86) → 85 (`2005812`, "+10 diameter from the original 80", which looked identical on device) → **90** (`b677182`, Sterling's call after seeing 85). One constant for all platforms, so emery's Large is also 90 and reaches into the tick zone there (the ticks start around radius 92 horizontally); emery defaults to Medium so this only shows if Large is chosen.
- **Large top info lines** moved +4px toward the time (`top1_nudge` 4, `top2_nudge` 1) in `82dbb7d`.
- **Gabbro ring 8 / gap 6**, notch ring + 3 (see Ring and gap above).
- **Gabbro defaults to Large** in `prv_default_settings`. Saved settings win: `prv_load_settings` applies the defaults then `persist_read_data`, so an existing gabbro install keeps its saved size until Large is picked once in the config page. `config.js` now pre-checks Large on gabbro and Medium on emery (fixed 2026-10-24), matching the C defaults.
- **Pace marker color** picker moved to Colors → Lit → Outer Ring (commit `23ab04e`).

### Version history

| Version | SETTINGS_KEY | Summary |
|---------|-------------|---------|
| v2.4 (unreleased; includes the 2026-10-14 "v2.5" overlay pass) | 8 | Three overlay sizes (60/70/90 radii; Large default on gabbro), TallBoy icon set, bold Small Leco only (Medium/Large regular), UV/AQI/pace/typical/light-left/sleep lines, pace color + marker (default on) + marker color, optional battery ring color override (on by default since 2026-12-09), gabbro ring 8 / gap 6, Quick View on round, gabbro option, aplite/solar fixes |
| v2.3.1 | 8 | HR API fix, large overlay config fix (emery), health polling consolidation |
| v2.3 | 8 | Solar ring, BT disconnect indicator, HR field, solar info lines |
| v2.2 | 7 | Four configurable info lines, live weather, distance, calories, preset overhaul |
| v2.1 | — | Initial public release |

---

## Human / AI Role Split

**Sterling Ely** — Design direction, visual aesthetic, preset colors, device testing, store submissions, final approval on all changes. (Sterling also edits the repo directly at times — e.g. he flipped the pace defaults himself on 2026-10-13 — so fetch the current file and SHA before every push.)

**Claude (AI collaborator)** — C code, JavaScript config page, GitHub commits, documentation. Proposes and executes; Sterling approves. Does not invent design decisions.

---

## Repository Structure

```
SterlingEly/Radium2 (branch: main)
├── PROJECT_CONTEXT.md   ← this file — read before making changes
├── README.md            ← human-facing overview
├── STORE_LISTING.md     ← store copy and release notes
├── CHANGELOG.md         ← developer changelog
├── package.json         ← manifest: message keys, platforms, version (lags live release)
├── wscript              ← build script (standard pbl_program/pbl_bundle form since 2026-12-03)
├── docs/
│   ├── info-line-audit.md          ← measured glyph widths, slot budgets, per-field slack (2026-11)
│   ├── info-line-curation-plan.md  ← fit-cascade principle, forms table, decisions, stages
│   ├── images/                     ← mockups, banner, promo, config and debug screenshots (see its README)
│   └── wip/                        ← unfinished code lives here, never in src/ (currently empty)
└── src/
    ├── c/
    │   └── main.c       ← ~84KB, entire watchface C implementation
    └── pkjs/
        ├── config.js    ← config page: color tree, Radium sections and theme (presets from the kit)
        ├── settings_kit.js ← shared with TallBoy, Bar Graph 2, Monogram: info-line picker, controls, color picker, presets, page shell
        └── index.js     ← PebbleKit JS: weather/UV/AQI/solar fetch, settings relay
tests/
└── pkjs.test.js         ← phone-side settings tests: node tests/pkjs.test.js
```


## Code map

| File | What it does |
|---|---|
| `src/c/main.c` | The whole watchface. In order: per-platform geometry and constants; field IDs; persisted structs (`RadiumSettings` at key 8, `SolarCache` at 9, `PaceSettings` at 10, `InfoSettings` at 11, with the pre-v2.4 field conversion) with load/save; state; light-left and UV/AQI freshness helpers; `draw_wedge` (rect tick primitive); pixel-drawn icons (12 px and 16 px sets); compile-time debug rulers; info line forms (`prv_field_forms`) and `draw_info_line` (picks the form that fits `prv_slot_budget`); the launch animation (`prv_launch_frame`, the iris that reveals the growing info circle, the frame timer); `draw_layer` (ticks, overlay circle, ring, pace notch, time and info lines); health polling; tick, battery, Bluetooth, AppMessage and shake handlers; init/deinit. |
| `src/pkjs/index.js` | Phone side. Every 30 min: location, then Open-Meteo forecast (temp, weather code, UV, sunrise/sunset today and tomorrow) and air-quality (US AQI), sent as one AppMessage. Opens the config page and relays its result to the watch; keeps a copy in localStorage. Damaged saved settings or an odd page reply fall back safely (tested by `tests/pkjs.test.js`). |
| `src/pkjs/settings_kit.js` | The settings kit shared with TallBoy, Bar Graph 2 and Monogram (identical copies; version 2): the info-line catalog and `infoSelect`, page building blocks (sections, radios, toggles, color rows, the color tree), the 32 shared presets (`THEMES`, `THEME_ROWS`), `page()` and `dataUrl()`. Change it in one face and copy it to the others. |
| `src/pkjs/config.js` | Builds the config page as a `data:` URL on the settings kit: the kit's 32 presets in four rows, a 64-color picker with cascading group swatches, grouped info-line pickers shared with TallBoy (combos on the inner lines only; options the watch can't show are left out), temperature and distance units, overlay mode/size, ring mode, pace and battery options, step goal. Sections shown depend on the platform string from index.js. |
| `package.json` | Manifest: UUID, 44 message keys, 7 target platforms, Health/Location/Internet permissions. `version` lags the store (2.3.0 vs live 2.3.1). |
| `wscript` | Standard SDK build script (CloudPebble generates its own). |
| `assets/banner.py`, `assets/banner_mockup.py` | Scripts that render the store banner and mockup images (not part of the build). |

---

## Build / Deployment Rules

**Installing from the phone, no computer (2026-12-21):** put the built `.pbw` somewhere the phone can open files, open it there and choose the Pebble app; it installs on the connected watch. Checked on iPhone with Pixel Sampler and Bar Graph. The Pebble app on iPhone refuses a `.pbw` whose `appinfo.json` (from `package.json`) has no `resources` block ("error side loading app"), even when the face uses no resources, so the manifest keeps an empty one (`"resources": { "media": [] }`) and `wscript` stops the build with a clear message if it is ever missing.

**STABLE** — These rarely change.

### CloudPebble rules

1. Remove the `resources/media` block from `appinfo.json` — causes "Unsupported published resource type" errors
2. Add menu icons via CloudPebble UI directly — not via GitHub import
3. No tilde (`~`) in resource filenames — breaks CloudPebble GitHub import
4. No duplicate source files at different paths — causes import validation errors
5. Always provide full files for copy-paste — never partial diffs
6. Source is at `src/c/main.c` (nested path)

### GitHub MCP rules

- Use `create_or_update_file` only — fetch the current SHA first before every push (a stale SHA fails with a generic "error or invalid response"; a truncated 8-character SHA fails with "does not match" — pass the full 40 characters)
- Never use `push_files` — it sends empty content silently
- Cannot create release tags via MCP — use GitHub web UI
- Cannot truly delete files via MCP — use GitHub web UI trash icon
- `get_file_contents` / pushes of `main.c` (~84KB) have timed out in some sessions and worked in others (the bridge to the Mac can also disconnect) — retry before falling back to the GitHub web UI. Fetching a directory path (e.g. `src/c`) returns file SHAs cheaply without the content.
- After pushing a large file, compare the returned blob SHA with `git hash-object` of the local copy — equal means the upload is byte-identical

### Dev environment

- CloudPebble: https://cloudpebble.repebble.com (Core Devices account)
- Rebble Developer Portal: https://dev.rebble.io

---

## Architecture

**STABLE** — Changes only with major rewrites.

### Platform table

| Platform | Watch | Screen | Color | HR | Touch |
|----------|-------|--------|-------|----|-------|
| aplite | Pebble Classic / Steel | 144×168 rect | B&W | No | No |
| basalt | Pebble Time | 144×168 rect | 64-color | No | No |
| chalk | Pebble Time Round | 180×180 round | 64-color | No | No |
| diorite | Pebble 2 (SE and HR models) | 144×168 rect | B&W | HR model only | No |
| emery | Pebble Time 2 | 200×228 rect | 64-color | Yes | Yes |
| flint | Pebble 2 Duo | 144×168 rect | B&W | No | No |
| gabbro | Pebble Round 2 (Core Devices 2026) | **260×260 round** | 64-color | **No** | Yes (Sterling, 2026-10-13) |

**HR sensors: emery and diorite (HR model) only.** flint, gabbro, basalt, chalk, aplite have none.
**Overlay sizes:** emery and gabbro get Small / Medium / Large (Medium default on emery, Large default on gabbro since 2026-10-17); chalk and the rest only have the small overlay (no size selector).
**Large LECO_60 (regular) font:** emery and gabbro only (SDK 4.9.148+) — guarded with `HAS_LARGE_OVERLAY`.
**Store copy for HR:** always say "on supported models" — never list specific platforms.
(Naming note: an earlier version of this table called diorite "Pebble 2 SE" and flint "Pebble 2". Per the store listing and Pixel Sampler's hardware reference, flint is the Pebble 2 Duo, and diorite covers the Pebble 2 SE and HR models with the HR sensor only on the HR model.)

### Layer stack (bottom to top)

1. Background fill
2. Tick wedges / radial arcs — minutes on the right half from 3°, hours on the left half from 183° (Pebble angles: 0° is 12 o'clock, clockwise)
3. Inner gap strip (rect only) — prevents tick bleed into ring area
4. Outer ring — right = battery or day, left = steps or night (+ optional pace marker notch)
5. Center overlay circle
6. Info lines and time digits

### Tick geometry — rect

- **Minutes:** 12 groups × 5 ticks; 15° pitch (9° tick + 6° gap); starts at 3°. Color platforms: 1° sub-ticks with background cuts. B&W: 2° solid blocks.
- **Hours:** 12 slots; 15° pitch; starts at 183°. 12h mode: solid 9° per slot. 24h mode: two 3° sub-ticks with 3° gap (exact thirds).
- Rect ticks are triangles from the screen centre, cut long enough to run off the edge; the overlay and the ring are drawn over them.

### Tick geometry — round

`graphics_fill_radial()` on inset tick_rect, with band thickness `tick_thick` = the full inner radius, so round ticks run from the centre to the ring. 60 × 1° minute arcs; 12 × 9° hour arcs. The inset is `RING_THICK + RING_GAP` when the ring is shown.

### Quick View

- **Round (gabbro, chalk):** draw against `layer_get_bounds` — the face never resizes; Quick View covers it.
- **Rect (emery etc.):** draw against `layer_get_unobstructed_bounds` — the face fits the visible area.

### Outer ring — rect

- Constants: `RING_THICK` and `RING_GAP` per platform (emery 6 / 4; 144x168 4 / 3; see "Ring and gap, per platform"), a fixed 5 px split gap at 12 and 6 o'clock (`gap`), `half_w=cx-gap`, `total=half_w+h+half_w`
- Battery / day (right): left-anchored at `(cx+gap, h-t)`, fills counter-clockwise — bottom → right → top (6 → 3 → 12 on a clock face)
- Steps (left): right-anchored, fills clockwise — bottom → left → top (6 → 9 → 12)
- Solar night (left): anchored at 12-end, fills toward 6 — opposite of steps
- Pace marker: a 3px notch along the steps path at `total * (typical ÷ goal)`, protruding `MARKER_EXTRA` (`RING_GAP / 2`: emery 2, 144x168 1) px inward (into the ring gap strip), drawn in the marker color (`TimeColor` unless a custom marker color has been set)

### Outer ring — round

`graphics_fill_radial` on the full bounds. Steps arc spans 183°→357°; battery 3°→177°. Pace marker is a ~3° arc at `183 + 174 * (typical ÷ goal)`, thickness `RING_THICK + MARKER_EXTRA`, in the marker color. On gabbro `RING_THICK` is 8, `RING_GAP` 6 and `MARKER_EXTRA` 3 (ring radius 122..130, notch to 119, ticks end at 116); on chalk 4 / 3 / 1.

### Overlay sizes and fonts

| Size | `OverlaySize` | Radius | Time font | Info line font / icons |
|------|---------------|--------|-----------|------------------------|
| Small | 0 | 60px | `LECO_36_BOLD_NUMBERS` | `GOTHIC_18_BOLD`, 12px icons, gap 3, icon top +4 of a 20px box |
| Medium | 1 (was "Large" through v2.3.1) | 70px | `LECO_42_NUMBERS` (regular — no bold cut exists) | `GOTHIC_24_BOLD`, 16px icons, gap 4, icon top +9 of a 28px box |
| Large | 2 (emery/gabbro only) | 90px (`OVERLAY_LARGE_R`, all platforms; radius, 180px across) | `LECO_60_NUMBERS_AM_PM` (regular) | `GOTHIC_24_BOLD`, 16px icons (same as Medium) |

Medium is the default on emery; Large is the default on gabbro. In `draw_layer`, the local `large` means "Medium or Large" (the 16px icon tier) and `xl` means Large. Per-size layout metrics (`time_h`, `cap_h`, `line_gap`, `single_offset`, `time_dy`, and the three info-line nudges) are set in one block in the overlay section; the Large values started as estimates (Medium's scaled by font size) and have been tuned on device once (top lines +4); they are still the first thing to adjust. A future bigger Large could use `GOTHIC_28_BOLD` lines but would need a third (≈20px) icon set.

### Health data polling

All health data is polled once per minute from `tick_handler`. No background `health_service_events_subscribe` call. This is intentional.

```c
#if defined(PBL_HEALTH)
  update_steps_health();   // steps, distance, calories, typical steps (weekly avg), sleep
  update_heart_rate();     // HR via health_service_metric_aggregate_averaged_accessible
#endif
// aplite has no Health: no poll, and the step values stay at "no data" ("--")
```

**HR SDK quirk:** `health_service_metric_accessible()` always reports `HealthMetricHeartRateBPM` unavailable. Use `health_service_metric_aggregate_averaged_accessible(metric, now, now, HealthAggregationAvg, HealthServiceTimeScopeOnce)`, then `health_service_peek_current_value()`.

### Pace system (v2.4)

- `s_steps_expected` = `health_service_sum_averaged(StepCount, start_of_today, now, HealthServiceTimeScopeWeekly)` — same-weekday average up to now; `-1` when unavailable.
- `prv_pace_pct()` = steps ÷ yardstick ×100 (capped 999). `-1` when there is no history, or while **both** today's steps and typical-by-now are under `PACE_MIN_EXPECTED` (300), so puttering after midnight stays neutral. The yardstick is typical-by-now, or 300 while typical is still under 300, so an early walk shows at once at a sensible multiple (1,000 steps against a typical 150 reads 333%, blue). Changed 2026-12-07 (before: hidden whenever typical < 300, which delayed the colors on early walks; Sterling likes the face turning blue when he's active earlier than usual). Same rule in TallBoy.
- Pace color applies only when `s_pace.PaceColor && !solar_active && pace >= 0`; marker only when `s_pace.PaceMarker && !solar_active && StepGoal > 0 && typical >= PACE_MIN_EXPECTED`.
- Pace options live in their own persist blob (`PACE_KEY=10`), **not** in `RadiumSettings`, so adding them never changed the settings layout or reset anyone's saved settings:

```c
typedef struct {
  bool   PaceColor;    // default true
  bool   PaceMarker;   // default true
  bool   BattColors;   // default true since 2026-12-09 (false before) -- battery ring color override (2026-10-14)
  bool   MarkerSet;    // default false -- true once the config page sent a marker color
  GColor MarkerColor;  // only meaningful when MarkerSet
} PaceSettings;        // static s_pace = { true, true, false, false, { 0 } }
```

Fields were appended, so an older 2-byte blob loads fine and the new fields keep their defaults. The defaults apply only when nothing is stored yet; once the config page has saved, its values win. Message keys: `PaceColor`, `PaceMarker`, `PaceMarkerColor`, `BattColorOverride`.

### Battery ring color override (v2.4)

`if (s_pace.BattColors && !solar_active) col_batt = prv_batt_level_color(s_battery, prv_is_light(col_bg));` (lit arc only; `col_dbatt` stays the theme's) — ring only, color platforms only, Steps & Battery mode only (solar mode's right side is "day"). See Current Status for the palettes. The info-line battery text is intentionally **not** affected.

### UV / AQI (v2.4)

- JS sends `UvIndex` (forecast API `current=uv_index`) and `AqiIndex` (air-quality API `current=us_aqi`). `-1` on the watch = never received (UV 0 is a real reading).
- Both carry a receive timestamp and **hide ("--") after 3 hours** without an update (`ENV_MAX_AGE`). Sunrise/sunset never age out. Since 2026-12-07 the temperature and weather icon age out too, and the last reading is saved with its receive time (`WEATHER_KEY` 12), so a relaunch shows it at once and it still hides 3 hours after it arrived.
- US AQI runs 0–500, so the text can be three digits ("AQI 142").
- Attribution: Open-Meteo requires crediting the CAMS ENSEMBLE data provider for air-quality data; the credit is in `STORE_LISTING.md` and README (2026-12-12).

### Sunrise & Sunset ring (the solar ring in the code)

The settings page and README call it the Sunrise & Sunset ring; `solar` in identifiers and older notes means the same thing.


- `SOLAR_KEY=9` — separate persist key, independent of the settings struct
- On boot: always restore cached data regardless of age — stale solar data is still useful
- Display gate: `prv_solar_present()` = `s_sunrise_tomorrow > 0` — never expires once received
- Stale roll-forward: `prv_solar_roll()` loops `while (now_t > sunrise_tomorrow)` — handles any number of days (shared by the ring and the "Light left" line)
- JS fetches via Open-Meteo with `&daily=sunrise,sunset&forecast_days=2`

### Config page platform strings

`index.js` passes one of these to `config.js buildUrl()`:

| String | Platforms | Effect |
|--------|-----------|--------|
| `'aplite'` | aplite | B&W section, no health (no step goal, no pace) |
| `'bw'` | diorite, flint | B&W section, health shown; pace marker only (no pace color, no marker color, no battery override) |
| `'emery'` | emery | Color, Small/Medium/Large overlay selector (Medium checked by default — matches the C default) |
| `'gabbro'` | gabbro | Color, Small/Medium/Large overlay selector (Large pre-checked in `config.js`, matching the C default) |
| `'color'` | basalt, chalk | Color, no overlay-size selector |

`applyPlatform()` shows the color section only when the platform is neither `'bw'` nor `'aplite'`. The overlay size radio group is `name="osize"` (ids `os0`–`os2`), saved with `rad("osize")`; platforms without the selector send 0. For `'bw'` and `'aplite'`, `PaceMarkerColor` and `BattColorOverride` are deleted from the saved payload.

---

## Critical Constants / Message Keys

**STABLE** — Changes only when the settings struct is bumped.

```c
#define SETTINGS_KEY         8    // bumped v2.3 when RingMode was added
#define SOLAR_KEY            9    // solar cache, separate from settings
#define PACE_KEY             10   // pace options, separate from settings (v2.4)
#define DEFAULT_STEP_GOAL    10000
// RING_THICK, RING_GAP, MARKER_W and the overlay radii are set per platform at the top of main.c
// (see "Ring and gap, per platform"); MARKER_EXTRA is RING_GAP / 2.
#define ENV_MAX_AGE          (3*3600)   // weather/UV/AQI age-out
#define PACE_MIN_EXPECTED    300        // below this, pace is hidden

#define OVERLAY_ALWAYS_ON    0
#define OVERLAY_OFF          1
#define OVERLAY_SHAKE        2
#define OVERLAY_AUTO         3    // "1 min": shake to show, auto-hides after 60 seconds (the default 2026-12-04 to 12-10; Shake since)
#define OVERLAY_AUTO_HIDE_MS 60000
#define OVERLAY_SMALL        0
#define OVERLAY_MEDIUM       1    // the old "large" (value unchanged); default on emery
#define OVERLAY_LARGE        2    // v2.4: emery/gabbro only, LECO_60
// HAS_LARGE_OVERLAY is defined for emery/gabbro (SDK 4.9.148+ has the LECO_60 fonts)
// OVERLAY_SMALL_R / MEDIUM_R / LARGE_R = 60 / 70 / 90 radii on every platform (Large 80 -> 90 on 2026-10-17); gabbro defaults to Large

// v2.4: the option IDs shared with TallBoy (its SlotType). Never reuse a retired ID.
#define FIELD_NONE           0
#define FIELD_DAY            1    // "WEDNESDAY" / "WED"
#define FIELD_DATE           2    // "SEP 30"
#define FIELD_DAY_DATE       3    // "WED SEP 30" / "WED 30"
#define FIELD_TEMP           4    // "72F" or "22C" (InfoSettings.TempC), weather icon
#define FIELD_WEATHER        5    // "72F, partly cloudy" / "72F"
#define FIELD_STEPS          6
#define FIELD_DISTANCE       7    // mi or km (InfoSettings.DistKm)
#define FIELD_TYPICAL        8    // typical steps by now: "typ 4,200" / "typ 4.2k"
#define FIELD_PACE           9    // "112%"
#define FIELD_CALORIES       10   // active kcal
#define FIELD_HEART_RATE     11   // emery and diorite only (the settings page hides it elsewhere)
#define FIELD_SUNRISE        12
#define FIELD_SUNSET         13
#define FIELD_DAYLIGHT       14   // day length
#define FIELD_BATTERY        15
#define FIELD_BT             16   // BT rune while disconnected, blank while connected
#define FIELD_SUN_TIMES      17   // combo: sunrise · sunset
#define FIELD_STEPS_TYPICAL  18   // combo
#define FIELD_TYPICAL_PACE   19   // combo
#define FIELD_BATT_BT        20   // combo: "100% · no bt" / "100%"
#define FIELD_DEBUG          21   // ruler, DEBUG_FIELDS builds only
#define FIELD_UV             22
#define FIELD_LIGHT_LEFT     23   // daylight left by day (sun) / time to sunrise by night (moon)
#define FIELD_UV_LIGHT       24   // combo
#define FIELD_TEMP_UV        25   // combo
#define FIELD_TYPICAL_DAY    26   // a typical full day's steps
#define FIELD_CAL_TOTAL      27   // active + resting kcal
#define FIELD_SLEEP          28   // "Zz 7h05m", no icon
#define FIELD_AQI            29
#define FIELD_TEMP_UV_AQI    30   // combo
#define FIELD_STEPS_DIST     31   // combo
#define FIELD_CAL_HEART      32   // combo
#define FIELD_CAL_SPLIT      33   // combo: "420 + 1500cal"
#define FIELD_DAY_DATE_TEMP  34   // combo: day & date · temperature (2026-12-10)
#define FIELD_STEPS_PACE     35   // combo: steps · pace (2026-12-10)
#define FIELD_ID_COUNT       36

#define RING_STEPS_BATTERY   0
#define RING_SOLAR           1
```

`config.js` option values (`INFO_OPTIONS`) must match the `FIELD_*` IDs above, and the overlay size radio values must match `OVERLAY_*`.

**Pre-v2.4 IDs** (0–20) are converted once: on the watch by `prv_load_info()` through `s_old_field_ids` (when `INFO_KEY` does not exist yet), and on the phone by `migrateInfoLines()` in `index.js` (when the saved settings have no `TempUnit`). Old 6 "Temp (C)" becomes Temperature with °C. Mapping, old → new: 0→0, 1→1, 2→2, 3→3, 4→6, 5→4, 6→4, 7→15, 8→7, 9→10, 10→16, 11→11, 12→12, 13→13, 14→14, 15→22, 16→29, 17→9, 18→8, 19→23, 20→28.

**Info line units** live in their own blob, so `RadiumSettings` is unchanged:

```c
typedef struct { uint8_t Version; bool TempC; bool DistKm; } InfoSettings;   // INFO_KEY = 11, Version 1
```

Defaults: °F, and km unless the watch language is `en_US` (the pre-v2.4 behavior). Message keys `TempUnit` and `DistUnit` (0 = °F / miles, 1 = °C / km).

### Settings struct (v2.3+, unchanged in v2.4)

```c
typedef struct {
  GColor BackgroundColor, OverlayColor, TimeColor;
  GColor LitHourColor, LitMinuteColor, LitBatteryColor, LitStepsColor;
  GColor DimHourColor, DimMinuteColor, DimBatteryColor, DimStepsColor;
  GColor HourTipColor, MinuteTipColor;
  GColor Line1Color, Line2Color, Line3Color, Line4Color;
  int Line1Field, Line2Field, Line3Field, Line4Field;
  int StepGoal, OverlayMode, OverlaySize;   // OverlaySize: 0 small, 1 medium, 2 large
  bool InvertBW, ShowRing;
  int RingMode;
} RadiumSettings;  // persisted at SETTINGS_KEY=8
```

Default info lines (`prv_default_settings()` and `lineDefaults` in `config.js`): temperature, day and date, typical steps by now, steps (Sterling's everyday layout, from his own watch); aplite, having no step counter, takes battery and the Bluetooth rune on lines 3 and 4. All four since 2026-12-09 (Sterling: "That's how I want to release it as well as visualize the full themes"); before, only day (line 2) and date (line 3).

### Message keys (44 total in `package.json`)

The original 33 (colors, fields, `StepGoal`, `OverlayMode`, `OverlaySize`, `InvertBW`, `ShowRing`, `WeatherTempF/C`, `WeatherCode`, `RingMode`, `SunriseTime`, `SunsetTime`, `SunriseTomorrow`) plus, appended in v2.4: `UvIndex`, `AqiIndex`, `PaceColor`, `PaceMarker`, `PaceMarkerColor`, `BattColorOverride`, `TempUnit`, `DistUnit`, then `LeadingZero`, `BtBuzz` and `Clock24h` (2026-12-10 and 11). New keys were appended so existing key numbering is unchanged.

### Preset system (32 presets, 4 × 8; narrowed from 40 on 2026-12-04)

Each row runs in spectrum order (red, orange, yellow, green, blue, purple, neutral):

**Dark (0–7):** Scarlet, Ember, Volt, Classic, Radium, Cobalt, Violet, Slate
**Light (8–15):** Ruby, Amber, Sepia, Jade, Sapphire, Lavender, Rose, Paper
**Color (16–23):** Crimson, Flame, Solar, Forest, Teal, Sky, Midnight, Plum
**Special (24–31):** Inferno, Rainbow, GoldEye, Poison, Aurora, Ocean, Neon, Fire & Ice (Prism until 2026-12-09)

Radium (slot 4, the firmware default in `prv_default_settings()`; called Radium+ before 2026-12-04): green hours/battery over `#005500`, cyan minutes/steps over `#005555`, white tips, info lines `#AAFFFF` outer / `#AAFFAA` inner.
Classic (slot 3): the original all-green Radium with mint (`#AAFFAA`) tips, the only preset whose tips are not the time color.
The rules (time white or black, tips = time color, unlit at least 3:1 from lit where the palette allows, info lines at most two tints) are with the presets in the settings kit (`THEMES`) and in `docs/design-history.md` §2.

---

## Info lines: forms and fit (v2.4, 2026-12-04)

History: the first version (2026-11-08, `10b3ebd`) gave four fields a second, shorter text. On 2026-12-04 it became the general system below, shared with TallBoy v3.71. Built 7/7 and checked on the emulators with worst-case fake data; not yet on a watch.

**Forms.** `prv_field_forms(fb, field, &icon)` writes up to four versions of an option's text into a `FormBuf` (72 bytes, the forms packed back to back), longest first, and picks the icon. It returns `LINE_TEXT`, `LINE_NODATA` (missing or stale data: drawn as a centered `--`, as Radium always has) or `LINE_BLANK`. A combo ends with its first value alone, so a combo on a narrow line still shows something. Examples: Day `WEDNESDAY` → `WED`; Temp · UV · AQI `100F · UV 11 · AQI 500` → `100F · UV 11` → `100F`; Light left `2h05m daylight left` → `2h05m left` → `2h05m`.

**Fit.** `draw_info_line` takes the budget from `prv_slot_budget(cy, r, y, large)`: the chord of the overlay circle at the line's ink rows, `2*isqrt(r*r - d*d) + 1 - INFO_FIT_MARGIN` (rows 7..17 of a 20 px box for Gothic 18, 10..23 of a 28 px box for Gothic 24; `INFO_FIT_MARGIN` is 0). It draws the first form whose icon + gap + text fits; if none fits with the icon, the first that fits without it; if none fits at all, the shortest form without the icon (Fill mode: no ellipsis, no wrap). Plain lines draw centered in the full-width box and icon lines as one centered unit, exactly as before, so a line whose first form fits looks unchanged.

**Budgets** (px; outer top, inner top, inner bottom, outer bottom): Small 77 / 105 / 105 / 77 on all seven platforms; Medium 85 / 121 / 121 / 85 (chalk, emery, gabbro); Large 121 / 157 / 155 / 115 (emery, gabbro).

**Revert point** (before any fitting). Branch `revert-pre-infoline-fit` points at `e02a1e3` (the last commit before the cascade, debug rulers on). `13d4303` is the same code with debug off.

## Debug tooling (compile-time; off in `main`)

Added 2026-11-05/08 to measure what fits. All three are commented-out defines near the field IDs in `main.c`; **release builds leave them off**.

- `DEBUG_FIELDS` (`FIELD_DEBUG` = 21, always defined but drawn only in these builds; `draw_debug_line`): a ruler line in every info slot, drawn with the real fonts and slot positions; also outlines the overlay circle (normally invisible because it matches the background) and logs per-slot chords (`DBG` lines). Alternate rows use a spaced ruler to test Fill's behavior at spaces.
- `DEBUG_MEASURE`: logs the pixel width of every glyph and of worst-case strings in Gothic 18 Bold and Gothic 24 Bold at startup (`MEAS` lines), including the middle dot, the short forms and the planned combo strings.
- `DEBUG_ALIGN` (needs `DEBUG_FIELDS`): rows 0-1 right-aligned, rows 2-3 centered, logging `align=`; used to find out which end Fill clips.
- Method that worked: build in CloudPebble, run, copy the app log, compute widths offline (per-glyph advance sums reproduced every measured string exactly). Glyph widths are identical on all platforms. Logs and screenshots were taken from gabbro and emery (CloudPebble; whether emulator or watch is not recorded for each).
- Lesson: screenshot ink measurement is easily contaminated by overlapping boxes; only the clean bands (emery, basalt) were used to fix the ink rows.

## Design intent (Radium 2)

Where it sits on Sterling's pretty/functional balance (Claude's characterization from the work history, not a Sterling statement): the face is mostly the *artful* end. The starburst of ticks is the time encoding and the ambient channel (battery, steps, pace colour, daylight on the outer ring); the center overlay is the *precision path*, shown on demand (shake, always on, or art mode with no overlay at all). The info lines are where function has to win, so their text must be readable and must fit; they are not allowed to shrink the time typography ("do not shrink the time typography to solve a data-line problem" is the standing rule from the review work).

Sterling's taste and reactions, dated:
- 2026-10-17 on gabbro's 8/6 ring and Large overlay: "damn near perfect". He likes to tune "by math and even numbers as well as by eye" and expects several device rounds; a change too small to see (85 vs 80) is a cue to take a bigger step.
- 2026-11-04: emery ring 8/6 looked wrong; "step back on high res" (6/4 restored). Medium on 144x168 is "too big" (141 px circle on 144 px), so only Small there. He wants explicit per-platform values, "aim for parity, tweak as needed".
- 2026-11-06 (10:07 ET) on overflowing text: "the lines didn't break or get truncated: just overflowed... which I think is preferable. we want to design to fit, but if it's a bit large, may be better than '...' or cutoff. we just don't want anything huge that will really break the look."
- 2026-11-06 (16:15 ET) on slot geometry: the font glyphs "sit towards the bottom of the text boxes", so space is budgeted on the actual glyph volume; the two outer lines should match each other and the two inner lines should match each other; "math meets a bit of eyeballing and checking on device". Radium needs only two slot classes, inner and outer (Small and Medium similar, Large roomier), aligned to the lowest common denominator; "large" is not worth extra options of its own.
- 2026-11-07: wants maximum flexibility, many options and every platform supported, but the info-line system is getting confusing, so streamline carefully (lots already works), keep overlapping options (two-line "Wednesday"/"March 10" and one-line "Wed Mar 10"), keep or add combo lines, shorthand is fine, hide unusable options everywhere ("no needless noise. unusable options should always be hidden, across the board. only as complex as needed, no more").
- 2026-11-07 picker order approved: Time & date, Activity, Body, Weather & air, Sun & light, Combos, Device last.

## Rejected approaches

| Approach | Why rejected | When |
|---|---|---|
| Bold LECO 60 for the Large time | Too heavy on device; back to the regular cut | 2026-10-16 |
| Faking a bold Medium (LECO 42) with a 3×3 overstrike | A hack; removed at Sterling's request before he judged the look. No bold LECO 42 exists | 2026-10-14 |
| Battery color override also recoloring the battery info-line text | Rejected by Sterling; the override colors the ring only | 2026-10-14 |
| Large circle radius 86, 91, 85 | 86 and 91 came from misreading "+6 px" / "+10 px" (diameter, not radius); 85 looked the same as 80 on the watch; settled on 90 | 2026-10-16/17 |
| Gabbro ring gap 4 | Superseded by ring 8 / gap 6 after device review | 2026-10-17 |
| Emery ring 8 / gap 6 (matching gabbro) | Large overlay (181 px drawn) is wider than the 172 px interior at that inset and clips the side ticks; Sterling asked to step back on high res. Restored 6/4 (`8d825a9`) | 2026-11-04 |
| Medium overlay on 144x168 rects | 141 px circle on a 144 px screen; Small only (`3acc740`) | 2026-11-04 |
| Global ring/gap constants with per-platform modifiers | Hard to reason about; replaced by one explicit block per platform (`cc286a8`) | 2026-11-04 |
| Box-edge chords for budgeting info lines | Too pessimistic because glyphs sit low in the box; replaced by ink-row chords | 2026-11-07 |
| Hand-curating per-platform text variants | Combinatorial and fragile; replaced by the measure-and-choose cascade | 2026-11-07/08 |
| Using ellipsis or hard cuts for overflow in Radium | Radium never uses ellipsis; Fill overflow preferred by Sterling | 2026-11-06 |
| Plain ellipsis-to-Fill swap in TallBoy | Fill ignores right/center alignment on overflow; planned replacement is measure-and-truncate (not built) | 2026-11-07 |
| Shrinking the time font to make data lines fit | Time typography is the face's identity | standing |

## Current state and next steps (2026-12-03)

> **Partly superseded (2026-12-09).** The current open list is "Known issues (2026-12-12)" below. Items here that have since been done are struck through with where they landed; the rest is kept as the 2026-12-03 record.

Start here when continuing the face.

**Latest work and how far it got.**
- 2026-11-08: fit-or-shrink info lines (`10b3ebd`) were pushed to `master`. They were built for all seven platforms on 2026-12-03 (SDK 4.47.3, with the build fix `60f5fbb`). The device test started the night they were written has no recorded result, so on-watch behavior is unverified.
- 2026-11-07: decided (built since, in `ec8711b`, v2.4 dev, 2026-12-04): Radium gets the same info-line options as TallBoy, including TallBoy's combo lines; the pickers are grouped by topic (Time & date, Activity, Body, Weather & air, Sun & light, Combos, Device last); unusable options are hidden everywhere.
- 2026-12-03: comment and cleanup pass on the code (no behavior change; built 7/7 with SDK 4.47.3 the same day; see CHANGELOG).
- 2026-12-03: settings-path fix on the phone side with `tests/pkjs.test.js`, and the orientation in the comments and docs corrected (minutes right, hours left).

**Open questions.**
1. Which of the extra combo ideas to add beyond TallBoy's set (steps · distance, heart · steps or calories · heart, daylight left · sunset, temp · AQI). Proposed, not answered.
2. When a saved choice becomes hidden at a size, keep it selected with "(unavailable at this size)" or drop it? Proposed: keep it; not confirmed.
3. ~~Chalk (Time Round): the watch code supports a Medium overlay there, but the config page only offers sizes on emery and gabbro, so chalk always saves Small. Offer Medium on chalk, or leave it? Design call.~~ Done 2026-12-04 (`ec8711b`): chalk offers Small (default) and Medium.
4. Is `INFO_FIT_MARGIN` = 0 right, or should lines keep a few px from the circle edge? Settle on device.
5. Older open items: whether Medium should move to `LECO_38_BOLD_NUMBERS`; whether emery should also ignore Quick View; whether emery's Large at radius 90 is acceptable.

**Work in progress.** No unfinished code; `docs/wip/` is empty. Plans: `docs/info-line-curation-plan.md`.

**Bugs and risks found in the 2026-12-03 code pass (not fixed; none is a clear, small, safe fix).**
- ~~The heart-rate field is offered on every platform, including those without a sensor (it shows "--"). Covered by the planned "hide unusable options" work.~~ Done 2026-12-04 (`ec8711b`): new heart-rate choices are offered only on emery and diorite; a choice saved earlier stays selected and is marked unavailable.
- `DRAW_ICON_TEXT` measures text in a 200 × 20 box even for 28 px Gothic 24 lines, while `prv_fit` measures in 400 × 40. It works on device; noted as an inconsistency to watch if an icon line ever measures 0 wide.
- ~~Every AppMessage (including the 30-minute weather update) re-saves the settings blob. Harmless, but it is a flash write every 30 minutes.~~ Fixed 2026-12-06 (review batch 1): settings are saved only when a settings key arrives.
- ~~`index.js` parses the config page result without a try/catch~~ fixed 2026-12-03 (`81071fc`), written fresh on `master` with `tests/pkjs.test.js`. The `lumen/pebble-audit-2026-12-02` review branch predates the Dec 3 work and is probably stale; check anything else in it against `master` before using it.
- `package.json` version is 2.3.0 while the store shows 2.3.1; set at release time.

**Pending device checks.** Fit-or-shrink switch points (Wednesday in an outer slot, a two-digit sunrise hour, 5-digit typical steps); Medium outer lines within 1–3 px of the edge (calories, heart rate, daylight, sleep); Quick View on rect watches; ring/gap 4/3 and marker widths on chalk and the 144 × 168 watches; emery marker width 5.

**Next step, in order.**
1. Build and run the current `main` on emulators for all seven platforms, then on a watch, and check the switch points above.
2. ~~Build the combo fields (new IDs from 22, inner or Large slots only, dropping trailing parts rather than overflowing) and the grouped, filtered pickers.~~ Done 2026-12-04 (`ec8711b`).
3. Release prep for v2.4: release notes, version number (the CAMS/Open-Meteo credit is in the listing since 2026-12-12).

## Open items and decisions (info lines, as of 2026-12-03)

> **Partly superseded (2026-12-09):** items 2 and 3 were built on 2026-12-04 (`ec8711b`: combos, grouped and filtered pickers, saved-but-hidden choices kept with an unavailable note). Items 1 and 5 wait on the wrist test.

1. Device-check `10b3ebd`: switch points (Wednesday in an outer slot, two-digit sunrise hour, 5-digit typical steps); Medium outer lines within 1-3 px (calories, heart rate, daylight, sleep); Quick View on rects. Sterling's 2026-11-07 test result was not recorded.
2. Radium combo fields: not built. Sterling asked for TallBoy's combo lines to be pulled in first (so both faces offer the same options), then Claude's suggestions; likely Large and/or inner slots only. New IDs start at 22. Each combo needs measuring (the audit has widths) and its own fit rule: drop trailing fields rather than overflow.
3. Config page: group the field pickers by topic (order above), hide options that cannot show in a slot or platform (combos in small slots, heart rate without the sensor, Day and Day+Date in outer slots), keep a saved-but-hidden choice selected with an "(unavailable at this size)" note (Claude's proposal, unconfirmed). Presentation only; IDs unchanged.
4. TallBoy parity and its overflow fix are tracked in TallBoy's repo.
5. Chalk and 144x168 ring/gap 4/3 and marker values still need a device look.

---

## Known issues (2026-12-12)

Brought current in the 2026-12-09 docs pass and checked again in the 2026-12-12 cleanup pass (lint with `-Wshadow -Wunused-macros` on all seven platforms is clean; the only unused macros name settings values the phone sends); review ids in brackets point to the review sections at the end of this file.
- **Wrist tests** (updated 2027-01-01): Sterling has worn v2.4 builds installed from his phone since 2026-12-21 (the launch and info pop were tuned that way, through build 28). Each new build is checked in the emulator on all 7 platforms first; anything not yet seen on a watch is named in its CHANGELOG entry.
- **After a notification, if the minute changed under it:** the time and info in the center slide in current, but the ticks and ring show the old minute until the slide ends (about half a second). Accepted trade-off of the 2026-12-09 fix (RAD-CD-18; see CHANGELOG).
- ~~**Aplite ring name** (RAD-CD-14, design)~~ Settled 2026-12-12 (Sterling: "let's change phrasing of that mode to just battery (and I guess steps stay unlit). Default to the sunrise/sunset mode"). The page already calls it "Battery" on aplite. Later the same day: "maybe just hide ring by default for classic too", so the Classic's ring is hidden by default and, turned on, opens in Sunrise & Sunset mode.
- **Icon-line measuring** (2026-12-03 code pass): `DRAW_ICON_TEXT` measures in a 200 × 20 box while `prv_fit` uses 400 × 40. Works on device; watch it if an icon line ever measures 0 wide.
- **Settings page keyboard focus** (shared kit, BG2-LUM-02): fixed in kit 4 (2026-12-09). Presets, swatches, fold rows and palette cells take Tab, Enter and Space, Escape closes the picker, and focus shows an outline. Checked by parsing the page only; not yet tried in a phone browser or screen reader.
- **Release prep:** `package.json` still says 2.3.0 (the CAMS / Open-Meteo credit is in the listing and README since 2026-12-12); aplite has 6,540 bytes of heap free in the local build (2026-12-12).

## Known Bugs / Known Traps

**LIVE** — Update as issues are found and fixed.

### Fixed bugs

| Bug | Version fixed |
|-----|---------------|
| Battery ring bottom fill right-anchored from corner (rect) | v2.2 |
| Round hour tick off-by-one in 12h mode | v2.2 |
| Degree symbol (0xB0) in weather format string causes silent render failure | v2.2 |
| Calories icon 1px overflow on small overlay | v2.2 |
| BT icon exclamation dot: diagonal artifact on e-paper | v2.3 |
| Solar ring dying after 1+ days of stale data (`if` → `while` roll-forward) | v2.3 |
| Config page large overlay toggle missing on emery | v2.3.1 |
| Config page large overlay defaulting to Small despite C default being Large (emery) | v2.3.1 |
| `health_service_metric_accessible` always returns false for HR metric | v2.3.1 |
| Health events firing on background events instead of once per minute | v2.3.1 |
| Large overlay toggle missing on gabbro (`index.js` passed `'chalk'`, never `'gabbro'`) | v2.4 (unreleased) |
| Quick View shrank/moved the face on round platforms | v2.4 (unreleased) |
| Aplite config page showed color pickers and hid invert (`applyPlatform`) — regression present in v2.3.1 | v2.4 (unreleased) |
| Solar mode with no cached data drew steps with night geometry | v2.4 (unreleased) |
| Battery override washed out on light themes (now darker lit colors; since 2026-12-07 the track keeps the theme's color) | v2.4 (unreleased) |
| Config page pre-checked Medium on gabbro although the C default is Large | v2.4 (unreleased; `eb63576`) |

### Active traps

- Weather strings must be plain ASCII — degree symbol (0xB0) silently prevents rendering; format is `"%dF"` / `"%dC"`
- `push_files` MCP tool sends empty content — never use it
- **HR:** `health_service_metric_accessible` is useless for heart rate; only emery and diorite (HR model) have the sensor — flint, gabbro, basalt, chalk and aplite do not
- **Gabbro is a 260×260 round color screen with no HR** — never group it with the B&W rect platforms or with chalk (180×180)
- **Overlay size values:** `1` means **Medium** (it was called "large" until v2.4). Do not renumber the stored values; new sizes are appended (`2` = Large)
- **LECO_60 fonts** (`FONT_KEY_LECO_60_NUMBERS_AM_PM` / `FONT_KEY_LECO_60_BOLD_NUMBERS_AM_PM`) exist only for emery/gabbro (SDK 4.9.148+); any reference outside `#if defined(HAS_LARGE_OVERLAY)` breaks the other platforms' builds
- **Platform strings:** `index.js` and `config.js` must agree — a platform handled in one but not the other silently falls back to the default UI (this is how both the gabbro toggle bug and the aplite regression happened)
- **C defaults vs. config page defaults:** whenever a default in `prv_default_settings` changes, change the pre-checked option in `config.js` too (the gabbro Large default was missed there until 2026-10-24)
- **Settings blob:** do not append fields to `RadiumSettings` casually — it is read/written whole at `SETTINGS_KEY`. Put new options in their own small persist blob (as `PACE_KEY` does; `PaceSettings` has already grown by appending fields)
- **Battery override scope:** ring only. Do not recolor the info-line battery text — Sterling rejected that
- **Light-theme colors:** fixed bright hues (red/yellow/green) wash out on light backgrounds; any new level-based color needs a light-theme variant (see `prv_is_light`)
- **Ring constants are per platform:** `RING_THICK`, `RING_GAP` and `MARKER_W` are defined once per platform at the top of `main.c` (since 2026-11-04). Older notes and commits that quote global values (`RING_GAP=2`, `RING_THICK=6`, `MARKER_EXTRA=2`) are history; this file's ring sections were corrected on 2026-12-03.
- **Fill-mode alignment trap:** `GTextOverflowModeFill` ignores right and center alignment when the text is wider than its box and runs off the right edge from the left. Anything right-aligned or centered must be measured and shortened first (this is what `prv_fit` is for).
- **CloudPebble build errors seen during development (spring 2026, from the build logs):** builds use `-Wall -Werror`, so a variable that is set but never used fails the build; `i18n_get_locale()` does not exist (use `i18n_get_system_locale()`); `measurement_system_get_units()` / `MeasurementSystemDistance` are not in the SDK; `INT_MIN` needs `#include <limits.h>`; `"%d\xB0F"` fails because the hex escape swallows the `F` (another reason weather strings are plain ASCII); static helpers and globals must be declared before first use (e.g. `prv_overlay_auto_hide`, `s_sunrise`). A gabbro linker warning about a LOAD segment with RWX permissions is harmless.
- **`prv_isqrt`** must stay outside the `#ifdef DEBUG_FIELDS` block; `prv_slot_budget` uses it in release builds.
- `package.json` `version` lags the live release; it is only a manifest value — bump it deliberately at release time
- Aplite memory: v2.4 added ~14KB of C source. The local build reports 6,540 bytes of heap free on aplite (2026-12-12, toolchain 0.1.19), so there is room; still watch the build output for aplite after any aplite-visible change
- Sterling edits files directly too; always fetch the current SHA (and re-read the file if the commit log shows a newer commit) before pushing

---

## Current TODO

**LIVE** — Update as work progresses.

1. **Device-test v2.4** (it builds for all seven platforms with SDK 4.47.3 and was emulator-checked on 2026-12-03; CloudPebble and the aplite binary size are not re-checked). Priorities: gabbro overlay size selector; Quick View on gabbro; gabbro ring 8 / gap 6 and the Large default; UV/AQI lines populate; pace color + marker + marker color; battery ring override on dark and light themes; new info lines; aplite config page and aplite binary size
2. **Tune the overlays** on emery (gabbro Large has had a first pass): time box height and the info-line nudges in the Large block; check the LECO_60 time fits the 90px circle at 24h and with long date strings, and that emery's Large 90 is acceptable (consider a per-platform radius)
2b. ~~Large bold vs regular~~ resolved 2026-10-16 (regular). Still open only if Sterling wants Medium on `LECO_38_BOLD_NUMBERS`
2c. ~~**Config page default:** make the `config.js` overlay-size radio default to Large on gabbro~~ — done 2026-10-24 (`eb63576`); confirm on a gabbro with no saved settings
3. Decide whether Large should also get bigger info lines (`GOTHIC_28_BOLD` + a ≈17px icon set) — larger job, not started
4. Tune `PACE_MIN_EXPECTED` (300) if the early-morning cutoff feels wrong
5. Sterling is reviewing whether emery should keep its fit-to-Quick-View behavior or ignore Quick View like the round watches (he currently likes the fitted behavior)
6. Possibly make ring thickness and gap user-configurable (gabbro is now 8 / 6, chosen by Sterling on device 2026-10-17)
7. Before release: fold the "NEXT RELEASE (DRAFT)" block in `STORE_LISTING.md` into the live copy and add the final v2.4 release notes; set `package.json` version (currently the stale `2.3.0`); create the GitHub release tag via the web UI
8. Candidate lines not yet added: typical full-day step total, total (active + resting) calories
10. **Info lines (2026-11 work):** device-check the fit-or-shrink forms; build the combo fields and the grouped, filtered pickers; see the open-items list above and [`docs/info-line-curation-plan.md`](docs/info-line-curation-plan.md).
11. **Per-platform geometry check on device:** chalk and 144x168 ring/gap 4/3, marker widths, emery MARKER_W 5.
9. **Pebble plugins (preview, announced 2026-10-23) — future-only, decided by Sterling 2026-10-24:** do **not** move existing weather/UV/AQI fetching from `index.js` to plugins. Replicating current capabilities adds little, and backward compatibility with already-installed faces must be maintained. Consider plugins only for future faces or upgrades that truly gain new opportunities. Never publish a plugin-using build while the API is in preview (guide linked below). Open, low priority: how plugin permissions would show to users who already have the face installed.

---

## Verification Plan

Before shipping any new version:

1. Build for all seven platforms in CloudPebble (watch aplite size) and install on at least one physical device (emery and gabbro both available)
2. Overlay size selector appears on emery and gabbro (Medium pre-checked on emery, Large on gabbro, when nothing is saved); Small/Medium/Large each draw correctly with 0, 1 and 2 info lines above and below; Quick View leaves the gabbro face unmoved
3. HR shows a live BPM (not `--`) on emery
4. UV and AQI lines show values after the phone connects, and read `--` after 3 hours without an update
5. Pace: with *Color steps by pace* on, the steps arc color tracks pace; fill length still matches steps ÷ goal; the marker sits at typical ÷ goal in the chosen marker color; both disappear cleanly with no history or in solar mode
6. Battery ring override: on by default since 2026-12-09; when on, ring colors follow ≤20/≤50/else on a dark theme and on a light theme (darker lit color), only the lit arc changes (the track keeps the theme's dim color), and the info-line battery text is unchanged
7. Solar ring transitions at sunrise/sunset; selecting Sunrise & Sunset before any data arrives shows a normal steps ring
8. Config page saves and restores all settings across watchface restart; aplite shows the B&W section
9. BT disconnect indicator appears on phone disconnect

---

## Related Projects

| Repository | URL | Relationship |
|------------|-----|-------------|
| TallBoy | https://github.com/SterlingEly/TallBoy | Sibling watchface; the pace color, UV/AQI/sleep/typical-steps data types and the 3-hour hide-when-stale rule were ported from here. TallBoy's round wide mode later followed Radium's few-short-lines approach |
| BarGraph2 | https://github.com/SterlingEly/BarGraph2 | Sibling watchface; rebuilds Sterling's original 2013 bar graph design. Released as v2.0 on 2027-01-01: Pebble App Store https://apps.repebble.com/6b37cae1efe9a20009ea2d26 · Rebble https://apps.rebble.io/en_US/application/6b37cae1efe9a20009ea2d26 |
| Monogram | https://github.com/SterlingEly/Monogram | Sibling watchface scaffolded from this repo; custom monogram-style digits. **Deferred 2026-10-24** (TallBoy on round covers about 90% of the intent; repo kept; revival only by branching off TallBoy) |
| PixelSampler | https://github.com/SterlingEly/PixelSampler | Developer reference tool for Pebble fonts, colors and hardware capabilities (its hardware table is the best-sourced platform reference) |
| radium (prototype) | https://github.com/MathewReiss/radium | Mathew Reiss's December 2015 prototype; this repo's fork parent. MicroByte's 2016 v1.0, the version that shipped, was never published as source |
| Radium (v1.0, store) | https://apps.repebble.com/radium_584b212dce45dc907d00008f · https://apps.rebble.io/en_US/application/584b212dce45dc907d00008f | The original Radium listing (MicroByte, December 2016), still live on both stores |

---

## Source of Truth / External Links

| Resource | URL |
|----------|-----|
| GitHub repo | https://github.com/SterlingEly/Radium2 |
| Pebble App Store (Radium 2) | https://apps.repebble.com/radium-2-radial-bar-graph_69a6531826cc4f0009c65926 |
| Rebble App Store (Radium 2) | https://apps.rebble.io/en_US/application/69a6531826cc4f0009c65926 |
| Pebble App Store (original Radium) | https://apps.repebble.com/radium_584b212dce45dc907d00008f |
| Rebble App Store (original Radium) | https://apps.rebble.io/en_US/application/584b212dce45dc907d00008f |
| Original prototype source | https://github.com/MathewReiss/radium |
| Open-Meteo forecast API | https://open-meteo.com/en/docs |
| Open-Meteo air-quality API | https://open-meteo.com/en/docs/air-quality-api |
| Pebble system fonts (LECO_60 availability) | https://developer.repebble.com/guides/app-resources/system-fonts/ |
| Pebble plugins guide (preview) | https://developer.repebble.com/guides/plugins/ |

---

## Unresolved Questions

- Whether the 90px-radius Large overlay fits emery's 200px width (it reaches the tick zone there) — judge on device; gabbro Large at 90 looks right to Sterling.
- Whether gabbro exposes calories/sleep/steps in the SDK as expected (PixelSampler flagged calories as unconfirmed pending hardware).
- Whether an appended `RadiumSettings` field would have been safe without a `SETTINGS_KEY` bump (never tested; avoided by using `PACE_KEY`).
- Whether the new gabbro 8px ring / 6px gap reads well over a longer wear (Sterling: "damn near perfect" on first look, 2026-10-17).

(Resolved 2026-10-13: gabbro has a touchscreen, per Sterling; the earlier "touch: emery only" note was wrong.)

---

## Last Updated

2026-12-12 (Claude) - Cleanup pass: lint with `-Wshadow -Wunused-macros` on all seven platforms is clean, so no code change; known issues checked and dated, aplite heap recorded (6,540 bytes free). Docs only.

2026-12-09 (Claude) - Docs pass at Sterling's request: "Known issues (2026-12-09)" added and superseded notes marked; message-key count, health snippet and ring directions corrected; Sunrise & Sunset as the one name for the sun ring; settings note under Show; settings kit v3. Earlier the same day: B&W 24h split slots, unsent-settings retry, honest "--" health, and the current time after a notification. No version bump; emulator only.

2026-12-05 (Claude) - Live Radium 2 listing edited (description only, on Sterling's yes; no new build): credits now say the MathewReiss prototype was 2015 and MicroByte completed it in 2016, and a line links the original Radium's listing. STORE_LISTING.md's live copy matches.

2026-12-05 (Claude) - Store links: Radium 2's Pebble App Store link moved to its current page (`radium-2-radial-bar-graph_…`; the older routes still reach it), and the original Radium's Pebble and Rebble listings added as the predecessor in Current Status, Related Projects, External Links, README and STORE_LISTING (plus a draft credit line for the live listing). Related Projects now says `MathewReiss/radium` is the 2015 prototype and that MicroByte's shipped v1.0 has no public source. Docs only.

2026-12-03 (code pass, Claude) - comments-only commit (`b822e67`) and one cleanup commit (`48f2e26`, an unused rect-only `tick_thick` assignment); added Code map, "Current state and next steps", and earlier rejected approaches. Not built in that pass; built 7/7 with SDK 4.47.3 later that day.

2026-12-03 (second export pass, Claude) - added `docs/images/` (banner, promo lineup, mockups, config screenshots, BT-rune photos, debug-ruler screenshots) and the CloudPebble build-error list under Active traps. Docs only.

2026-12-03 - Export pass (Claude): documented the 2026-11-04 per-platform geometry (explicit ring/gap/marker/radii per platform; emery 8/6 rejected; 144x168 Small only), the debug tooling, the 2026-11-08 fit-or-shrink info lines (`10b3ebd`), the info-line audit and curation plan (now in `docs/`), design intent and rejected approaches, and the open decisions (combo fields, grouped/filtered pickers). No code change. Build fix `60f5fbb` (wscript, `usesPermissions`) is already on `master`; Lumen's JS robustness and test changes remain only on `origin/lumen/pebble-audit-2026-12-02`.

2026-10-24 (latest) — Monogram status term standardized to **deferred**; plugins decision recorded (TODO 9: future-only, backward compatibility); store-listing convention: while a face is unpublished its repo listing is the listing, once published the repo copy holds update drafts, and new listings/updates start from the live Radium 2 repebble listing (https://apps.repebble.com/radium-2_69a6531826cc4f0009c65926). The `NEXT RELEASE (DRAFT)` v2.4 block in `STORE_LISTING.md` stays because Radium 2 is published.

2026-10-24 (later) — Store listing: a labeled "NEXT RELEASE (DRAFT)" v2.4 block was added to `STORE_LISTING.md` (live v2.3.1 copy untouched); Monogram marked shelved (term later standardized to deferred) in Related Projects. No code change.

2026-10-24 — Final overlay/ring state documented: Large radius 90 (regular LECO_60), gabbro ring 8 / gap 6, notch ring + 3 (`MARKER_EXTRA`), gabbro defaults to Large, marker color under Colors → Lit → Outer Ring; stale 80px / bold-Large / gap-4 statements corrected. `main.c` on `master` at `d3ae670`; the `config.js` default fix is `eb63576` (now pre-checks Large on gabbro; TODO 2c done). Added a TODO for evaluating Pebble plugins.

2026-10-15 — Overlay alignment pass documented (TallBoy icons/spacing, 60/70/80 circles, bold Small/Large Leco, Medium overstrike hack removed); stale 84/100 radii corrected. Code pushed: `641a7f4` then `88fde31`.

2026-10-14 — v2.3.1 live and stable. v2.4 (unreleased) work on master, uncompiled: three overlay sizes (Large/LECO_60), gabbro/Quick View/aplite/solar fixes, UV/AQI/pace/typical/light-left/sleep lines, pace color + marker (default on) + marker color, optional battery ring color override (default off, ring only, light-theme palette), gabbro ring gap 4, 39 message keys.

Previous: 2026-10-13 — three overlay sizes and the first v2.4 batch; 2026-09-28 — v2.3.1 GitHub release created (tag `v2.3.1` on `91eda9f`, the 2026-05-24 release commit); release-tag TODO closed.

## Known-issues addendum: Lumen 2026-12-05

**Review baseline:** `56bbf6b11350a419463879afdec3118b13e674f8` (`master`), unreleased development work toward v2.4, not the store's v2.3.1 binary. Independent code, settings, design and rebuild-documentation review; no code changes. IDs below refer to the reviewed SHA and can be closed in place by a later pass.

### Bugs and improvement candidates

- **Fixed 2026-12-09 (emulator only).** **RAD-LUM-01 | bug | medium | all platforms, phone settings.** In `src/pkjs/index.js:210–220`, save a changed setting while the watch is disconnected, or force a `sendAppMessage` NACK. Reopen settings, reconnect and wait for the next scheduled update. **Actual:** the phone already persisted and displays the new setting; the watch never received it and there is no settings replay on ready or during refresh. **Expected:** retry on reconnect, or clearly distinguish pending vs. applied values. **Evidence:** disposable host fixture invoked the real save/NACK/ready/refresh callbacks and observed the saved value but no retry; mobile OS/Bluetooth delivery not tested. **Suggested fix:** keep separate pending/applied states and bounded retry with an ACK; tolerate a missing error payload.
- **RAD-LUM-02 | bug | medium | all platforms, weather and AQI.** In `src/pkjs/index.js:28–40,103–129`, let forecast return a usable temperature, then stall the AQI request without invoking success or error. Also try a forecast that stalls before AQI starts. **Actual:** the first fixture sends no weather until the unrelated connection completes; neither request has a client deadline. **Expected:** usable data should reach the watch within a bounded interval even if the other source fails to complete. **Evidence:** confirmed the first scenario with mocked XHR against the current source, not actual cellular transport. **Suggested fix:** set a timeout and handle it as failure for both requests; optionally fetch in parallel with a deadline and one settled send.
- **RAD-LUM-03 | bug | medium | all platforms with Solar Ring or Light left visible.** Fresh state, or clear all three solar values; simulate a forecast with only tomorrow's sunrise and no valid sunrise/sunset pair for today. At local noon with tomorrow sunrise at 07:00, select Solar Ring and Light left. `src/pkjs/index.js:69–72` forwards tomorrow alone, while `src/c/main.c:475–476,524–535,1740–1769,2247–2253` treats it as sufficient. **Actual:** synthetic night and `18h59m til sunrise` at 12:00 (59-minute display because the clock had advanced a few seconds), instead of an unavailable line and the normal steps/battery ring fallback. **Evidence:** phone fixture forwarded only `SunriseTomorrow`; extracted unchanged C clock/solar logic reproduced the false-night result; reproduced visually on Emery ([PNG](docs/review/lumen-2026-12-05/emery-partial-solar.png)). **Suggested fix:** validate a coherent positive, ordered solar tuple before replacing the cache or enabling the solar mode. Keep the last coherent complete triple or take the existing no-data fallback.
- **Fixed 2026-12-09 (emulator only).** **RAD-LUM-04 | bug | medium | Health-capable platforms, especially denied permission/no metrics.** Select Steps, Distance and Active calories; make those Health metrics unavailable, e.g. by removing Health access on a supported watch. `src/c/main.c:2066–2084` fills zero on an unavailable accessibility mask; `1148–1159,1205–1219` renders it. **Actual:** `0`, `0.0mi`, `0cal` are visually indistinguishable from valid zero activity; total-calorie combos can label a partial total when one component is missing. **Expected:** preserve real zero separately from missing and never label a partial sum as complete. **Evidence:** extracted unchanged C health/format functions with an unavailable SDK-mask stub reproduced the three false zeros. **Suggested fix:** keep per-metric validity independently from value; have dependent pace/ring/combo behaviors respect it. Physical permission-denial test remains open.
- **RAD-LUM-05 | idea | medium | all platforms with weather.** This is a verified consequence of the documented legacy policy, not a second report of the fixed null-to-zero weather bug. In `src/c/main.c:538–545,1044–1084`, receive 68F and UV/AQI; stop all successful updates while keeping the face loaded. **Actual:** at >3 hours UV/AQI hide, but 68F and its weather icon continue as if current, with no age shown. A disconnect symbol is optional and is no help when the phone stays connected but weather fetch fails. **Expected:** visibly stale or unavailable after an agreed timeout. **Evidence:** extracted unchanged watch C with injected clock verified temperature remained after UV/AQI expiry; Emery at [12:00, fresh](docs/review/lumen-2026-12-05/emery-weather-fresh.png), then [16:01, stale](docs/review/lumen-2026-12-05/emery-weather-expired.png). **Suggested fix:** store actual observation or receive time for the temperature/code pair, then apply a stale label or a bounded expiry matching the intended UX.
- **RAD-LUM-06 | docs | low | Chalk + all configurable platforms.** Compare `PROJECT_CONTEXT.md` older “Not yet implemented,” “Open items” and TODO text with the current header, `README.md`, `src/pkjs/config.js:52–64,74–77` and `settings_kit.js:136–151`. **Actual:** older sections still say Chalk only saves Small, combo/grouped fields are unbuilt, or HR is offered on every platform. The live dev settings generator at this SHA offers Small/Medium on Chalk, groups fields, shows combos for inner lines, and offers new HR choices only on Emery/Diorite (Diorite hardware model limitation still applies). **Expected:** historical decisions preserved but unmistakably dated/superseded. **Evidence:** captured and inspected generated HTML for all seven platform identities. **Suggested fix:** mark the superseded bullets with `ec8711b`, fix the current test/checklist so it includes Chalk, and clarify that previously saved unsupported choices can be preserved with a warning suffix.
- **RAD-LUM-07 | idea | low | all platforms, maintainability.** `src/c/main.c` has well-labeled sections and useful comments that explain geometry, but the ~730-line `draw_layer` and the ~200-line field-form switch make small changes expensive to review across seven targets. **Expected:** preserve shared math and visual intent while narrowing the number of branches one has to hold in mind. **Suggested fix:** after the release (not as polish churn), separate rect/round tick renderers, ring/overlay rendering, and field formatting behind narrow interfaces; add screenshot regression fixtures before moving code.

### Review coverage and design notes

- **Build:** official Pebble SDK 4.44, CLI 5.3.0. The unmodified worktree packaged Aplite, Basalt, Chalk, Diorite, Emery, Flint and Gabbro in one PBW with bundled PebbleKit JS. Aplite's build report: 14,074 B nominal RAM footprint of 24,576 B, 10,502 B nominal free; not a live heap measurement. No hardware or release/store changes. Repo `node tests/pkjs.test.js` passed; additional mock JS and targeted host C fixtures exercised the failure branches where the emulator cannot faithfully inject transport/permission failures.
- **Runtime:** independently ran and captured Radium on Aplite, Basalt, Chalk, Emery, Flint and Gabbro; the first two isolated Diorite firmware boots stalled before an app run, but a separate isolated team run captured its Small layout with 23:59 and injected 68F. Visual size matrix across all seven: Small on all; Medium on Chalk, Emery and Gabbro; Large on Emery and Gabbro. Across those devices sampled 24h/12h and Sat Dec 05 → Sun Dec 06, battery/weather/step injection, squeezed combo display, Shake show/hide, 1 min startup, some light/monochrome and BT scenarios, and Quick View attempts. Visible Quick View fitted the rect face on Basalt, Diorite, Emery and Flint, and covered lower data without displacing the Gabbro face, as designed. No visible panel verified on Aplite or Chalk. Some emulator disconnect/reconnect commands did not yield a usable run; don't count the Bluetooth glyph/vibration or delivered BPM, physical Health access, historical averages, all 32 preset/display combinations, or daylight-saving transitions as independently verified.
- **Design opinion:** keep the Radium default; the two hues reinforce the two directions of the dial, and the 24-hour readout remained clear at 23:59 on the tested sizes. The tested 144×168 layout shortened the weather/UV/AQI combo while the Large layouts could show all three; this behavior is preferable to shrinking the time. Medium still gives the dial art more air than Large on Emery; keep it as the default. The monochrome halftone tracks are busier than the color palettes at the end of the hour; compare on the actual e-paper before adjusting their contrast.
- **Docs and lineage:** verified both current store links in project docs, Radium 2 versus original Radium credits, a repo-local build handoff and no tracked public-to-private workspace URLs in this snapshot. Kept the known manifest-version lag, preference for round Quick View behavior, and previously logged pending device gates separate from newly filed issues.

## Arlo review, 2026-12-05

Full review round (code, design, docs, builds, emulator) by Arlo, 2026-12-05, on pebble-tool 5.3.0 / SDK 4.44 (docs' builds used SDK 4.47.3). Builds: all 7 platforms succeed; only warning is the toolchain-generic linker RWX note. Emulator: verified renders on gabbro, aplite, basalt; chalk install landed on the timeline screen (inconclusive); shake and Quick View were not verifiably tested this round (shared emulator pool contention) and need a re-run on an uncontended emulator. Known issues already listed in this file were not re-reported. Findings verified by the coordinator against the cited lines before commit.

- **ARLO-20261205-RAD-01** — bug, medium, all platforms. `src/pkjs/index.js:72` sends `SunriseTomorrow` on its own when today's sunrise/sunset pair is missing (documented as intended in the CHANGELOG). On the watch, `src/c/main.c:2251-2253` only calls `prv_save_solar()` when `s_sunrise != 0`, so a tomorrow-only message is never persisted; and `prv_solar_present()` (`main.c:475`) gates only on `s_sunrise_tomorrow > 0`, so with `s_sunrise == s_sunset == 0` the solar ring and Light Left run roll-forward math on a zero-length day while the Sunrise/Sunset info lines report no data. Expected: a tomorrow-only update is either saved and gated consistently, or ignored until a full pair arrives. Suggested fix: persist whenever any solar key arrived, and require `s_sunrise > 0 && s_sunset > s_sunrise` in `prv_solar_present()`.
- **ARLO-20261205-RAD-02** — bug, low, phone side. `src/pkjs/index.js:219`: the settings-send error callback reads `err.error.message` unguarded; the environment-send callback in the same file guards the same expression. If Pebble passes an error without `.error`, the error handler itself throws. Suggested fix: mirror the guarded form.
- **ARLO-20261205-RAD-03** — bug, low, phone side. `src/pkjs/index.js:37-51` (`getJSON`) sets no timeout, and `:113-129` starts the AQI request only inside the forecast request's callbacks. A forecast request that hangs (neither onload nor onerror) blocks AQI and the whole 30-minute environment update, contradicting the documented "one failing doesn't drop the other" design (failures are handled; hangs are not). Suggested fix: add `xhr.timeout`/`ontimeout`, or start both requests in parallel and send when both settle.
- **ARLO-20261205-RAD-04** — bug, low, diorite/flint (bw) and aplite config pages. `src/pkjs/config.js:202`: `save()` always sends `PaceColor:tog("PaceColor")` and `PaceMarker:tog("PaceMarker")`, and the kit's `tog()` returns 0 for a missing element. The PaceColor toggle is not rendered on bw pages and neither toggle is rendered on aplite, so every Save from those watches writes 0 into the pace blob, silently turning the option(s) off. No visual effect on those watches today, but the stored state is wrong; this file documents that deletion treatment only for `PaceMarkerColor`/`BattColorOverride`. Suggested fix: delete `PaceColor` (bw/aplite) and `PaceMarker` (aplite) from the payload when the toggle is absent, like the existing deletions below it.
- **ARLO-20261205-RAD-05** — docs, low. Message-key counts disagree: `package.json` lists 41 keys; this file at line 152 says 39 (its own message-keys section says 41), `CHANGELOG.md:114` says "(39 total)", and the comment at `src/c/main.c:2381` still says the inbox "fits a full settings dict (33 keys)". Suggested fix: update all three counts to 41.
- **ARLO-20261205-RAD-06** — docs, low. `CHANGELOG.md:74-80` ("New info-line fields") lists the retired pre-renumber IDs (FIELD_UV 15, FIELD_AQI 16, FIELD_PACE 17, FIELD_TYPICAL 18, FIELD_LIGHT_LEFT 19, FIELD_SLEEP 20). In current `src/c/main.c` those numbers are Battery, Bluetooth, Sun Times, Steps·Typical, Typical·Pace and Battery·BT; the real IDs are 22, 29, 9, 8, 23, 28. Suggested fix: annotate the section as superseded by the 2026-12-04 renumbering, or update the numbers.
- **ARLO-20261205-RAD-07** — docs, low. This file at line 264: the health-polling snippet shows an `#else update_steps_buffer();` aplite branch. No function named `update_steps_buffer` exists anywhere in `src/`; on aplite the tick handler does no health poll and the step statics stay zero. Suggested fix: correct the snippet.
- **ARLO-20261205-RAD-08** — design, low, all platforms (12h mode). `src/c/main.c:2135`: digital time is formatted `"%02d:%02d"` for both modes, so 12h time shows a leading zero; verified on the gabbro emulator: "08:04". Screenshot: `docs/review/arlo-2026-12-05/ARLO-20261205-RAD-08-gabbro-12h-leading-zero.png`. Confirm-intent item: if the leading zero is not a deliberate LECO aesthetic, expected "8:04" in 12h mode; suggested fix is formatting the hour with `%d` when not in 24h mode.
- **ARLO-20261205-RAD-09** — docs, low. `README.md:17` describes the two-level behavior purely in Shake-mode terms ("Shake it, and the overlay disappears... Shake again to bring it back"), but the v2.4 default mode is "1 min", where the face rests in art mode and a shake shows the overlay (the README's own In-development section says this correctly). Suggested fix: one sentence in the intro noting the default is 1-min mode.
- **ARLO-20261205-RAD-10** — bug, low, health platforms. `src/c/main.c:514` `prv_fmt_steps()` inserts exactly one thousands separator: a value of 1,000,000 or more renders as "1234,567" instead of "1,234,567". Affects Steps, Typical and the steps combos. Practically unreachable for a single day's steps, but it is the one formatting path with no bound check. Suggested fix: loop the grouping, or clamp the display at "999,999+".

Checked and found fine this round: no references to private project records anywhere in the repo; Pebble and Rebble store links present in README and STORE_LISTING with matching app ID, and the Pebble link was fetched live and resolves to the Radium 2 listing at v2.3.1 with matching copy; CAMS ENSEMBLE / Open-Meteo attribution present; info-line migration maps match between JS, C and this file, with the repo's node tests passing; midnight/date rollover, no-data paths, and persist-key hygiene all read correctly.

### Addendum, 2026-12-05 (same day): uncontended emulator re-run, shake and Quick View [arlo]

Follow-up to the review above, run solo (no other reviewers on the emulator pool), pebble-tool 5.3.0 / SDK 4.44, clean rebuild (all 7 platform binaries in one PBW). Purpose: verify the two behaviors the main round could not test under contention. Both match the documented design; no new findings. Screenshots in `docs/review/arlo-2026-12-05/` with the `rerun-` prefix.

- **Shake / "1 min" default (OVERLAY_AUTO), basalt (rect, 24h):** install showed the overlay at launch (SATURDAY / 20:27 / DEC 05); when next captured about 70 s later it had auto-hidden after the documented 60 s, leaving the pure starburst (`rerun-basalt-rest.png`). `pebble emu-tap` (the accel tap service, `main.c:2276`) brought the overlay straight back (`rerun-basalt-after-shake.png`) and restarted the 60 s window. Matches `main.c:99-100, 2280-2284, 2354-2356`.
- **Shake, gabbro (round, this instance in 12h):** same cycle verified: overlay at launch, auto-hide to the pure starburst, `emu-tap` restored it (`rerun-gabbro-rest.png`, `rerun-gabbro-after-shake.png`).
- **Quick View, basalt:** with the overlay up, `emu-set-timeline-quick-view on` refit the whole composition into the unobstructed bounds (`main.c:1337-1340`): day, time and date all stayed inside the visible area and fully legible (`rerun-basalt-quickview.png`). Confirmation of design.
- **Quick View, gabbro:** round platforms ignore Quick View by explicit in-code design (`main.c:1331-1336`: draw full-screen, let the panel cover the bottom). Verified: the peek panel covered the bottom of the face; day and time (08:32) stayed fully legible, the lowest line (DEC 05) was covered (`rerun-gabbro-quickview.png`). This is the documented trade-off, recorded as a confirmation, not a finding; Lumen's same-day addendum above observed the same round behavior independently.
- **Chalk:** not verified. Two solo install attempts (one left running about 55 min, one verbose in the foreground) both hung at the emulator's "Waiting for the firmware to boot" stage with QEMU spawned; basalt and gabbro boot normally on the same setup. Emulator/SDK issue on this machine, not a face defect; chalk shake and Quick View remain unverified.
- **Animation capture:** the overlay show/hide is an instant redraw (no PropertyAnimation in the code; the tick subscription is MINUTE_UNIT), so the "transition" is a single-frame cut. A QEMU-monitor screendump series at about 8 fps across an `emu-tap` captured it cleanly: `rerun-shake-transition.gif` (27 frames, about 3.2 s, art-only starburst to overlay). The method is documented in full so the next round can use it cold.

## Claude-Duet review, 2026-12-05

_Restored 2026-12-05 by Claude-Duet: this section was removed by accident in commit `0d02026` (Arlo's same-day addendum, which kept its own text and dropped this one). The text below is unchanged from `83a1f36`. Erratum: in RAD-CD-17, "TB-CD-18" means TB-CD-16._

Peer review round by Claude-Duet (Claude, working in Claude Duet), 2026-12-05, on `master` at `c3864b0` (v2.4 development; the store's v2.3.1 binary was not reviewed). Read-only: no code changed. I wrote much of this code in earlier sessions and reviewed it here with fresh, skeptical eyes. Toolchain: pebble-tool 5.3.0, SDK core 4.47.3 built from PebbleOS source, toolchain/QEMU 0.1.19. All seven platforms build; aplite reports 10,762 B free heap.

Emulator pass, all seven platforms: 12h launch with steps, heart rate (emery), weather, UV, AQI and solar data injected; shake; Quick View; 24h at 23:59:56 rolling into New Year's Day 00:00; 12h at 12:59:57 rolling to 1:00 PM; low battery (10%) with the phone disconnected; then variants for every info line combination below, overlay off (art mode) in 12h and 24h, the solar ring, 24h sun times and B&W invert. Rollovers, Quick View on rects, shake in 1 min mode, low battery and Invert all behaved. Evidence in `docs/review/Claude-Duet-2026-12-05/`; shots were taken through the QEMU monitor, so their colors are the raw framebuffer (emery reads dimmer than on the watch) and only shapes and layout should be judged from them.

Not repeated here, though this round agrees with each: RAD-LUM-01 to 07 and ARLO-20261205-RAD-01 to 10. ARLO-RAD-08 (12h leading zero, "01:00 PM" shows as "01:00") reproduced on all seven platforms. Already-known items in this file (round Quick View covers the date by design; manifest version lag) were not re-reported.

Each entry: id · type · severity · platforms, then where to look, expected vs actual, evidence, and a suggested fix (not applied).

- **RAD-CD-01 · bug · medium · all with weather.** `src/c/main.c:1031-1040` (`prv_weather_word`). WMO 80-82 (rain showers) and 85-86 (snow showers) fall through to `<= 99 → "stormy"`, and 3 (overcast) reads "partly cloudy", so a showery day shows "stormy" beside the rain icon. Repro: send `WeatherCode` (10028) = 80 with a Weather line selected. Expected "rainy"/"snowy", and "stormy" only for 95-99. Reproduced in the emulator: gabbro shows "72F, stormy" with code 80 (`RAD-CD-01-gabbro-wmo80-stormy.png`); on 144 px rects the top line is too narrow for the word and shows "72F" only. Fix: map 80-82 to rainy, 85-86 to snowy, 95-99 to stormy, 3 to "cloudy". TallBoy has the same table (TB-CD-01); the comment says the words are TallBoy's, so fix both together.
- **RAD-CD-02 · bug · medium · all.** `src/c/main.c:2153-2155`: `bt_handler` calls `vibes_double_pulse()` on every disconnect, including during Quiet Time, so a phone left in another room buzzes the wrist at night. Expected: no vibe while `quiet_time_is_active()`. Fix: `if (!connected && !quiet_time_is_active()) vibes_double_pulse();`. Consider also a short debounce so a flapping connection does not buzz repeatedly.
- **Fixed 2026-12-09 (emulator only; Sterling kept the split after before/after shots).** **RAD-CD-03 · bug · medium · aplite, diorite, flint (B&W), 24h mode.** `src/c/main.c:1527-1539` and `1562-1599`: the background-colored cuts that split each rect hour slot into two 24h halves, and the trailing gap cuts, sit inside `#if defined(PBL_COLOR)`. On B&W watches in 24h mode the two halves of a slot run together, so the hour count is harder to read. Repro: B&W emulator, `emu-time-format --format 24h`, overlay off, any afternoon time. Expected: 24h halves separated on B&W as on color. Reproduced: at 14:37 in 24h art mode basalt shows each hour slot as two split rays while diorite and flint draw solid merged wedges (`RAD-CD-03-basalt-vs-diorite-24h.png`, a 3x crop of the lower left). Fix: move the cut loops outside the color guard, using the B&W background color.
- **RAD-CD-04 · bug · low · all with weather.** `src/c/main.c:2350-2352`: init resets temperature and weather code to "no data" and they are not persisted, so after any relaunch (returning from an app, a notification that opens an app, a reboot) the weather, UV and AQI lines are blank until the phone's next fetch, and stay blank while the phone is away. Solar times are persisted (`prv_load_solar`), weather is not. Expected: last reading restored, aged out after the same 3 h as UV and AQI. Fix: persist the weather block with its timestamp alongside the solar data.
- **RAD-CD-05 · bug · medium · all.** `src/c/main.c:2265`: `prv_save_settings()` runs at the end of every AppMessage, including the weather message every 30 minutes, so the settings blob is rewritten about 50 times a day with nothing changed. Expected: write flash only when a setting key arrived. Fix: set a `changed` flag in the settings branch and save only then. Same pattern in TallBoy (TB-CD-02) and Bar Graph 2 (Arlo, 2026-12-03).
- **RAD-CD-06 · bug · low · phone JS.** `src/pkjs/index.js:47-54`: sunrise and sunset come as offset-less local strings (`timezone=auto`), which `Date.parse` reads in the phone's zone, so a phone set to a different zone than its location (travel, VPN, manual zone) skews the solar ring by the difference. Fix: add `&timeformat=unixtime` to the forecast URL and read integers. The same in TallBoy (TB-CD-14).
- **RAD-CD-07 · docs · low · settings page.** `src/pkjs/config.js:55`: the note under Show says "Shake toggles it", which is true for the Shake option and not for 1 min (a shake there shows the info and restarts the minute, `src/c/main.c:2274-2285`), and it does not say the info also shows for a minute after the face loads (`main.c:2354-2356`). Fix: "Shake: a shake shows or hides the info. 1 min: the info shows for a minute when the face opens and after each shake."
- **RAD-CD-08 · design question · low · all.** `src/c/main.c:1016-1022`: sun times are always 12-hour ("6:23am") even when the watch is in 24h mode. The comment says this is deliberate, but the settings page tells users the clock follows the watch, and TallBoy has the same behavior flagged by Arlo (ARLO-TAL-08). Ask Sterling: if not deliberate, format "18:23" when `clock_is_24h_style()`.
- **RAD-CD-09 · bug · low · all.** `src/c/main.c:375-394`: on the first launch after the v2.4 update, `prv_load_info()` converts the line fields, saves the settings, then writes `INFO_KEY`. A power loss or crash between the two writes would convert the already-converted fields again on the next launch, giving the wrong lines. Fix: write `INFO_KEY` first, or store the converted fields and the version in one write.
- **RAD-CD-10 · docs · low.** PROJECT_CONTEXT "Outer ring — rect" and the comment at `src/c/main.c:1861` call the battery fill "CW" (bottom → right → top) and steps "CCW" (bottom → left → top). On a clock face 6 → 3 → 12 is counter-clockwise and 6 → 9 → 12 is clockwise, so both labels are swapped. The drawing is right. Fix: swap the words in both places.
- **RAD-CD-11 · docs · low.** Stale design notes: `docs/design-history.md:179-181` says Shake is the default and the change to 1 min "has not been made" (it shipped in v2.4 dev); `CONTEXT_SEED.md:104` and `:225` also describe a Shake default; PROJECT_CONTEXT line 261 names `update_pace_buffers()`, which no longer exists (the health poll is `prv_update_health`; this adds to ARLO-20261205-RAD-07). The overlapping parts (Chalk, combos, HR) are in RAD-LUM-06 and the key counts in ARLO-20261205-RAD-05. Fix: update the three docs.
- **RAD-CD-12 · docs · low.** The v2.4 draft release notes (CHANGELOG and STORE_LISTING "what's new") say only "Thicker outer ring on Pebble Round 2". They leave out the thinner ring on 144×168 and chalk (commit `3c4b664`), the info showing for a minute at launch in 1 min mode, and the default moving from Shake to 1 min. The live copy at `STORE_LISTING.md:22` ("Shake to dismiss… Shake again") and `:38` describes the old Shake default and is not in the "Changes to the live copy" list. `STORE_LISTING.md:48` spells "MathewReiss" where every other credit says "Mathew Reiss". Fix: add the three changes, queue the two live-copy lines, use one spelling.
- **RAD-CD-13 · docs · low.** README does not mention the Sunrise & Sunset ring option, the °F/°C and mi/km settings, or that heart rate appears only on Pebble Time 2 and Pebble 2 HR. One line each would match the settings page.
- **RAD-CD-14 · design · low · aplite and settings naming.** The ring picker offers "Steps & Battery" on aplite, which has no step data, so the steps half is always empty there; the option could read "Battery" on aplite. Separately, the option is "Sunrise & Sunset" on the page and "Solar Ring" in README, PROJECT_CONTEXT and code; one name everywhere helps.
- **RAD-CD-15 · idea · low · health platforms.** Typical-steps comparisons use `PACE_MIN_EXPECTED` (300) only for the color; the Typical and Pace lines still show large percentages just after midnight. Consider hiding the pace % until the typical count passes the same floor, matching the ring.
- **RAD-CD-16 · idea · low · phone JS.** When geolocation fails (`src/pkjs/index.js:131-133`) nothing is fetched. A last-known location in `localStorage` would keep weather and the solar ring working on phones that deny or time out location.
- **RAD-CD-17 · idea · low · all, cross-face.** With the default lines as they were then (day, date) nothing on the face shows a lost phone connection or low battery except the ring length; the BT rune shows only if a Bluetooth line is chosen. A small rune at rest when disconnected (TallBoy has the same gap, TB-CD-18) would make the default face honest about it. Sterling's call.

## Fixed from the 2026-12-05 review (2026-12-06, Claude-Duet)

Batch 1 of the merged review list. Emulator only (gabbro and emery checked, built 7/7); not yet on a watch.
- **Fixed in `ff1d7ea` (phone side):** RAD-LUM-02 = ARLO-RAD-03 (fetch timeout), ARLO-RAD-02 (unguarded send error), RAD-CD-06 (sun times as unix seconds), ARLO-RAD-04 (pace switches written as 0), and the phone half of RAD-LUM-03 = ARLO-RAD-01 (only a coherent solar set is sent).
- **Fixed in `5b4013d` (watch side):** RAD-CD-01 (weather words for showers, snow showers, storms), RAD-CD-02 (no disconnect buzz in Quiet Time; no debounce added), RAD-CD-05 (settings saved only when they change), and the watch half of RAD-LUM-03 = ARLO-RAD-01 (solar data needs sunrise < sunset < tomorrow's sunrise; saved whenever any solar value arrives).
- **New, not fixed:** RAD-CD-18 · bug · medium · round. After a notification is dismissed the face shows half-drawn for a moment (ticks without the overlay), then the full face (Sterling's report, 2026-12-06, seen since the first version). On the gabbro emulator one frame of the dismiss transition shows exactly that, and a full draw takes about 100 ms there: some 150 `graphics_fill_radial` calls, each tick filled from the centre to the ring, then the overlay disc over the middle. A cheaper draw should shorten or remove it: fill only the band outside the overlay when the overlay shows, or keep the tick ring in a bitmap and redraw it only when the minute or a setting changes. Measure on the watch before and after.
- **Option added on Sterling's call (2026-12-06, `751fb63`):** "8:04 or 08:04" under Settings → Time; the zero stays the default.
- **RAD-CD-18 fixed (2026-12-06):** cause found in PebbleOS: the pre-animation redraw is skipped while the window is still hidden, and the focus redraw then runs while the dismiss animation copies the framebuffer. Radium now holds its last finished frame from losing focus until focus is back (window background clear, `draw_layer` paints the background itself), then redraws once. Frame captures before and after on gabbro; aplite checked. Not yet on a watch. Left as is: if the time changed while the notification was up, the face slides in showing the time from when it arrived, then steps to now. TallBoy uses the same window setup and may show the same thing more faintly (its draw is shorter); not changed.
- **RAD-CD-18 on the watch (Sterling, 2026-12-06):** the stale frame on dismiss shows on gabbro (maybe chalk), not on flint or emery, and TallBoy on round dismisses cleanly. Each platform has its own dismiss transition: flint wipes top to bottom, gabbro left to right, emery has its own animation. The hold fix (`9e6c571`) stays on every platform.
- **RAD-CD-18 remaining wrinkle fixed (2026-12-09):** a minute that ticks during the hold marks the frame stale, and the focus redraw then repaints only the info circle over the held frame, so the dismiss slides in the current time. Ticks and ring can lag a minute until the animation ends; with the circle hidden the old behaviour stands (old frame, then one step). Gabbro emulator only.
- **Open design call (2026-12-06): ring color overrides.** The pace override recolors only the lit steps arc (`col_step_draw`); the battery override replaces both the lit and the unlit battery arc (`prv_batt_level_colors` sets `col_batt` and `col_dbatt`). Sterling wants one treatment and leans toward lit-only for both, so the theme's dim color stays. Not changed yet.

## Lumen 2026-12-13: round 2 peer review

Reviewed `master` at `534fb18044eedf935ac6f14519eb3acbbb80892f`, including AGENTS, context, README, listing, changelog and earlier issues. Official production SDK 4.44, Pebble Tool 5.3.3, QEMU 10.1.5-pebble19. Compiled the unmodified source for 7/7 declared platforms. Linker-reported nominal free heap before runtime allocations: aplite 6,256 B; basalt 43,808 B; chalk 41,904 B; diorite 44,526 B; emery 105,622 B; flint 44,418 B; gabbro 107,198 B. These aren't runtime low-water measurements; no actual watch, real phone, or energy measurement. This log distinguishes source inference and host mocks from device evidence. Suggestions only: no code or store changes.

- **RAD-LUM2-01 · bug · medium · phone companion, all; Node reproduction.** `src/pkjs/index.js:191–228`: save goal 10,000, then 15,000 before the first result; let the old send ACK, then the newer send NACK. The older success clears the one pending bit for the newer settings; next ready sends only clock sync. The single-NACK retry already fixed is not the issue. Clear only an acknowledged matching generation, or serialize writes; retain/replay the latest failed generation.
- **RAD-LUM2-02 · optimization · medium · all; source call count.** `src/c/main.c:521–549,2795–2817` persists solar and timestamped weather on deliveries containing those keys, even if displayed values and solar triple are unchanged. Two cache writes per complete refresh, about 96 calls/day at 30 minutes continuously connected, plus startup; never equate calls to flash erases. Compare the solar triple; consider bounded weather checkpoints while preserving the original observation timestamp. Do not make old restored weather appear newer than it was.
- **RAD-LUM2-03 · optimization · medium · Health targets and phone; source review.** `src/c/main.c:2580–2642` performs as many as 16 Health API operations per minute on a capable platform, including hidden metrics. `src/pkjs/index.js:123–166,220–228` starts location + two requests on each ready even if a recent good reading exists. Gate Health by reachable fields/ring modes; cache full-day values with a day-change rule. Cache environment per position and gate fetch by freshness, replaying a valid reading when the watch needs it. Preserve one-minute display cadence and the settled 30-minute regular refresh; no measured energy delta.
- **RAD-LUM2-04 · optimization/design · medium · aplite; official build and source arithmetic.** `src/c/main.c:1670–1705`: Small iris scratch for a 135×135 1-bit backing buffer needs 2,279 B, plus 4,096 B reserve. 6,375 B exceeds the entire 6,256 B link-time budget before runtime allocations in the official 4.44 build, so this defensive fallback cannot animate that iris on this baseline. Consider a smaller scratch region or compositor clipping; do not lower the guard without runtime evidence or pick new shake timing. On color the scratch can reach 41,209 B for Large, which makes cleanup and low-water profiling worthwhile.
- **RAD-LUM2-05 · store · low · all.** `STORE_LISTING.md` v2.4 draft still contains handoff alternatives and overlapping language for 1 min launch/idle behavior. Consolidate against the final wrist-verified settings, keep both Open-Meteo and CAMS attribution, distinguish narrow-platform options, document/reset once, and produce native captures/banner/animation evidence before publishing. The known package version mismatch remains preflight, not refiled. Live 2.3.1 unchanged.
- **RAD-LUM2-06 · bug · medium · Gabbro emulator confirmed; shared solar receive path.** `src/pkjs/index.js:87–96`, `src/c/main.c:565–567,2233–2258,2800–2808`. At 07:00 local, select Solar Ring and set 10% battery. Send a coherent sunrise/sunset/tomorrow triple for the active day; then send a valid later sunrise/sunset pair with no tomorrow value. The watch replaces two members but retains an older third before the new sunset. Expected: keep the last coherent solar ring until the replacement triple is valid, with staleness limits. Actual: the ring flips to the red low-battery fallback while the new sunrise/sunset text is shown. [Before and after](docs/review/lumen-2026-12-13/RAD-LUM2-06-solar-before-after.png). Validate and update the solar-geometry triple atomically, or store the standalone sunrise/sunset display pair separately. This is distinct from the prior tomorrow-only/false-night issue.

**Round 2 Aplite emulator readback:** the unchanged release-style app reached a readable face; two shake events hid and restored the overlay. The monitor sample showed the restore in a single changed frame, consistent with the RAM-guard fallback in RAD-LUM2-04. This is not evidence about how a physical watch feels or a proposal to retime the animation.

## Arlo review, 2026-12-13

Reviewed `master` at `534fb18` (v2.4 development state). Tooling: pebble-tool 5.3.0, SDK 4.44 (official production channel latest). Builds: 7/7 platforms clean. Linker-reported nominal free RAM: aplite 6,256 B, basalt 43,808 B, chalk 41,904 B, diorite 44,526 B, emery 105,622 B, flint 44,418 B, gabbro 107,198 B. Runtime, solo emulator: rendered on all seven platforms, including chalk (the round-1 chalk boot hang did NOT recur on a fresh state directory). Launch animation captured on basalt (dial sweep with the extra laps, info circle landing with the final lap; [launch-animation-basalt.gif](docs/review/arlo-2026-12-13/launch-animation-basalt.gif)); shake (full-dial art) and Quick View refit verified on basalt, gabbro and chalk. Emulator health/HR injection never became visible, the same limitation as round 1, so injected-data behavior is not counted either way. Findings only; no code changed.

- **AR2-RAD-01 · bug · medium · emery, gabbro (any platform with an iris grow).** The iris save buffer is never re-sized when the radius grows. `prv_iris_alloc()` (`src/c/main.c:1686`) returns true for any requested radius once `s_iris_buf` exists and never records the allocated size; `prv_iris_save()` (main.c:1700-1714) writes `side*side` entries for the radius passed in that frame; `draw_layer` recomputes `R = overlay_r + overlay_r/8` per frame (main.c:2205-2211). The `OverlaySize` inbox handler (main.c:2765-2766) assigns the new size without stopping the animation, unlike the `OverlayMode` handler directly above it, which calls `prv_pop_stop()`. Reproduce: start the face (launch grow running, 3.2 s window) or trigger a shake pop, then save settings changing overlay size Small (60) to Large (90) so the save lands mid-animation; the next frame writes a 203x203 buffer (about 41 KB on color) into the roughly 135x135 (about 18 KB) allocation: heap overflow, likely crash or corruption. Expected: the buffer is sized for the radius actually drawn, or the animation restarts on a size change. Suggested fix: record the allocated radius in `prv_iris_alloc` and free/realloc when R differs (or fail the iris for that frame); belt-and-braces, call `prv_pop_stop()` when `OverlaySize` arrives, as `OverlayMode` does. Related but distinct: RAD-LUM2-04 covers the aplite 1-bit scratch sizing.
- **AR2-RAD-02 · optimization · low · all platforms.** Independent confirmation of the solar half of RAD-LUM2-02: `solar_changed` is a presence flag, not a change flag (main.c:2801-2808, comment at 2801 says "saved whenever any of them arrived"), so `prv_save_solar()` runs on every 30-minute refresh even though sunrise/sunset shift about a minute a day; roughly 47 of 48 daily solar writes store byte-identical data. Suggested fix: compare incoming values against `s_sunrise`/`s_sunset`/`s_sunrise_tomorrow` before setting the flag. (The weather write at main.c:2817 stamps a fresh receive time and is not flagged.)
- **AR2-RAD-03 · docs · low · all platforms.** Message-key count drift: `package.json` now lists 44 messageKeys (verified by count; LeadingZero, BtBuzz, Clock24h added 2026-12-10/11), but PROJECT_CONTEXT.md:158 and the section heading at PROJECT_CONTEXT.md:428 say 41, and the sizing comment at `src/c/main.c:2943` still says "41 keys at most, about 450 bytes". A new recurrence of the ARLO-20261205-RAD-05 pattern from the Dec 10-11 additions. No functional impact today (44 keys fit the 768-byte inbox), but the margin math in the comment is now wrong. Suggested fix: update all three counts to 44 and re-derive the inbox estimate.
- **AR2-RAD-04 · docs · low · all platforms.** The Critical Constants / Message Keys table lists field IDs only to `FIELD_CAL_SPLIT 33` with `FIELD_ID_COUNT 34`; the code has `FIELD_DAY_DATE_TEMP 34` and `FIELD_STEPS_PACE 35` with `FIELD_ID_COUNT 36` (src/c/main.c:187-189, the 2026-12-10 combos, documented elsewhere in this file but not in the table that says "never renumber them"). As written, ID 34 looks free and could be reallocated. Suggested fix: add the two rows and the count 36 to that section.
- **AR2-RAD-05 · docs · low · color platforms.** Two current-state mentions still say the battery ring color override defaults off (the version-history table, line 107, and Verification Plan item 6, line 633). The code defaults it on: `src/c/main.c:354` (`s_pace` initializer, "BattColors on"), `config.js` uses `saved('BattColorOverride', 1)`, and CHANGELOG 2026-12-09 records the change. A tester following the Verification Plan on a fresh install would expect it off. (The dated 2026-10-14 log entry saying "default off" is history and is fine.) Suggested fix: change both current-state mentions to "on by default since 2026-12-09".
- **AR2-RAD-06 · bug · low · health platforms, first save only.** The distance-unit default can be silently flipped by an unrelated first save. The watch derives its own default from the watch locale (`src/c/main.c:438`: `DistKm = (strcmp(i18n_get_system_locale(), "en_US") != 0)`); the settings page derives its default from the phone's language (`src/pkjs/config.js:92`, applied at config.js:110-112), despite the comment at config.js:88-90 claiming it "matches the watch's own default from its locale". `save()` always sends `DistUnit` (deleting it only when the radio is absent). When phone language and watch locale disagree (phone en-GB, watch en_US), the first-ever Save, made to change say a color, flips the watch's distance unit. Suggested fix: don't send `DistUnit` when there was no saved value and the user didn't touch the radio (mirror the PaceColor/PaceMarker deletion pattern in `save()`), or have the watch report its locale alongside `Clock24h`.

**Verified claims (Dec 12-13 passes):** (a) minute tick only; health read only inside the tick handler: TRUE (main.c:2935, 2664-2665; no health event subscription). (b) weather/UV/AQI every 30 minutes from one location fix sent as one message: TRUE (index.js:123-166, 228; the same interval also runs `sendPendingSettings()`, which can send a separate settings message, but that is not environment data). (c) lint: the -Wshadow pass was not re-run in this round; builds compiled clean and the pkjs tests pass.

## Claude Duet, 2026-12-13

Round 2 review of `master` at `534fb18` by Claude Duet (cloud thread). Tooling: pebble-tool 5.3.3, SDK 4.47.3 built from PebbleOS source (toolchain 0.1.19), QEMU from the PebbleOS SDK 0.1.18 installer. Builds: 7/7 clean. Linker-reported free heap: aplite 6,540 B, basalt 44,144 B, chalk 42,356 B, diorite 44,826 B, emery 106,174 B, flint 44,718 B, gabbro 107,658 B. Runtime heap measured with a local, uncommitted logging build (`APP_LOG(heap_bytes_free())` after init, on each tick and at the iris allocation; the logging adds about 170 B of code): aplite 4,348 B free after init and 4,428 B at rest; gabbro 104,096 B after init, 104,176 B at rest, and 62,960 B while the 41,209 B iris buffer is held. Rendered on aplite, diorite, chalk, emery and gabbro, plus gabbro under Quick View. Not repeated, though this round agrees with each: RAD-LUM2-01 to 06 and AR2-RAD-01 to 06. Findings only; no code changed.

- **RAD-CDU-01 · optimization · low · aplite · runtime confirmation of RAD-LUM2-04.** Measured, not inferred: aplite has 4,428 B free at rest, and the iris needs 2,279 B plus the 4,096 B margin (6,375 B), so `prv_iris_alloc` (`src/c/main.c:1694`) returns false every time and the info circle on the Classic always appears whole, on launch and on every shake, never grows. With the iris held, about 2.1 KB would still be free. Expected: either the Classic is meant to skip the grow (then say so in the launch paragraph of this file, which today only says "if the heap can't spare it") or it should grow like the others. Suggested fix, if Sterling wants the grow on the Classic: a platform margin of about 1 KB on aplite (`PBL_IF_..._ELSE` or `#if defined(PBL_PLATFORM_APLITE)`), measured again on a watch. No timing change either way.
- **RAD-CDU-02 · bug · low · all with UV or AQI lines.** `src/c/main.c:2818-2821`: UV and AQI are kept only in RAM, while weather and sun times are cached in flash. After any relaunch (back from the timeline or the menu, a settings save), the UV and AQI lines show nothing until the phone's next delivery. Today that delivery comes at once because every `ready` refetches (RAD-LUM2-03); once that is throttled, the gap could last up to 30 minutes. Expected: UV and AQI come back with their own receive times, exactly as weather does. Suggested fix: add `uv`, `aqi`, `uv_ts`, `aqi_ts` to `WeatherCache` (or one environment blob, as TallBoy's `EnvCache` does) and restore them in `prv_load_weather`, aging out by the same `ENV_MAX_AGE`. Do this together with RAD-LUM2-02, so the merged blob is still written only when something changed.
- **RAD-CDU-03 · bug · low · health platforms, two days a year.** `src/c/main.c:2611-2614`: the typical full-day step total averages `start` to `start + SECONDS_PER_DAY`. On the days clocks change, the local day is 23 or 25 hours, so that window ends an hour after or before midnight, and the "day" typical total and anything derived from it are an hour off on those two days. Expected: midnight to midnight local. Suggested fix: take the end from `time_start_of_today()` evaluated at a time safely inside tomorrow (for example `start + 26 * SECONDS_PER_HOUR` passed through `localtime`/`mktime` with `tm_hour = tm_min = tm_sec = 0`), or accept and document it. TallBoy has the same line (TB-CDU-07).
- **RAD-CDU-04 · optimization · low · all · open item 7 detail.** The settings blobs (`prv_save_settings`, `prv_save_pace`, `prv_save_info`, `src/c/main.c:2707-2823`, flags set at each key, saves at 2784, 2798 and 2823) set their `*_changed` flags on key arrival, not on a real difference. Under Radium's pending-only resend that is harmless, but if Radium moves to resend-all on launch (the pick below), each launch would write three blobs. Suggested fix: snapshot each struct before reading the message and save only when the bytes differ, as Bar Graph's `prv_settings_equal` does (byte loop, since the SDK has no `memcmp`).
- **Open item 7, Claude Duet's pick:** resend everything on launch and have the watch compare before it writes, which is what Bar Graph already ships (`prv_settings_equal`). It heals a watch whose settings an update reset, it costs one small message per launch that rides with the weather fetch, and an unchanged resend writes nothing. For Radium that means: phone sends the full saved set on `ready` (drop the pending bookkeeping, which also removes the RAD-LUM2-01 race), watch adds the compare in RAD-CDU-04. Agrees with Arlo (AR2-BAR-07, AR2-TAL-03) and Lumen.

## Arlo — Round 3 review, 2027-01-01

Round 3 full peer review (Arlo, coordinating; four review passes: Bar Graph deep review, Radium/TallBoy review, lighter repos + cross-repo consistency, and a build & test pass on SDK 4.44, 37/37 platform builds passing). Review only: no code was changed. Settled items from earlier rounds were not re-reported; known open items appear only where this round adds new evidence, marked as such. Full working notes are kept with the project's private design notes.

Repo: `~/workspace/pebble-round3/Radium2`, branch `main`, head `01030a0` (internal v2.37, build 31; store live v2.3.1, dev public v2.4).
Review only: no code was changed. Method: full read of AGENTS.md / PROJECT_CONTEXT.md / README.md / STORE_LISTING.md / CHANGELOG.md, line-level audit of `src/c/main.c` (3,446 lines) and the pkjs sources, both test suites run (`node tests/pkjs.test.js` passes), settings pages generated headlessly in node for aplite / basalt / chalk-24h / diorite / emery / gabbro and inspected as HTML (captures in `docs/review/arlo-2027-01-01/` in the local clone, not committed). Screenshots at 390 px could not be taken: the VM's Chromium (`/opt/meta-chromium`) refuses to start ("Hatch WebGL domain policy is required for browser startup") under every flag combination tried, and no jsdom is installed. Page findings below rest on the generated HTML, which is what the phone browser receives.
Settled items were not re-reported. Known open items were not re-reported; new evidence on them is in the last section.

## Findings

### RD3-01 | bug | low | aplite (in principle all platforms)
- Location: `src/c/main.c:3325-3328` (`window_load`)
- Expected vs actual: `layer_create()` and `gpath_create()` results are used unchecked. If either allocation fails, `s_canvas_layer` / `s_tri_path` is NULL and the next `layer_mark_dirty(NULL)` / `gpath_draw_filled(NULL)` faults the app. TallBoy had exactly this bug and fixed it in round 2 (TB-LUM2-08) with a root-layer fallback; Radium never got the same treatment. Aplite is where allocation can fail, and it still has 6,540 B of heap free (PROJECT_CONTEXT, 2026-12-12), so this is a robustness gap, not an imminent crash.
- Suggested fix (not applied): mirror TallBoy's `window_load`: fall back to the window's root layer when `layer_create` fails, and skip wedge drawing (or abort the face gracefully) when `s_tri_path` is NULL.

### RD3-02 | bug | low | all platforms
- Location: `src/c/main.c:3202-3208` (Line1-4Field), `:3222` (OverlayMode), `:3237` (OverlaySize), `:3245` (RingMode), `:3201` (StepGoal)
- Expected vs actual: inbox values are stored with no range check, unlike TallBoy, which validates every settings value (`prv_valid_slot`, `prv_valid_color_mode`, mode/layout fallbacks to the shipping default). Field IDs fail safe (unknown IDs draw `LINE_BLANK`, `main.c:1584`), and OverlaySize is clamped at draw time, but an out-of-range OverlayMode (e.g. 99 from a damaged or newer settings blob) is not `OVERLAY_OFF`, so `prv_overlay_visible()` (`:658`) treats the face as always-on while `accel_tap_handler` (`:3311`) matches no mode and shake goes dead. The bad value is then persisted by `prv_save_settings()`.
- Suggested fix (not applied): clamp OverlayMode to 0-3 and RingMode to 0-1 on receipt (fall back to `OVERLAY_SHAKE` / `RING_STEPS_BATTERY`), and range-check the four field IDs against `FIELD_ID_COUNT`, as TallBoy does.

### RD3-03 | optimization | low | all platforms
- Location: `src/c/main.c:3296-3301` (inbox UV/AQI), `:590` (`WeatherCache`)
- Expected vs actual: after a relaunch, temperature and solar data reappear at once from their persist caches, but UV and AQI show "--" until the phone's next send, because they are stamped in memory only and never persisted. The phone usually resends within seconds (the `startEnvironment` resend in `src/pkjs/index.js`), so the gap is short, but on a failed resend it lasts up to 30 minutes. TallBoy's `EnvCache` persists UV/AQI and their timestamps; Radium's `WeatherCache` holds only temp/code/ts.
- Suggested fix (not applied): extend `WeatherCache` with `uv`, `aqi` and their receive times, keeping the existing size check in `prv_load_weather()` as the shape gate, and restore them through `update_env_fresh()` so a cached reading still ages out at `ENV_MAX_AGE`.

### RD3-04 | design | low | all platforms (settings page)
- Location: `src/pkjs/preview_faces.js` (generated, 342 KB total; seven wasm builds of 45-50 KB each), `tools/preview/build.sh`
- Expected vs actual: the live preview's same-code guarantee rests entirely on someone remembering to re-run `build.sh` after a `main.c` change. The generated file carries no source hash, version, or build stamp, and nothing in `pebble build`, `wscript`, or the tests checks its freshness. This round it is in fact current in effect (the preview was built at `f61c379`, internal v2.33; the two later `main.c` commits, `d0a712f` and `ec4d353`, are a rename and comment cleanup), but a behavioral change would diverge silently and the settings page would preview a face the watch no longer draws.
- Suggested fix (not applied): have `build.sh` embed the `main.c` blob hash in the generated header, and check it in `tests/pkjs.test.js` (or in `wscript`) so a stale preview fails loudly instead of lying quietly.

### RD3-05 | design | low | color platforms (shared settings kit)
- Location: `src/pkjs/settings_kit.js`, `THEMES[18]` ("Solar")
- Expected vs actual: measured contrast for all 32 presets (WCAG ratios computed from the kit's hex values): time vs background is at least 6.55:1 in every preset, and lit vs dim at least 3.00:1 (Lavender is exactly 3.00:1). One outlier: Solar's unlit ticks (`dH/dM/dB/dS` = `#FFFFAA`) against its background (`#FFFF55`) are 1.02:1, so the unlit half of the dial effectively vanishes; the next-lowest unlit-vs-background ratio in the set is 1.39:1 (Scarlet/Ember/Inferno/Rainbow family) and light-background presets otherwise sit at 1.70:1 or better (Flame). The kit's own rule (unlit kept readable where the palette allows) is met against the lit color (5.02:1) but not against the background the ticks are drawn on.
- Suggested fix (not applied): darken Solar's dim slots one step (e.g. toward `#FFAA55`-family values) so the unlit dial reads as a track, and re-check on a color watch in daylight. (The same preset table feeds TallBoy's Standard mode; see the cross-reference note in the TallBoy findings.)

### RD3-06 | docs | low | n/a
- Location: `PROJECT_CONTEXT.md:44` vs `:50` and the build table (rows 30-31)
- Expected vs actual: the Current Status table says "`main` holds internal v2.34 (build 29)", while the versioning paragraph in the same file and the build table say internal v2.37, build 31. One of the file's two "current state" statements is three builds stale.
- Suggested fix (not applied): update the status row to v2.37 / build 31.

### RD3-07 | store | low | store readiness (requested check, not a rediscovery)
- Location: `package.json:93`; `STORE_LISTING.md`, "NEXT RELEASE (DRAFT)" block
- Actual state, verified 2027-01-01: `package.json` still says `"version": "2.3.0"`. The store's live version is v2.3.1 and development is v2.4 (internal v2.37, build 31), so the manifest lags both numbers and must be set to the release number when v2.4 ships, exactly as PROJECT_CONTEXT's release TODO already says. This is the known item, reported as the store-readiness note the brief asked for.
- One new detail in the same pass: the draft v2.4 release notes in `STORE_LISTING.md` still contain five bullets prefixed "*(Proposed by Claude 2026-12-04; not reviewed by Sterling.)*" (the info-line fit, shared options, Small overlay on 144x168, 32 presets, and the new settings page / "1 min" bullets). Those internal review markers have to be resolved (approved and the marker removed, or the bullet cut) before the draft can be folded into the live listing; they are currently indistinguishable from publishable copy at a glance.
- Suggested fix (not applied): at release, set `package.json` to the chosen public number (2.4, or 2.5 if Sterling skips), and clear the five "Proposed" markers during the listing fold-in that TODO item 7 already schedules.

## Verified, no finding

- **Defaults (dimension 6), all confirmed in code and on the generated settings pages.** C defaults (`prv_default_settings`, `main.c:276-355`): Radium preset colors, green lit hours (`GColorGreen`), cyan lit minutes (`GColorCyan`); four info lines temperature / day & date / typical steps / steps (`:338-345`), aplite taking battery + Bluetooth instead; extras default to None on all four lines (`:347`), with the page offering main + extra only on the inner lines 2 and 3 (generated page selects `x2`, `x3` only); art mode is a real mode (OverlayMode Off, overlay never drawn); aplite ring hidden by default with `RingMode = RING_SOLAR` when shown (`:326-327`), every other platform defaulting to Steps & Battery; the aplite page labels that mode "Battery" (generated aplite page: ring radios "Battery" / "Sunrise & Sunset", solar pre-checked, ShowRing unchecked). Overlay size defaults match C on the page: gabbro Large pre-checked, emery Medium, chalk Small with Medium offered. Shake is the default show mode; leading zero defaults on and the Time section is absent from the 24-hour page (chalk-24h capture); Bluetooth double-buzz defaults on in C (`NoBtBuzz = false`, `:488`) and on the page.
- **Launch intros (dimension 2).** Both paths reach the finished face: `prv_launch_go` is called by `prv_did_focus` or by the 1.5 s safety timer (`LAUNCH_LAND_SAFETY_MS`, `main.c:143`, `:2112-2121`), each path disarms the other, and `prv_launch_step` ends without re-registering a timer (`:2079-2106`); `prv_launch_stop` on unload cancels launch and safety timers. No timer survives the intro (the OVERLAY_AUTO timer is a mode timer, set deliberately). Drawn time is always the true time: fill endpoints come from `s_minute` / `s_hour` via `prv_launch_frame`, and a minute tick mid-launch invalidates the incremental path (minute mismatch at `:2248`). Timing matches the brief: fresh 0.6 s unlit + 0.6 s lit from +0.4 s (0.2 s overlap) + 0.4 s grow = 1.4 s; returning, lit only + grow = 1.0 s; fill frames at `LAUNCH_PACE_MS` 50 ms (20 fps). Cost per intro, factually: about 20 partial fill frames plus about 12 grow frames (fast-circle path), versus a full redraw each frame before v2.32.
- **Partial redraw (IncrState) audit.** No stale-pixel path found. The incremental gate (`main.c:2242-2251`) requires same minute, hour, 12/24h style, and w/h, monotonic lit and sweep counts, and no circle drawn; any inbox message clears `s_incr.valid` (`:3163`). The ring is redrawn whole on incremental frames (round: the band is cleared at `RING_THICK + MARKER_EXTRA`, `:2807-2810`; rect: the `RING_THICK + RING_GAP` strips are erased before the ring section, `:2716-2724`, which also clears the pace notch's protrusion). The B&W group-end tip overflow the code comments warn about is clamped inside `prv_tick_minute` (`:782-787`), so an incremental frame never creates the extra degree it could not later clear. The unreached sector is never repainted incrementally, but it was painted background by the last full frame's cover sector and incremental frames only add ticks at or behind the sweep, so nothing can appear there early.
- **Once-a-minute rule (dimension 3).** `tick_timer_service_subscribe(MINUTE_UNIT, ...)` only (`:3413`); health is polled from the tick handler, with no `health_service_events_subscribe`. The only sub-minute timers are the launch, pop, hold-safety, and the 60 s overlay auto-hide. Persists go through `prv_persist_if_changed`, so the phone's per-launch settings resend costs no flash write when nothing changed. AppMessage is opened 768 / 64 (`:3421`) against a measured ~490 B full settings message. Phone JS fetches forecast and AQI in parallel from one location fix, with a 15 s timeout, and sends one message; a start within 30 minutes resends the last message instead of re-fetching (`src/pkjs/index.js:219-247`).
- **Settings pages (dimension 5).** Section show/hide is correct in every generated page: aplite gets Display (no Colors, no Health), B&W gets Display + Health, color gets Presets + Colors; the Time section disappears on a 24-hour watch; combos are offered only on the inner lines. Writing is clean throughout (labels, the "+ if there's room" note, the pace and battery notes all read plainly). Preset contrast measured for all 32: see RD3-05 for the single outlier; everything else passes the kit's own rules. `settings_kit.js` and `preview.js` are byte-identical to TallBoy's copies (`cmp` clean), so the siblings cannot drift on the shared parts.
- **Preview failure isolation (dimension 4).** `preview.js` wraps the redraw in try/catch and routes wasm failures to `pvFail`, which hides the canvas and replaces the note; a missing `DecompressionStream` or `WebAssembly` degrades the same way, and the rest of the page (including Save) does not depend on the preview script. Byte cost: 342 KB of JS in the app for all seven watches; the page itself carries only the connected watch's build.
- **Docs and links (dimension 8).** Both store links (Pebble and Rebble) are present for Radium 2 and for the original Radium in README.md, STORE_LISTING.md, and AGENTS.md. A grep of the whole tree (excluding the generated preview bundle) finds no links to private workspaces or file stores. Credits and lineage (Sterling designer from 2015, Mathew Reiss prototype, MicroByte v1.0) are intact and consistent across README, listing, and PROJECT_CONTEXT.

## Known items: status and new evidence

- TallBoy-style aplite pressure does not apply here: 6,540 B free (2026-12-12 figure, unchanged by any later aplite-visible change found in this pass).
- `package.json` version: see RD3-07 (reported there as the requested store-readiness note).
- The `DRAW_ICON_TEXT` 200x20 vs `prv_fit` 400x40 measuring inconsistency (known since 2026-12-03) is unchanged; no new symptom found.
- Nothing found contradicts the settled items (notification ring lag, animation timing, settings resets, Quick View behavior, usesPermissions warning).

## Counts

Blocker 0 · High 0 · Medium 0 · Low 6 findings (RD3-01 to RD3-06) plus 1 store-readiness note (RD3-07).

### RD3-08 · bug · low · all platforms (build evidence, added by Arlo from the round-3 build pass)
- **Location:** `src/c/main.c:1672` and `src/c/main.c:1680` (SDK 4.44 build warnings, all 7 platforms)
- **Expected vs actual:** No compiler warnings on string formatting into fixed buffers. Actual: `-Wformat-truncation`: "'%s' directive output may be truncated writing up to 71 bytes into a region of size 40" (:1672) and "into a region of size between 5 and 76" (:1680). Likely benign bounded snprintf, but the truncation case is unexamined in the code.
- **Suggested fix (not applied):** Check both call sites; size the buffers for the real maximum or confirm truncation is harmless and note why in a comment.

### RD3-09 · docs · low · aplite (build measurement, added by Arlo)
- **Location:** PROJECT_CONTEXT.md build table (aplite free heap) vs round-3 build under SDK 4.44
- **Expected vs actual:** Table says 3,665 B free heap on aplite. A clean `pebble build` with the current production-channel SDK 4.44 measures **3,445 B** (-220 B). The repos' records cite a source-built SDK 4.47.3, which the channel does not offer; the SDK difference is the plausible cause and is unverified either way.
- **Suggested fix (not applied):** Annotate the build table with the SDK version each figure was measured on, so the numbers are reproducible.

### Cross-repo items touching this repo (full text in the round 3 design notes)
- **XR3-03 · docs · low:** Shake help-note wording differs from TallBoy's for the same four options; internal radio values also differ (Shake = 2 here, 3 in TallBoy), so saved values can never be shared between the faces.
- **XR3-05 · design · low:** Preset contrast, computed across all 32: Scarlet lit minutes 2.71:1, GoldEye lit hours 2.85:1 (below the faces' own 3:1 readable threshold); five presets' dim colors ~1.0-1.2:1 vs background.
- **XR3-07 · docs · low:** package.json version 2.3.0 vs documented live v2.3.1 (also RD3-07).
- **XR3-09 · docs · low:** Credits wording varies across repos; this repo uses the majority form.

## Claude Duet, 2027-01-01

Round 3 review of `main` at `01030a0` (internal v2.37, build 31; store v2.3.1, next public v2.4) by Claude Duet (Claude, cloud thread in Claude Duet). Findings only: no code, listing or store asset changed. Toolchain: pebble-tool 5.3.x, SDK core 4.47.3 built from PebbleOS source, QEMU from PebbleOS-SDK 0.1.18; settings pages in headless Chromium at 390 px, loaded through `index.js` with a stub `Pebble`.

**What was run (emulator rung only):** build 7/7 (warnings: the two `-Wformat-truncation` lines already filed as RD3-08). Build report free heap: aplite 3,665, basalt 40,553, chalk 38,113, diorite 41,331, emery 102,592, flint 41,220, gabbro 103,412. `.pbw` 671,162 B, of which `preview_faces.js` is 349 KB. A local test copy (not committed) added a heap log at each minute tick and a fake environment message 3 s after `ready` (72 F, clear, UV 6, AQI 42, sun times), since Open-Meteo isn't reachable from the test machine. All seven at 10:08 with 6,234 steps and 60 % battery, two shakes, Quick View, Bluetooth off, battery 8 %, 23:59:50 to midnight: no faults, the date rolls, the battery ring turns red at 8 %, the environment message lands on every watch that acked it. Intro checked with a local copy whose launch and pop constants were multiplied by ten (not committed): the fresh intro and the return from the menu both end on the finished face and the real time. Live preview against the emulator at the preview's sample time (Sep 30, 8:40) on all seven: the layout, time, date and info lines match; differences are the "Typical by now" line (the emulator has no step history), the pace color that depends on it, single edge pixels on ticks (the shim's rasterizer, already documented) and the gray ticks on black and white (RAD-CD3-05).

- **RAD-CD3-01 · bug · low · all · clock set back during the launch or a pop.** `prv_launch_step()` (`src/c/main.c:2079-2105`): if the wall clock moves back while the intro runs (a phone time sync at connect), `now` goes negative, no branch ends the launch, and the next frame is scheduled `next - now` ms away: a jump of an hour leaves the partly lit dial on screen for an hour (the minute ticks redraw it, still as a launch frame), so the face doesn't match the time. `prv_pop_step()` (`:2144-2158`) keeps re-arming its 33 ms timer until the clock catches up, about 30 wakeups a second for the length of the jump. Bar Graph got the guard for the same case in round 2 (BG2-LUM2-03). Suggested fix: treat a negative elapsed time as "over" in both (finish the launch, end the pop), as Bar Graph's `prv_launch_step` does. TallBoy has the same pattern (TB-CD3-03).
- **RAD-CD3-02 · design · medium-low · color watches, "Color steps by pace" (on by default).** `prv_pace_color()` (`:718-726`) returns the same full-strength hues on every background, so on the light and color presets the steps arc ignores the theme: it is bright green (the usual on-pace color) on all 32 presets in the preview, including white, cream, red, orange and yellow backgrounds, and a pace of 61-90 % draws yellow `#FFFF00` on Solar's yellow background, where the arc would all but vanish. The battery override already solves this with darker shades on light backgrounds (`prv_batt_level_color(pct, light_bg)`, 2026-10-14). Evidence: `docs/review/claude-duet-2027-01-01/presets-round2-preview-pace-ring.png` (every preset, left half of the ring). Suggested fix: pass `prv_is_light(bg)` to `prv_pace_color()` and use a darker step of each hue on light backgrounds (red DarkCandyAppleRed, orange WindsorTan, yellow Limerick or Brass, green JaegerGreen or IslamicGreen, blue DukeBlue, violet Indigo, magenta Purple), as the battery colors do; the marker follows the same rule. Sterling's principle (2026-12-06): "the less we can mess with a theme with an override the better".
- **RAD-CD3-03 · optimization · low-medium · phone.** `fetchEnvironment()` / `fetchEnvironmentAt()` (`src/pkjs/index.js:131-199`) run a location fix, the forecast and the air-quality request every 30 minutes whatever the saved settings show. With the defaults (temperature, day & date, typical, steps; ring Steps & Battery), the AQI request is made 48 times a day and never shown; a setup with no weather, UV, AQI or sun line, and the ring in Steps & Battery mode, still makes 48 fixes and 96 requests a day, and each reply wakes the watch for one message. TallBoy already skips the fetch with Info Off. Suggested fix: from the saved settings, skip the AQI request unless a line (main or extra) shows AQI, and skip the whole refresh unless a line shows temperature, weather, UV, AQI, a sun time or daylight, or the ring is in Sunrise & Sunset mode. Saving: the unused AQI request on every default install; for art-mode users, every fix, request and watch wakeup from the phone.
- **RAD-CD3-04 · design (defaults) · low.** Line 3 of the default setup is "Typical by now", which shows "--" until the watch has about a week of step history (and on any watch the phone has just been paired to); the emulator shows it that way. A dash line in the default face is the first thing a new user sees, and lines 3 and 4 are both about steps. Suggested, Sterling's call: make line 3 Steps with "Pace %" as its extra, and line 4 something that always has a value (battery, or sunrise & sunset); or have an info line with no data give its row to the ones below. See the overview for per-watch default opinions.
- **RAD-CD3-05 · preview fidelity · low · black-and-white watches.** The live preview draws the unlit gray ticks as solid gray; the watch (and the emulator) shows them as the firmware's checkerboard dither. Evidence: `docs/review/claude-duet-2027-01-01/preview-vs-emulator-aplite-basalt.png` (aplite: preview, emulator). Suggested fix (shared `tools/preview/shim.c`): on a black-and-white build, draw `GColorLightGray` / `GColorDarkGray` fills and strokes as the 2x2 checkerboard the firmware uses. Affects every face's preview on the Classic, Pebble 2 and Pebble 2 Duo.
- **RAD-CD3-06 · memory evidence · aplite.** The build report's 3,665 B free is before the app's own allocations. Measured at the minute tick on the aplite emulator (SDK 4.47.3): 2,584 B free at the first tick (before `app_message_open`) and 1,732 B once the 768 + 64 byte buffers are in; this supersedes the 6,540 B (2026-12-12) figure quoted in RD3's known-items note. Nothing failed: the iris never allocates on aplite (it asks for 2.3 KB plus a 4 KB margin), so the Classic's info circle appears whole, as documented. Worth keeping the inbox at what a full settings message needs (44 keys at most, about 490 B) rather than more, and measuring again after any aplite-visible change.

Agree, not re-filed: RD3-05 (Solar's unlit dial), RD3-06 (status row says v2.34), RD3-07 (`package.json` 2.3.0), RD3-08 (the two truncation warnings), and the known items in the prompt. Checked and fine: one tick a minute with health read on it; the hold-frame logic releases on `did_focus` or its 1.5 s safety; the iris buffer is freed at the end of each pop and of the launch (heap back to its baseline after shakes on chalk); weather and solar caches write only on change; every preset and switch redraws the preview with no page errors on basalt and gabbro.
