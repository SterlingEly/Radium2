# Info line curation plan (2026-11-08, status updated 2026-12-04)

> **2026-12-04: superseded by the v2.4 implementation.** Radium and TallBoy now share one option list (IDs 0–33) and every option has up to four forms, drawn by fit. The current design is in `PROJECT_CONTEXT.md` ("Info lines: forms and fit"); this page is kept as the record of how it was planned and measured. The old field IDs below are the pre-v2.4 numbers.

Companion to [`info-line-audit.md`](info-line-audit.md) (widths, budgets, per-slot slack). This is a plan plus a record of what was done; the Radium part of stage 2 is implemented, everything else is not.

## Principle: fit cascade (replaces hand-curating per platform)
Each field keeps its current text as form 1 and gains up to two shorter forms. At draw time the renderer measures the unit (icon + gap + text) against the slot's width and uses the first form that fits; if none fits, the shortest form is drawn with Fill (runs on, no ellipsis).
- Form 1 is today's text, so every case that already fits renders exactly the same. Only cases that overflow today can change.
- Radium: the slot width comes from geometry (circle radius, slot y, ink rows), the same math as the debug rulers, so no per-platform tables. TallBoy: the column width is already passed to `draw_info_line`.
- Never renumber slot/field IDs (saved settings). Cull options in the config UI only; keep a safe fallback for already-saved values.
- The current implementation draws form 2 if form 1 does not fit even when form 2 also does not fit ("shorter one anyway"). Only two forms exist per field in Radium; the three-form entries below are plans.

## Forms (text-only width in px at Gothic 18 / Gothic 24; icon lines add 15 / 20)
| Field | Form 1 (today) | Form 2 | Form 3 |
|---|---|---|---|
| Radium day (long) | WEDNESDAY 83/89 | WED 29/31 (**implemented**) | |
| Radium day+date | MON MAR 01 84/92 | MON 01 50/56 (**implemented**) | |
| Typical steps (both faces, stacked) | typ 99,999 70/83 | typ 12k 49/57 (**Radium implemented**: `typ 4.2k` below 10,000, `typ 12k` from 10,000) | 4,200 36/44 |
| Sunrise/sunset 12h | 10:00am 56/67 | 10:00a 44/53 (**Radium implemented**) | |
| TallBoy stacked day | Wednesday 75/82 | Wed 28/30 | |
| TallBoy stacked day+date | Mon, May 10 84/92 | Mon 5/10 64/73 | Mon 10 48/54 |
| TallBoy wide day+date | Wednesday, September 10 176/196 | Wednesday, Sep 10 128/142 | Wed, Sep 10 81/90 |
| TallBoy wide weather | 100 F, partly cloudy 132/148 | 100 F, cloudy 88/100 | 100 F 36/43 |
| TallBoy wide steps+distance | 12,345 steps · 4.2mi 132/151 | 12,345 · 4.2mi (about 100/118) | |
| TallBoy wide steps+typ | 99,999 steps · typ 99,999 166/192 | 99,999 · typ 99,999 126/149 | 99,999 · typ 99k 105/123 |
| TallBoy wide calories total | 9999 active · 9999 resting 173/198 | 9999 + 9999 cal 106/124 | 9999 · 9999 76/92 |
| TallBoy wide temp+UV+AQI | 100 F · UV 11 · AQI 42 140/159 | 100 F · UV 11 86/99 | |
| TallBoy wide light left | 13h 59m daylight left 142/162 | 13h 59m left 84/98 | |
| TallBoy wide UV+light | UV 11 · 13h 59m light 140/160 | UV 11 · 13h 59m 106/123 | |
The middle dot is 4 px per dot (measured 2026-11-08).

## What overflowed (from the audit), and the fix
- Radium outer slots (Small and Medium): long day name (Wednesday only), day+date, typical, 12-hour sunrise/sunset with a 2-digit hour. **Handled by the forms above in commit `10b3ebd` (2026-11-08).** Everything else fits; calories, heart rate, daylight, light-left and sleep are within 1-3 px at Medium (no change, verify on device).
- TallBoy stacked, 144x168 rect: Wednesday, `Mon, May 10` (cull this option at this size, per Sterling, or use form 2) and both typical slots; 12:59pm sits at exactly 0 px slack.
- TallBoy stacked, emery: only 5-digit typical misses (-4 px).
- TallBoy wide, rect and chalk: day+date long, weather description, steps combos, calories total, temp+UV+AQI, light left, UV+light. Emery: steps+typ (-14) and calories total (-20).
- Not modeled yet: round bezel limits on TallBoy chalk/gabbro (stacked and wide).

