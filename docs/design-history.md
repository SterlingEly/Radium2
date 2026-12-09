# Radium 2 — design history (facts from the development conversation)

Written 2026-12-04 for whoever polishes Radium 2 and TallBoy next. It records what the development conversation knew that the code and the other docs don't say. Plain facts with dates where known. Anything marked **(unsure)** is inference or memory, not a recorded decision.

**Limits of this record.** The conversation ran from about 2026-03-21 (v2.1 release) to 2026-11-08 (fit-or-shrink info lines). Its early months, when the presets, the config page and the default colors were made (v2.0 to v2.2, March 2026), were not readable in full when this was written. Only uploaded images, later summaries and the code remain from that period. So for "why this preset exists" the honest answer is often "not recorded". Read the sections below with that in mind.

---

## 1. Color schemes

### The 2015 originals (design deck, 2015-12-10; concept post, 2015-12-09)

The original concept was posted publicly on 2015-12-09 with four Pebble Time Round mockups showing 10:53, Friday Dec 18. That is two themes, each in a "simple" (ticks only) and a "full" (overlay) version:

- **"Dark side" (the default scheme in 2015).** Black background. Lit hour wedges in red. Lit minute ticks in a darker, thinner red (they read as dark red because the ticks are thin). Unlit ticks in dark grey. The overlay is a black circle with white time, white day/date and a white weather and Bluetooth row. Approximate colors sampled from the image: red ≈ `#FF5555`/`#FF0000`, dark red ≈ `#AA0000`/`#AA5555`, grey ≈ `#555555`. JPEG colors are approximate **(unsure of exact hexes)**.
- **"Light side" (R2-D2-inspired).** White background. Lit hour wedges in deep blue (≈ `#0000AA`). Lit minute ticks in a lighter blue (≈ `#5555AA` to `#5555FF`, thin lines). Unlit ticks in light grey (≈ `#AAAAAA`). The overlay is a white circle with black time and black day/date.

The deck's speaker notes give the reasoning: "maybe it's just because Star Wars is currently everywhere you look, but I noticed my 'default' color scheme felt very 'dark side'... So I thought I might as well make an R2-D2-inspired 'light side' theme too." (It is R2-D2, not "R1D2".) The same notes describe the grey outer rings as step count (left) and battery (right). They also mention the wish to toggle a "simple" mode in the same watchface, "Or perhaps an option to have it switch from 'simple' to 'full' mode when shaken". The 2015 font was Roboto, with "still hoping to find something better for the main time display".

### Which current presets map to the originals **(unsure: inference from the colors, not a recorded decision)**

- **Scarlet** (`#000000` bg; lit `#FF0000`; dim `#550000`; tips `#FFAAAA`; outer lines `#AAAAAA`, inner `#FF5555`) is the closest to the 2015 dark side: red, dark red and grey on black. The 2015 version had a dark grey unlit track; Scarlet's dim is dark red.
- **Sapphire** (`#FFFFFF` bg; lit `#0055AA`; dim `#AAAAFF`; tips `#000055`) is the closest to the 2015 light side. No preset reproduces it exactly: the original had deep blue hours, lighter blue minutes and a light grey unlit track.
- Neither original exists as a named preset. If a "2015 Original" pair is wanted in the narrower color set, the values above are the starting point, checked against the concept image.

### The default (Radium) and why defaults matter

- Until 2026-12-04 the face's default colors were the all-green **Radium** preset: black bg, lit `#00FF00`, dim `#005500`, tips `#AAFFAA`, outer lines `#00FF00`, inner lines `#AAFFAA`, white time. That preset is now called **Classic**. Since 2026-12-04 the default is the two-channel preset described under "Radium (was Radium+)" below, coded in `prv_default_settings()`. On B&W watches the default is white lit and dark grey unlit.
- 2025-11-19: Pebble's founder, posting about the **original** Radium, said "It's nice but you should have default recommended colors because it starts out all white". The 2026 rebuild answered with a good default palette and 40 presets (32 since 2026-12-04). Sterling's announcement of the rebuild (early April 2026) lists "good default colors, 40 color presets" first. Keep a strong default whatever the narrower set becomes.
- Why the default is green and the name is "Radium": radium paint glows green on old watch dials **(unsure: the conversation never recorded this reasoning)**.

