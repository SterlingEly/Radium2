# Info line audit: Radium 2 and TallBoy (2026-11-06, updated 2026-11-08)

Status: measurement record. Built from device-measured glyph widths (Radium `DEBUG_MEASURE` log from gabbro, emery, a 144x168 rect and chalk; identical on all four) and the Radium `DEBUG_FIELDS` chord logs (gabbro and emery). Text width = sum of per-glyph advances (verified: it reproduces every measured string exactly, so there is no kerning). Slack = pixels available minus pixels needed; negative = overflows.

Companion: [`info-line-curation-plan.md`](info-line-curation-plan.md). The debug tooling that produced these numbers is described in `PROJECT_CONTEXT.md` ("Debug tooling") and is switched off in the code (commit `13d4303`).

## Glyph widths (px)
| Font | digits | caps | lowercase | narrow `I i l j , . : space` | wide |
|---|---|---|---|---|---|
| Gothic 18 Bold (Small / rect+chalk TallBoy) | 8 | 8-9 | 7-8 | 3-4 | M W m w 12, % 14 |
| Gothic 24 Bold (Medium, Large, emery+gabbro TallBoy) | 10 | 9-10 | 9 | 4 | M W 12, m 14, w 12, % 17 |

The middle dot used by TallBoy's combined lines (` · `) was measured on 2026-11-08: 4 px per dot at both sizes (12 px including the two spaces). The tables below already use 4 px.

Identical on every platform (aplite/basalt/diorite/flint/chalk/emery/gabbro use the same system fonts), so one table serves all.

## Text-box ink rows (measured from emulator screenshots, 2026-11-07)
Glyphs sit low in their text box. Digits and capitals occupy box rows 7..17 (11 px) for Gothic 18 in a 20 px box, and rows 10..23 (14 px) for Gothic 24 in a 28 px box. Descenders (g j p q y) fall below those rows. Small and Medium slots are exact top/bottom mirrors of each other; Large's two lines below the time are about 2 px lower than a mirror (left alone, tuned by eye).

## Radium 2: slot budgets (ink-based)
Method: the circle chord at the farthest ink corner of the line's ink rows. This is less pessimistic than the box-edge chords in the first `DBG` logs. Icon lines subtract icon + gap (15 px Small, 20 px Medium/Large). Real fit still needs a device look; allow a few px margin from the ticks.

The same math now runs on the watch: `prv_slot_budget(cy, r, y, large)` in `main.c` returns `2*isqrt(r^2 - d^2) + 1 - INFO_FIT_MARGIN`, where `d` is the larger of the distances from the circle centre to the top and bottom ink rows.

| Size | Inner chord (plain / icon text) | Outer chord (plain / icon text) | Inner in cells | Outer in cells |
|---|---|---|---|---|
| Small | 105 / 90 | 77 / 62 | 13.1 / 11.2 | 9.6 / 7.8 |
| Medium | 121 / 101 | 85 / 65 | 12.1 / 10.1 | 8.5 / 6.5 |
| Large | 155 / 135 | 115 / 95 | 15.5 / 13.5 | 11.5 / 9.5 |

"Cells" = px divided by the digit width of that size (8 or 10), a font-independent way to compare slots.

## Radium 2 fields vs inner/outer slots (slack in px; icon already subtracted)
Before the fit-or-shrink change (commit `10b3ebd`). Rows marked ✗ are the four cases the change addresses.