## TallBoy overflow mode (open)
`draw_info_line` in TallBoy has three `GTextOverflowModeTrailingEllipsis` draw calls. Plan: replace them. A plain switch to Fill is **not** enough: Fill ignores right and center alignment when the text is wider than its box (measured 2026-11-07, see the audit), so TallBoy's right-aligned stacked column and centered wide lines would run off to the right. Preferred approach: measure the string and truncate it by characters (or pick the next shorter form) so it always fits, drawing with Fill. Test on device before and after; Sterling wants slight overflow rather than "..." or hard cuts.

## Stages (lowest risk first)
0. Test only: right-aligned and centered Fill behavior; measure the middle dot; optional extra strings. **Done 2026-11-06/07/08.**
1. TallBoy: ellipsis replacement (see above). Check every stacked and wide layout that already fits looks unchanged. **Not started.**
2. Add the cascade helper and forms for only the overflowing cases above (Radium first, then TallBoy). **Radium done (`10b3ebd`, built and device-checked result not recorded); TallBoy not started.** Cases that fit today are untouched by construction.
3. Config cleanup: hide options that cannot show at a size; consider merging duplicates in the picker without changing stored IDs (PACE vs EXP_PACE are identical in wide mode; SUN_TIMES stacked equals SUNRISE; TYPICAL_DAY and EXP_STEPS both read "typ N" for different numbers). **Not started; decisions below.**

## Decisions made with Sterling (2026-11-07), not yet built
- Work one face at a time; Radium first. A revert point exists: branch `revert-pre-infoline-fit` at `e02a1e3` (the debug-on build, before the cascade).
- Keep overlapping options (two lines "Wednesday" + "March 10" **and** one line "Wed Mar 10"). Shorthand such as `typ 12k` and `10:00a` is acceptable.
- Wants combo lines: TallBoy already has them (wide mode); Radium should offer the same info options as TallBoy unless there is a reason not to, probably Large only or inner slots only (for example temp + UV + AQI). TallBoy's wide-only combos: sunrise·sunset, temp·UV, temp·UV·AQI, UV·light remaining, typical·pace %, steps·expected, battery+Bluetooth, active+resting calories. Claude's own suggestions (not approved): steps·distance, heart·steps or calories·heart, daylight left·sunset, temp·AQI. New Radium IDs would start at 22 (21 is the debug field `FIELD_DEBUG`, which is compiled only with `DEBUG_FIELDS`).
- Picker sorting by topic and priority, approved order: Time & date, Activity, Body, Weather & air, Sun & light, Combos, Device last (Sterling: Device is "there because some people use it. I think it's irrelevant"). Alphabetical inside a group is the fallback. Presentation only (`<optgroup>` in `config.js`); IDs and C code unchanged.
- Hide unusable options everywhere, no needless noise: outer slots hide Day and Day+Date (today's behavior); combos only where they fit; heart rate hidden on platforms without the sensor; a saved choice that becomes hidden stays selected and is marked "(unavailable at this size)" rather than silently reset (Claude's proposal, not yet confirmed by Sterling).

## What to test on device after each stage
- Zero-slack cases (rect stacked 12:59pm) still draw without clipping.
- Radium Medium outer: calories, heart rate, daylight, sleep clear the ticks.
- Cascade switch points: a day that triggers the shorter form (Wednesday) in an outer slot, 2-digit sunrise hour, 5-digit typical steps.
- Radium Quick View on rects (the overlay layout shifts).
- Round bezel: TallBoy wide lines at the top and bottom rows on chalk and gabbro.

## Emulator measurement, 2026-12-04
Built on all 7 platforms with worst-case fake data and logged each line's drawn width against `prv_slot_budget`.

Slot budgets in px (outer top, inner top, inner bottom, outer bottom):
| Size | Platforms | Budgets |
|---|---|---|
| Small | all 7 | 77 / 105 / 105 / 77 |
| Medium | chalk, emery, gabbro | 85 / 121 / 121 / 85 |
| Large | emery, gabbro | 121 / 157 / 155 / 115 |

Result: no line is over budget after fit-or-shrink. The shorter form triggers only in outer slots (Day, Day+Date and Typical everywhere; Sunrise and Sunset at Medium).
- Outer slots could now offer Day and Day+Date, since they shrink to `WED` and `WED 30`.
- Steps, distance, pace and typical all draw the same footprints icon.
- The fit-or-shrink comment in `main.c` says v2.6; the version in progress is v2.4.
- Inner slots at Small (105 px) and Large (155 px) have room for most of TallBoy's combos, often without the icon. Medium inner (121 px) fits the shorter combos.
