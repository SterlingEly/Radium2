# Radium 2 — Store Listing

**Live listing:** Pebble App Store https://apps.repebble.com/radium-2-radial-bar-graph_69a6531826cc4f0009c65926 · Rebble App Store https://apps.rebble.io/en_US/application/69a6531826cc4f0009c65926

**Predecessor:** the original Radium (MicroByte, 2016) is still listed: Pebble App Store https://apps.repebble.com/radium_584b212dce45dc907d00008f · Rebble App Store https://apps.rebble.io/en_US/application/584b212dce45dc907d00008f

> The sections down to "Release Notes" are the **live v2.3.1 listing**. The "NEXT RELEASE (DRAFT)" block at the end is unreleased v2.4 material and is not live.

## Name
Radium 2

## Short Description
Radial bar graph watchface. Hours and minutes as arcs, battery and steps on the outer ring.

## Full Description

A radial bar graph watchface.
Time and energy flowing around your wrist — hours and minutes as arcs, with battery & steps or sunrise & sunset on the outer ring.

The left half of the face fills with hour blocks, sweeping clockwise from the bottom. The right half fills with minute ticks: 60 individual marks in groups of five, lighting up clockwise from the top. The outer ring tracks step count toward your daily goal on the left side and battery level on the right — or switch to the Sunrise & Sunset ring, where the right arc shows daylight remaining and the left arc counts down to sunrise.

In the center, an optional overlay shows the time and up to four configurable information lines — mix and match day, date, weather, steps, distance, active calories, battery %, Bluetooth status, sunrise/sunset times, and more however you like. Shake to dismiss it and see the full radial display: a pure starburst of glowing geometry. Shake again to bring it back. (Or set the overlay to always-on or always-off in settings.)

Radium 2 is a complete rebuild of the original Radium watchface, designed for Pebble Time Round in 2015 and first published in 2016. Rebuilt for all Pebble platforms with 40 color presets and full per-element color customization.

---
FEATURES:
- Radial bar graph display — hours on the left, minutes on the right
- 24h mode: each hour slot splits into two half-segments
- Optional outer ring: step count (left half) and battery level (right half), or Sunrise & Sunset (daylight remaining / time until sunrise)
- Four configurable info lines: day, date, weather, steps, distance, calories, battery %, Bluetooth status, heart rate, sunrise, sunset, daylight duration, or none
- Live weather from Open-Meteo — no account or API key required
- Bluetooth alert: watch vibrates when phone connection is lost (can be switched off; never during Quiet Time), and the Bluetooth info line shows a BT rune
- Charging indicator: battery icon swaps to a lightning bolt when on the charger
- Full per-element color customization: 17 independent color slots
- 40 color presets in five rows: Dark, Dark+, Light, Color, Special
- B&W invert mode for Pebble Classic, Pebble 2, and Pebble 2 Duo
- Shake to toggle info overlay on/off (or set always-on / always-off)
- Art mode: set overlay to Always Off for a pure full-face starburst
- 1-minute overlay mode: Art Mode by default, one shake shows info for 60 seconds
- Two info overlay sizes for new Pebbles: Small and Large (Large default on Pebble Time 2 and Round 2)

PLATFORMS:
Pebble Classic/Steel · Pebble Time/Steel · Pebble Time Round · Pebble 2 · Pebble Time 2 · Pebble 2 Duo · Pebble Round 2

---
2015: Original Radium design by Sterling Ely
2015: Prototype implementation by MathewReiss
2016: Completed by MicroByte
2026: Radium 2 rebuilt by Sterling Ely & Claude (Anthropic)

Weather, UV and air quality data from Open-Meteo. Air quality data is CAMS ENSEMBLE (Copernicus Atmosphere Monitoring Service) via Open-Meteo.

The original Radium (2016) is still on the store: https://apps.repebble.com/radium_584b212dce45dc907d00008f

Feedback is appreciated: please hit me up at @sterlingely on Twitter/X with any bugs or feature requests!