| Field | Worst-case text | w@18 | w@24 | Small inner | Small outer | Medium inner | Medium outer | Large inner | Large outer |
|---|---|---|---|---|---|---|---|---|---|
| Day (long) | `WEDNESDAY` | 83 | 89 | ✓ +22 | ✗ -6 | ✓ +32 | ✗ -4 | ✓ +66 | ✓ +26 |
| Date | `MAR 01` | 50 | 56 | ✓ +55 | ✓ +27 | ✓ +65 | ✓ +29 | ✓ +99 | ✓ +59 |
| Day+Date | `MON MAR 01` | 84 | 92 | ✓ +21 | ✗ -7 | ✓ +29 | ✗ -7 | ✓ +63 | ✓ +23 |
| Steps (icon) | `99,999` | 44 | 54 | ✓ +46 | ✓ +18 | ✓ +47 | ✓ +11 | ✓ +81 | ✓ +41 |
| Temp F (icon) | `100F` | 32 | 39 | ✓ +58 | ✓ +30 | ✓ +62 | ✓ +26 | ✓ +96 | ✓ +56 |
| Temp C (icon) | `-40C` | 32 | 36 | ✓ +58 | ✓ +30 | ✓ +65 | ✓ +29 | ✓ +99 | ✓ +59 |
| Battery (icon) | `100%` | 38 | 47 | ✓ +52 | ✓ +24 | ✓ +54 | ✓ +18 | ✓ +88 | ✓ +48 |
| Distance (icon) | `99.9km` | 47 | 56 | ✓ +43 | ✓ +15 | ✓ +45 | ✓ +9 | ✓ +79 | ✓ +39 |
| Calories (icon) | `9999cal` | 52 | 62 | ✓ +38 | ✓ +10 | ✓ +39 | ~ +3 | ✓ +73 | ✓ +33 |
| Heart (icon) | `199bpm` | 52 | 62 | ✓ +38 | ✓ +10 | ✓ +39 | ~ +3 | ✓ +73 | ✓ +33 |
| Sunrise (icon) | `10:00am` | 56 | 67 | ✓ +34 | ✓ +6 | ✓ +34 | ✗ -2 | ✓ +68 | ✓ +28 |
| Sunset (icon) | `10:00am` | 56 | 67 | ✓ +34 | ✓ +6 | ✓ +34 | ✗ -2 | ✓ +68 | ✓ +28 |
| Daylight (icon) | `13h59m` | 52 | 63 | ✓ +38 | ✓ +10 | ✓ +38 | ~ +2 | ✓ +72 | ✓ +32 |
| UV (icon) | `UV 11` | 38 | 44 | ✓ +52 | ✓ +24 | ✓ +57 | ✓ +21 | ✓ +91 | ✓ +51 |
| AQI (icon) | `AQI 500` | 50 | 58 | ✓ +40 | ✓ +12 | ✓ +43 | ✓ +7 | ✓ +77 | ✓ +37 |
| Pace (icon) | `999%` | 38 | 47 | ✓ +52 | ✓ +24 | ✓ +54 | ✓ +18 | ✓ +88 | ✓ +48 |
| Typical (icon) | `typ 99,999` | 70 | 83 | ✓ +20 | ✗ -8 | ✓ +18 | ✗ -18 | ✓ +52 | ✓ +12 |
| Light left (icon) | `13h59m` | 52 | 63 | ✓ +38 | ✓ +10 | ✓ +38 | ~ +2 | ✓ +72 | ✓ +32 |
| Sleep | `Zz 12h59m` | 71 | 84 | ✓ +34 | ✓ +6 | ✓ +37 | ~ +1 | ✓ +71 | ✓ +31 |

Reading it: inner slots fit everything at every size (smallest slack +18). The outer slots are the binding set: long day name, day+date, "typ 99,999" and (at Medium) 12-hour sunrise/sunset do not fit; calories, heart rate, daylight and light-left are within a few px at Medium.