### Radium (was Radium+)

Radium+ was the default's two-channel variant: lit hours and battery green (`#00FF00`), lit minutes and steps cyan (`#00FFFF`), white tips. How and when it was added is **not recorded**. On 2026-12-04 Sterling made it the default ("Radium+ is the default") and suggested renaming: "Radium Classic" for the original and "Radium 2" or just "Radium" for this one. It is now **Radium**, with dim `#005500` / `#005555` and info lines `#AAFFFF` outer / `#AAFFAA` inner (he asked for "1 or 2" line colors, "presumably light green and light teal from in to out").

### Likes, dislikes, cuts

- Before 2026-12-04 the conversation recorded no statement from Sterling naming a favorite preset, disliking one, or planning to cut one.
- 2026-12-04: Sterling asked for a narrower set (about 32, four rows of 8, "bold, high contrast" for e-paper, the 2015 schemes kept), in spectrum order per row with light, dark and bright versions across the range. Eleven presets were cut: Mint, Dusk, Venom, Reactor, Blossom, Jungle, Ultraviolet, Ash, Boreal, Cosmos, Triadic. Amber was added.
- The only on-watch color reaction recorded is the gabbro ring and overlay review on 2026-10-17 ("damn near perfect"). That covered geometry and fonts, not a preset.
- A photo of Radium 2 running on a Pebble Round 2 (2026-04-02, shared publicly by someone else) shows a teal theme, probably the **Teal** preset **(unsure)**.

### Preset structure (from `src/pkjs/config.js`)

- 32 presets in 4 rows of 8 since 2026-12-04: Dark, Light, Color, Special (it was 40 in 5 rows, with Dark+, from v2.2).
- Each preset sets: bg, overlay bg, time text, lit hour/minute/battery/steps, dim hour/minute/battery/steps, hour/minute tips, and line colors l1–l4 (outer-top, inner-top, inner-bottom, outer-bottom).
- Applying a preset also sets the pace marker color to the preset's time-text color. This was decided 2026-10-14: until a marker color is chosen, the marker follows the time text.

## 2. Color rules that were followed

These rules are written with the presets in the settings kit (`src/pkjs/settings_kit.js`, `THEMES`), which every face shares since 2026-12-04; the presets follow them. The current set dates from 2026-12-04 (Sterling's direction, Claude's wording); the rules before that are kept below for history.

- **Time:** white on dark faces, black on light ones. Everything else is quieter than the time.
- **Unlit vs lit:** unlit is a shade of the lit color (darker on dark faces, paler on light ones; on a colored background it reads as an engraved track, darker or lighter than the background). It keeps at least 3:1 contrast from lit wherever the 64-color palette allows, because lit against unlit is what makes the time readable on e-paper. Scarlet's minutes and Lavender fall short and rely on their tips.
- **Tips** (the current hour and minute, color screens only): the time color, white or black. Sterling: the highlight "should usually be white", with "a more muted approach" as an option (the info-line tint). Classic keeps its mint tips.
- **Info lines:** a tint of the theme color, never the time color, at most two colors: one for the inner pair, one for the outer. Shades of the theme read better than grey "when other colors are involved" (Sterling).
- **Hours and minutes** may sit one step apart in hue where it fits, as Radium's green to cyan does; most presets keep one hue.
- **Black and white watches:** all text strictly black or white; halftones only for unlit tracks.
- **Order:** each row runs red, orange, yellow, green, blue, purple, then a neutral.

Before 2026-12-04:

- **Dim (unlit) vs lit:**
  - Monochrome dark themes: dim is a dark shade of the same hue.
  - Achromatic themes (Slate, Ash): dim is `#555555` (Ash uses `#AAAAAA` on its grey background).
  - Light-background themes: dim is a pale or pastel version of the accent.
  - Split themes: each channel's dim is the dark shade of that channel's hue.
- **Tips** (leading tick, color screens only): a lighter tint of the lit color on dark themes, or a darker shade on light themes, so the newest minute and hour stand out. Some showpieces use white.
- **Info line colors:** outer lines (1 and 4) usually a quieter grey or dark accent; inner lines (2 and 3) a pastel of the accent. The pair nearest the time is the brighter one.
- **Pace color on the steps ring** (2026-10-13, Sterling): use one palette, "the brightest boldest version of each color in the scale", because the ring is a single line "not fighting anything else for text contrast".
  - Thresholds of steps vs a typical day: ≤30 % red `#FF0000`, ≤60 % orange `#FF5500`, ≤90 % yellow `#FFFF00`, ≤200 % green `#00FF00`, ≤400 % blue `#0055FF`, ≤700 % violet `#AA00FF`, above that magenta `#FF00FF`.
  - Pace is hidden when the typical value is below 300 steps (Claude's choice, open to change).
  - Both pace options default ON. Sterling set that himself on 2026-10-13, overriding Claude's default-off.
- **Battery ring override** (2026-10-14, default off):
  - Colors the ring by level: ≤20 % red, ≤50 % yellow, above green. An earlier version also recolored the battery info-line text; Sterling rejected that.
  - The bright hues washed out on light backgrounds, so light themes use darker lit colors (`#AA0000`, `#AA5500`, `#00AA55`) and a pale unfilled track (`#FFAAAA`, `#FFFFAA`, `#AAFFAA`).
  - Dark themes use `#FF0000` / `#FFFF00` / `#00FF00` with dark tracks (`#550000`, `#555500`, `#005500`).
- **Black-and-white watches** (aplite, diorite, flint):
  - Presets and color pickers are hidden; there is only an Invert switch.
  - Lit is white and unlit dark grey (inverted: black and light grey).
  - Minute ticks are 2 degrees wide with no gaps cut between them; color screens draw 1-degree ticks.
  - Pace color and battery colors don't exist on B&W; the pace marker does.
- **Seen on a real watch:**
  - 2026-04-09/10: photos of the Bluetooth-disconnect rune with its "!" showed a diagonal artifact on the "!" dot. v2.3 fixed it by drawing the dot as four explicit pixels.
  - The v2.4 icon pass (2026-10-14) dropped the "!" altogether; `draw_bt_icon` now draws the rune only. The comment in `draw_info_line` that says "rune+!" is stale.
  - 2026-10-16/17: gabbro overlay, ring and fonts (bold LECO 60 too heavy; regular chosen).
  - 2026-11-04: emery ring 8 / gap 6 looked wrong; back to 6 / 4.
  - No preset-by-preset legibility check on a watch is recorded.

## 3. Info lines: decisions not in PROJECT_CONTEXT.md or the curation plan

- **Option names in the picker** (`config.js`, IDs = `FIELD_*` in `main.c`):

  | ID | Label | Shown as |
  |---|---|---|
  | 0 | None | blank |
  | 1 | Day | `WEDNESDAY` |
  | 2 | Date | `MAR 01` |
  | 3 | Day + Date | `MON MAR 01` |
  | 4 | Steps | steps icon + `12,345` |
  | 5 | Temp (F) | weather icon + `72F` |
  | 6 | Temp (C) | weather icon + `22C` |
  | 7 | Battery | icon + `85%` |
  | 8 | Distance | steps icon + `4.2mi` or `4.2km` |
  | 9 | Active Calories | icon + `350cal` |
  | 10 | Bluetooth | blank when connected; the BT rune (no "!" since v2.4) when not |
  | 11 | Heart rate | heart icon + `72bpm` |
  | 12 | Sunrise | sun icon + `6:23am` |
  | 13 | Sunset | sun icon + `6:23pm` |
  | 14 | Daylight | sun icon + `13h59m` |
  | 15 | UV Index | sun icon + `UV 5` |
  | 16 | Air Quality (AQI) | haze icon + `AQI 42` |
  | 17 | Step Pace % | steps icon + `112%` |
  | 18 | Typical Steps | steps icon + `typ 4,200` |
  | 19 | Light Left | sun icon + `3h20m` |
  | 20 | Sleep | `Zz 7h45m` (no icon) |
  | 21 | (debug only) | rulers; compiled only with `DEBUG_FIELDS` |

  Distance units follow the watch locale: miles for `en_US`, km otherwise.

- **Defaults:** line 2 = Day, line 3 = Date, lines 1 and 4 = None. That is the 2015 overlay layout: day above the time, date below.
- **What Sterling wanted shown where:**
  - 2026-11-07: keep both the two-line form ("Wednesday" / "March 10") and the one-line "Wed Mar 10". He personally prefers the one-line form because it frees a line.
  - Outer slots are tighter than inner. Day and Day + Date stay out of the outer slots.
  - Combos only where they fit, probably the Large overlay or inner slots only.
  - Radium and TallBoy should offer the same options unless there is a reason not to.
- **Parked ideas (not approved):** Claude's suggested combos beyond TallBoy's set: steps · distance, heart · steps or calories · heart, daylight left · sunset, temp · AQI. Sterling did not pick from them before the conversation moved on.
- **Not decided:** what happens to a saved choice that becomes hidden. Claude proposed keeping it selected and marked "(unavailable at this size)" rather than silently resetting it; this was not confirmed.
- The Sleep line has no icon, which breaks the icon pattern. It was never raised **(unsure whether intended)**.

## 4. Settings page

- **Layout, top to bottom:**
  1. Info Overlay (mode radio; size choice on emery and gabbro only)
  2. Info Lines (four dropdowns)
  3. Presets
  4. Colors (Text, Lit, Unlit, Base; each expands, and group swatches cascade to their members)
  5. Display (Invert; B&W watches only)
  6. Outer Ring (show, mode, pace options, battery colors)
  7. Health (step goal 1,000–30,000 in steps of 500)
  8. Save
- **Why this order:** not recorded **(unsure)**. Overlay and info lines (what the face shows) come before colors (how it looks), and the per-platform sections simply drop out.
- **Theming:**
  - Dark page `#111`, cards `#1A1A1A`, accent mint `#AAFFAA` (the Classic preset's tip color and the default's inner-line color), "Radium **2**" title with the 2 in mint.
  - The page is a `data:` URL built in `config.js`, so nothing is hosted.
- **Changes Sterling asked for, with dates:**
  - 2026-10-13: the large-overlay option was missing on the Pebble Round 2. `index.js` never told the page it was on gabbro. Fixed, and the size choice became Small / Medium / Large on emery and gabbro.
  - 2026-10-17: the pace marker color picker moved to Colors → Lit → Outer Ring.
  - 2026-10-23/24: the page now pre-checks Large on gabbro to match the watch default.
  - 2026-11-07 (approved, not built):
    - Group the info-line pickers by topic: Time & date, Activity, Body, Weather & air, Sun & light, Combos, Device (battery, Bluetooth) last. Sterling said Device is "there because some people use it. I think it's irrelevant".
    - Alphabetical order inside a group is the fallback.
    - Hide unusable options everywhere: "no needless noise. unusable options should always be hidden, across the board. only as complex as needed, no more".
- **AppMessage keys:** 31 settings keys from the page plus 8 environment keys from `index.js`, 39 in `package.json` (v2.4 appends `TempUnit` and `DistUnit`, 41). New keys go on the end; existing ones are not renamed or renumbered. (Sterling, 2026-12-04, allows breaking them when a reorganization needs it: "like 2 people use my faces".)
- **Known gaps, closed in v2.4 (2026-12-04):**
  - Chalk now offers Small (the default) and Medium overlays; before, it always saved Small, although the watch code could draw Medium there.
  - Heart rate is offered only on watches with the sensor (emery and diorite).

## 5. TallBoy pace background (what this conversation touched)

The conversation ported TallBoy's pace idea to Radium (2026-10-13). It did not design TallBoy's palettes. Their history is in TallBoy's repo; the facts below are from TallBoy's code.

- Pace = today's steps vs the same-weekday average over up to 4 weeks (Pebble Health). Thresholds 30 / 60 / 90 / 200 / 400 / 700 % in both faces.
- TallBoy has three palettes (v3.62), plus a static mode:
  - **Dark** (max channel `AA`, white text): `#AA0000 → #AA5500 → #AAAA00 → #00AA00 → #0000AA → #5500AA → #AA00AA`
  - **Medium** (white text; Chrome Yellow and May Green replace pure yellow and green so the white text never has to flip): `#FF0000 → #FF5500 → #FFAA00 → #55AA55 → #0000FF → #5500AA → #AA00AA`
  - **Light** (min channel `55`, black text): `#FF5555 → #FFAA55 → #FFFF55 → #AAFF55 → #55AAFF → #5555FF → #FF55FF`
- No step data or 0 % shows a black background.
- **Radium uses a different set on purpose:** it colors a thin ring, not a background behind text. So it takes the brightest version of each hue (`#FF0000, #FF5500, #FFFF00, #00FF00, #0055FF, #AA00FF, #FF00FF`), per Sterling 2026-10-13. Don't unify the two without that reason in mind.

## 6. Things a newcomer would get wrong

- **Overlay constants are radii, not diameters.** Sterling remembered "70 / 80 / 90" when the code held 60 / 70 / 80. Large went through radii 86, 91, 85 and settled at 90 on 2026-10-17. 85 looked the same as 80 on the watch. Say "radius" or "diameter" every time.
- **Saved settings.** The stored value 1 for overlay size means Medium today; it was "Large" through v2.3.1, same look. Pace and solar settings live under their own persist keys so new options never reset old ones. Never reorder `RadiumSettings`.
- **Public version vs internal labels.** The store shows v2.3.1 and `package.json` says 2.3.0. "v2.5" and "v2.6" in `main.c` comments are internal labels. Sterling bumps the public number only on store releases; everything since v2.3.1 is "v2.4 (unreleased)".
- **Hours and minutes.** Hours are on the left half and minutes on the right, both filling clockwise, as in 2015. Some older comments said top and bottom; a later commit corrected them.
- **Shake is the only switcher.** A wrist shake (flick) toggles or reveals the overlay. Touch does nothing in this face, including on the touchscreen watches (emery, gabbro). The code listens with `accel_tap_service`, which is Pebble's name for the shake/flick event, not a screen tap.
- **Shake / overlay modes.**
  - Stored values: 0 Always On, 1 Always Off, 2 Shake (toggle), 3 "1 min" (shake shows the overlay for 60 s, then back to art).
  - Through v2.3.1 the code and the config page defaulted to **Shake (2)**, with the overlay starting visible.
  - On 2026-12-04 Sterling described the "1 min" mode as the intended default, and it became the default the same day (v2.4 dev, unreleased): the info shows for a minute when the face opens and after each shake.
  - Sterling also referred to a debug shake-to-cycle mode. No such mode was found in the current code or its history **(unsure what it refers to; ask before building it)**.
- **Bold fonts.** Pebble has no bold LECO 42. A fake-bold Medium (3×3 overstrike) was tried on 2026-10-14 and removed at Sterling's request. Bold LECO 60 for Large was tried and rejected as too heavy (2026-10-16).
- **Measure on a device before judging fit.** Sterling's 2026-11-06 recollection of a one-character date overflow did not match the measurements; he agreed it was probably wrong.
- **No device result for fit-or-shrink.** The fit-or-shrink build (2026-11-08) has no recorded watch test; the 2026-12-04 emulator measurement is the best evidence so far.