---

## Release Notes

### v2.3.1
- Fixed: Large overlay size option now appears in settings on Pebble Time 2 and Round 2 (and defaults to on, matching the watchface)
- Fixed: Heart rate display now works correctly on supported models
- Minor: Health data (steps, distance, calories, heart rate) now refreshes in sync with the minute tick

### v2.3
Solar Ring, new Info Fields, and a Bluetooth Disconnect Indicator, oh my!
- Solar Ring Mode: A snazzy new outer ring option that tracks the sun instead of steps & battery. The right arc shows daylight remaining; the left arc shows time until sunrise. (stays alive on cached data if you lose phone connection)
- New Info Line Fields:
  - ☀️ Sunrise, Sunset, Daylight duration
  - 🔷 Bluetooth Disconnect Indicator: shows a BT icon when your phone disconnects (blank when connected)
  - ♥ Heart rate (BPM, on supported models)

### v2.2
- The text above & below the time are now 4 configurable info lines: Each can show day, date, weather, steps, distance, active calories, battery %, or nothing!
- Introducing 1-minute overlay mode: The watchface defaults to "art mode" while at rest, and a shake brings up the detailed info display for 60 seconds!
- Leading-tick highlights: The current hour and minute ticks are independently colorable, bringing the total customizable color slots to 17!
- New large overlay sizes for Pebble Time 2 & Round 2: Big info display or more room for the radial starburst? The choice is yours!
- 40 redesigned color presets: 40% prettier!
- ...all that and a couple of bug fixes!

### v2.1
- 40 color presets across five rows (Dark, Dark+, Light, Color, Special) — up from 24
- 12 independent color slots: every element (hours, minutes, battery, steps, text, overlay, background) fully customizable
- Independent unlit/dim colors per element
- Overlay background color now independently configurable
- Cascade color picker: tap any parent swatch to set a whole group at once
- Bug fixes: platform detection, settings persistence, overlay on round platforms

### v2.0
- Complete rebuild from the original Radium codebase
- Radial bar graph restored: wedge ticks on rect, arc ticks on round
- Outer ring: battery right, steps left
- Overlay with day / time / date; shake-to-toggle
- 24 color presets (Dark, Light, Color), 9 color slots
- Supports all Pebble platforms including Pebble Round 2

---

## NEXT RELEASE (DRAFT) — v2.4, public number TBD. NOT LIVE.

Drafted 2026-10-24 from `CHANGELOG.md` ("v2.4 unreleased"). Built for all seven platforms with SDK 4.47.3 and emulator-checked on 2026-12-03; only the overlay and ring on a Pebble Round 2 have been looked at on a device. Do not publish until it has been tested on watches.

### Changes to the live copy when v2.4 ships
- FEATURES: replace "Two info overlay sizes for new Pebbles: Small and Large (Large default on Pebble Time 2 and Round 2)" with "Three info overlay sizes on Pebble Time 2 and Round 2: Small, Medium and Large (Large is the default on Round 2, Medium on Time 2)"
- FEATURES: add the new info fields and pace features listed below
- Description and FEATURES: "40 color presets" becomes "32 color presets"; "in five rows: Dark, Dark+, Light, Color, Special" becomes "in four rows: Dark, Light, Color, Special"
- Description: "Shake to dismiss it and see the full radial display" and FEATURES "Shake to toggle info overlay on/off" describe the old Shake default; Shake is still the default (2026-12-10); mention the new 1 min mode, which shows the overlay for a minute at launch and after each shake
- Add a PERMISSIONS block above PLATFORMS, so people see what each permission the phone app asks for is used for (the app itself has no place for a note per permission; Sterling, 2026-12-22, asked for one):