## TallBoy: stacked column (info beside the stacked time digits)
Available width = column width (rect/chalk/emery/gabbro: 71 / 89 / 99 / 133 px; computed from `SIDE_MARGIN` and the slot pitch in TallBoy's `prv_stacked_geom`); icon lines also subtract icon + gap (15 px on rect/chalk, 20 px on emery/gabbro). Round screens (chalk, gabbro) are additionally limited by the bezel, which is NOT modeled here, so chalk/gabbro numbers are upper bounds. TallBoy uses the trailing-ellipsis overflow mode, so a miss costs the overflow plus the "...".
| Slot | Text | w@18 | w@24 | rect 144 | chalk 180 | emery 200 | gabbro 260 |
|---|---|---|---|---|---|---|---|
| Day | `Wednesday` | 75 | 82 | ✗ -4 | ✓ +14 | ✓ +17 | ✓ +51 |
| Date | `May 10` | 48 | 54 | ✓ +23 | ✓ +41 | ✓ +45 | ✓ +79 |
| Day+Date | `Mon, May 10` | 84 | 92 | ✗ -13 | ~ +5 | ✓ +7 | ✓ +41 |
| Temp (icon) | `100 F` | 36 | 43 | ✓ +20 | ✓ +38 | ✓ +36 | ✓ +70 |
| Weather (icon) | `100 F` | 36 | 43 | ✓ +20 | ✓ +38 | ✓ +36 | ✓ +70 |
| Steps (icon) | `99,999` | 44 | 54 | ✓ +12 | ✓ +30 | ✓ +25 | ✓ +59 |
| Distance (icon) | `99.9mi` | 44 | 52 | ✓ +12 | ✓ +30 | ✓ +27 | ✓ +61 |
| Typical (so far) (icon) | `typ 99,999` | 70 | 83 | ✗ -14 | ~ +4 | ✗ -4 | ✓ +30 |
| Pace (icon) | `999%` | 38 | 47 | ✓ +18 | ✓ +36 | ✓ +32 | ✓ +66 |
| Calories (icon) | `9999` | 32 | 40 | ✓ +24 | ✓ +42 | ✓ +39 | ✓ +73 |
| Heart (icon) | `199` | 24 | 30 | ✓ +32 | ✓ +50 | ✓ +49 | ✓ +83 |
| Sunrise (icon) | `12:59pm` | 56 | 67 | ~ +0 | ✓ +18 | ✓ +12 | ✓ +46 |
| Sunset (icon) | `12:59pm` | 56 | 67 | ~ +0 | ✓ +18 | ✓ +12 | ✓ +46 |
| Daylight (icon) | `13h59m` | 52 | 63 | ~ +4 | ✓ +22 | ✓ +16 | ✓ +50 |
| Battery (icon) | `100% +` | 52 | 61 | ~ +4 | ✓ +22 | ✓ +18 | ✓ +52 |
| Bluetooth (icon) | `no bt` | 34 | 38 | ✓ +22 | ✓ +40 | ✓ +41 | ✓ +75 |
| Sun times (icon) | `12:59pm` | 56 | 67 | ~ +0 | ✓ +18 | ✓ +12 | ✓ +46 |
| UV (icon) | `UV 11` | 38 | 44 | ✓ +18 | ✓ +36 | ✓ +35 | ✓ +69 |
| Light left (icon) | `13h59m` | 52 | 63 | ~ +4 | ✓ +22 | ✓ +16 | ✓ +50 |
| Typical day (icon) | `typ 99,999` | 70 | 83 | ✗ -14 | ~ +4 | ✗ -4 | ✓ +30 |
| Cal total (icon) | `99999` | 40 | 50 | ✓ +16 | ✓ +34 | ✓ +29 | ✓ +63 |
| Sleep (icon) | `12h59m` | 52 | 63 | ~ +4 | ✓ +22 | ✓ +16 | ✓ +50 |
| AQI (icon) | `AQI 500` | 50 | 58 | ✓ +6 | ✓ +24 | ✓ +21 | ✓ +55 |

## TallBoy: wide mode (full-width lines, centered)
Available width = screen width - 2. Round screens are limited by the bezel at the line position (not modeled; upper bound). Rows are the longest forms; many are combined metrics.
| Slot | Text | w@18 | w@24 | rect 144 | chalk 180 | emery 200 | gabbro 260 |
|---|---|---|---|---|---|---|---|
| Day | `Wednesday` | 75 | 82 | ✓ +67 | ✓ +103 | ✓ +116 | ✓ +176 |
| Date | `September 10` | 93 | 106 | ✓ +49 | ✓ +85 | ✓ +92 | ✓ +152 |
| Day+Date | `Wednesday, September 10` | 176 | 196 | ✗ -34 | ~ +2 | ~ +2 | ✓ +62 |
| Temp (icon) | `100 F` | 36 | 43 | ✓ +91 | ✓ +127 | ✓ +135 | ✓ +195 |
| Weather (icon) | `100 F, partly cloudy` | 132 | 148 | ✗ -5 | ✓ +31 | ✓ +30 | ✓ +90 |
| Steps (icon) | `99,999 steps · 99.9mi` | 140 | 161 | ✗ -13 | ✓ +23 | ✓ +17 | ✓ +77 |
| Distance (icon) | `99.9mi` | 44 | 52 | ✓ +83 | ✓ +119 | ✓ +126 | ✓ +186 |
| Typical (so far) (icon) | `typ 99,999` | 70 | 83 | ✓ +57 | ✓ +93 | ✓ +95 | ✓ +155 |
| Pace (icon) | `typ 99,999 · 999%` | 120 | 142 | ✓ +7 | ✓ +43 | ✓ +36 | ✓ +96 |
| Calories (icon) | `9999 cal · 199 bpm` | 124 | 144 | ~ +3 | ✓ +39 | ✓ +34 | ✓ +94 |
| Heart (icon) | `199 bpm` | 56 | 66 | ✓ +71 | ✓ +107 | ✓ +112 | ✓ +172 |
| Sunrise (icon) | `12:59pm` | 56 | 67 | ✓ +71 | ✓ +107 | ✓ +111 | ✓ +171 |
| Sunset (icon) | `12:59pm` | 56 | 67 | ✓ +71 | ✓ +107 | ✓ +111 | ✓ +171 |
| Daylight (icon) | `13h59m` | 52 | 63 | ✓ +75 | ✓ +111 | ✓ +115 | ✓ +175 |
| Battery (icon) | `100% +` | 52 | 61 | ✓ +75 | ✓ +111 | ✓ +117 | ✓ +177 |
| Bluetooth (icon) | `no bt` | 34 | 38 | ✓ +93 | ✓ +129 | ✓ +140 | ✓ +200 |
| Sun times (icon) | `12:59pm · 12:59pm` | 124 | 146 | ~ +3 | ✓ +39 | ✓ +32 | ✓ +92 |
| Steps+Typ (icon) | `99,999 steps · typ 99,999` | 166 | 192 | ✗ -39 | ✗ -3 | ✗ -14 | ✓ +46 |
| Typ+Pace (icon) | `typ 99,999 · 999%` | 120 | 142 | ✓ +7 | ✓ +43 | ✓ +36 | ✓ +96 |
| Bat+BT (icon) | `100% + · no bt` | 98 | 111 | ✓ +29 | ✓ +65 | ✓ +67 | ✓ +127 |
| UV (icon) | `UV index 11` | 78 | 88 | ✓ +49 | ✓ +85 | ✓ +90 | ✓ +150 |
| Light left (icon) | `13h 59m daylight left` | 142 | 162 | ✗ -15 | ✓ +21 | ✓ +16 | ✓ +76 |
| UV+Light (icon) | `UV 11 · 13h 59m light` | 140 | 160 | ✗ -13 | ✓ +23 | ✓ +18 | ✓ +78 |
| Weather+UV (icon) | `100 F · UV 11` | 86 | 99 | ✓ +41 | ✓ +77 | ✓ +79 | ✓ +139 |
| Typical day (icon) | `typical 99,999 steps` | 134 | 152 | ✗ -7 | ✓ +29 | ✓ +26 | ✓ +86 |
| Cal total (icon) | `9999 active · 9999 resting` | 173 | 198 | ✗ -46 | ✗ -10 | ✗ -20 | ✓ +40 |
| Sleep (icon) | `12h 59m sleep` | 95 | 109 | ✓ +32 | ✓ +68 | ✓ +69 | ✓ +129 |
| AQI (icon) | `AQI 500` | 50 | 58 | ✓ +77 | ✓ +113 | ✓ +120 | ✓ +180 |
| Temp+UV+AQI (icon) | `100 F · UV 11 · AQI 500` | 148 | 169 | ✗ -21 | ✓ +15 | ✓ +9 | ✓ +69 |

## `GTextOverflowModeFill` behavior (measured on device, 2026-11-06 and 2026-11-07)
- No wrap, no ellipsis, no dropped words. Text wider than its box simply runs on.
- Alignment: when the text is wider than its box, Fill **ignores right and center alignment**, anchors the text at the box's left edge and lets it run off the right. Observed on gabbro and emery with deliberately far-too-wide rulers (debug rows 0-1 right-aligned, rows 2-3 centered, left-aligned tested earlier). Text only slightly too wide has not been tested separately and is assumed to behave the same.
- Sterling's preference (2026-11-06): a slight overflow is better than an ellipsis or a cut-off, as long as nothing huge breaks the look.

## Open checks and caveats
- Radium: confirm on device that outer slots at Medium clear the ticks when a line is within ~3 px of the budget. Descenders fall below the cap-height ink assumed here.
- TallBoy round-screen bezel limits are not modeled (stacked chalk/gabbro columns and all wide lines on round).
- TallBoy stacked 144x168: "Day+Date" (e.g. "Mon, May 10") is -13 px and "typ 99,999" is -14 px; dropping the comma saves only ~4 px. Sterling recalled a 1-character miss fixed by dropping the comma; that matches no row here exactly (he agreed on 2026-11-07 that his recollection was likely wrong).
- Rows were computed from per-glyph widths, not from rendered screenshots of every string; treat a small positive slack as unverified until seen on a device.