```
PERMISSIONS (what each one is for):
- Health: steps, distance, calories, heart rate and sleep for the info lines and the pace ring. Read on the watch.
- Location: finds your weather, UV, air quality, sunrise and sunset. Only a rounded position (about 1 km) goes to Open-Meteo, about every 30 minutes.
- Internet: reaches only Open-Meteo, for weather and air quality. No account, no ads, no tracking.
```
- Credits and thanks (Sterling, 2026-12-28: the store pages "should also thank original collaborators and provide links to the old faces"; he was the designer from the start). Replace the credits block and the "still on the store" line with:

```
2015: Radium designed by Sterling Ely
2015: Prototype by Mathew Reiss
2016: Original Radium completed and released by MicroByte
2026: Radium 2 rebuilt by Sterling Ely & Claude (Anthropic)

Thanks to Mathew Reiss and MicroByte for building the original Radium from my design. It's still on the store: https://apps.repebble.com/radium_584b212dce45dc907d00008f (Rebble: https://apps.rebble.io/en_US/application/584b212dce45dc907d00008f)
```

### Draft release notes

#### v2.4
Bigger overlay, more info, and a pace-aware ring.
- New Large overlay size on Pebble Time 2 and Round 2: a big 60-point time with the same info lines. Pick Small, Medium or Large in settings. (The old "Large" setting is now Medium, with exactly the same look.) Large is the default on Round 2
- New info line fields: UV Index, Air Quality (US AQI), Step Pace %, Typical Steps, Day/Night Left (daylight remaining, or time to sunrise at night), and Sleep
- Pace on the outer ring: the steps arc can take a color that shows how today compares with your typical day, and an optional notch marks where a typical day would have put you
- Optional battery level colors (red / yellow / green) on the battery ring, on color watches
- Thicker outer ring on Pebble Round 2, and a thinner one on Pebble Time Round and the 144×168 Pebbles
- In 1 min mode the info also shows for a minute when the face opens
- Info icons redrawn to match the TallBoy watchface
- The face opens with a quick launch: the ticks and ring fill once, clockwise, lit and unlit together, and the info circle grows in as they land
- On the original Pebble the outer ring is hidden by default; turned on, it shows sunrise & sunset
- "08:04" or "8:04" for 12-hour time (hidden when the watch is set to 24-hour)
- Four info lines by default
- The middle lines can add a second reading when there's room, like steps with pace, or the date with the temperature
- Battery level colors are on by default; Fire & Ice joins the presets
- On black and white watches in 24-hour mode, each two-hour slot is cut in two, one half per hour, like on color watches
- Bluetooth loss buzz has a switch (on by default, never during Quiet Time); the floating lost-phone mark is gone, and the Bluetooth info line still shows it
- Settings that don't apply to your watch are hidden
- Weather, UV and air quality now arrive in a single update, so one failed request no longer blocks the others
- *(Proposed by Claude 2026-12-04; not reviewed by Sterling.)* Info lines fit themselves: each line shows the longest version that fits the circle, so long lines shorten only when they have to
- *(Proposed, same note.)* The same info line options as TallBoy, in a tidier grouped list, with new combos for the middle lines (like Temp · UV · AQI) and a °F / °C and miles / km setting
- *(Proposed, same note.)* The smaller 144×168 Pebbles use the Small overlay
- *(Proposed, same note.)* New colors: 32 presets in spectrum order, bolder and easier to read on every Pebble. The default is now green hours with cyan minutes; the original all-green look is the Classic preset
- *(Proposed, same note.)* A new settings page, laid out like TallBoy's. A new "1 min" overlay mode: the full starburst at rest, and a shake shows the time and info lines for a minute (Shake stays the default)

### Attribution (added 2026-12-12)
The credits above now acknowledge Open-Meteo and CAMS ENSEMBLE (Copernicus Atmosphere Monitoring Service), in the same words as TallBoy's listing (Sterling: "Go ahead n add the credit"). Keep the line in the shipped store copy; README says the same.

### Other pre-release items
- `package.json` still says 2.3.0; set it to the release number
- Create the release tag (not possible through the GitHub bridge; web UI step)
- Check whether the Pebble Plugins preview (announced 2026-10-23) changes anything about location or URL permissions for existing faces before shipping
