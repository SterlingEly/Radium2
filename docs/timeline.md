# Radium — timeline

The full dated history of Radium, from Sterling Ely's 2015 design to Radium 2. Sterling designed Radium from the start; Mathew Reiss and MicroByte built the original from his design, and Sterling and Claude rebuilt it in 2026. Each line names where its date comes from. A date that isn't known is marked unknown rather than guessed. The README and PROJECT_CONTEXT carry the main milestones, and STORE_LISTING a short version.

## 2015–2017: the original

| Date | What happened | Where the date comes from |
|---|---|---|
| night of 3 December 2015 | **Design begins.** Sterling Ely starts designing a radial bar graph face for the Pebble Time Round. By the next day the study is already at version A07 ("SBE PTR - Radial Bar Graph A07"). | Sterling's own account, written on December 4, 2015, with the A07 study attached. |
| 9 December 2015 | **Concept posted.** Sterling posts "Watchface Design Concept: "Radium" Radial Bar Graph" on the Pebble Forums and Reddit and asks developers to help build it. Several developers reply the same day, among them Mathew Reiss and MicroByte. | Forum and Reddit posts of that day. |
| 9 December 2015 | **Prototype.** Mathew Reiss builds a working prototype in an afternoon, using the font sizes Sterling specified: repo created at 16:05 UTC, then "Time and Battery", "Minute Ticks", "Time + Text" and a tick width fix by 19:23 UTC. This repository is a fork of it, and those seven commits open its history. | [MathewReiss/radium](https://github.com/MathewReiss/radium) commits `8307154` … `44add90`. |
| 10 December 2015 | Sterling presents Radium's design and geometry (9° blocks with 3° padding), and the live community build, at the first Pebble LA meetup. His slides thank "MathewReiss & MicroByte". | His talk's slides. |
| December 2015 | MicroByte takes over the implementation and codes the weather. | Forum activity, December 14–22, 2015. |
| 13–14 May 2016 | MicroByte returns after a break. Sterling reviews his build: the 12 o'clock hour fill, steps in simple mode, the Bluetooth icon, a ring border artifact, fonts, Basalt and Aplite support and color presets. | Forum messages and Sterling's review notes of those days. |
| 9 December 2016 | **Radium v1.0 released** by MicroByte for Pebble Time and Time Round, a year to the day after the concept post. | The release announcement on Reddit, and the store listing's app ID `584b212dce45dc907d00008f`, whose embedded timestamp reads December 9, 2016, 21:25 UTC. |
| 5 June 2017 | Sterling posts the store link in the forum thread. | The forum thread. |
| unknown | MicroByte's v1.0 source code. It has not been published; the only public Radium code from that era is Mathew Reiss's prototype. | Not found. |

The original Radium is still listed: [Pebble App Store](https://apps.repebble.com/radium_584b212dce45dc907d00008f) · [Rebble App Store](https://apps.rebble.io/en_US/application/584b212dce45dc907d00008f).

## 2026: Radium 2 (Sterling Ely and Claude)

| Date | What happened |
|---|---|
| 28 February 2026 | This repository forked from `MathewReiss/radium`; the rebuild starts that morning. |
| 3 March 2026 | v2.0 (internal): a from-scratch rebuild for every platform, with color settings. |
| 11 March 2026 | **v2.1, first public release** on the Pebble and Rebble app stores: all seven platforms, 40 presets, overlay modes, the battery and steps ring, 24-hour mode. |
| 31 March 2026 | v2.2: four configurable info lines, live weather from Open-Meteo, distance and calories, the 1 min overlay mode, large overlays on new Pebbles. |
| 14 April 2026 | v2.3: the Sunrise & Sunset ring, sunrise, sunset and daylight lines, the Bluetooth disconnect indicator, heart rate. |
| 24 May 2026 | v2.3.1, the live version: heart rate and large-overlay fixes, health data refreshed with the minute. |
| 13–17 October 2026 | v2.4 work begins (unreleased): three overlay sizes, TallBoy's icons, UV, air quality, pace color and the pace notch. |
| November 2026 | Ring and tick geometry remeasured; info lines measured to fit the circle. |
| 3–4 December 2026 | Code pass; info lines shared with TallBoy, each fitting the circle; the 32 shared presets, with Radium (green and cyan) the default and the original look kept as Radium Classic. |
| 8 December 2026 | The face builds itself when it opens (the launch animation). |
| 9–13 December 2026 | Battery colors on by default, B&W 24-hour cuts, the Bluetooth buzz switch, the ring hidden on Pebble Classic, the info circle grows in after the launch, and a pass to wake the watch only once a minute. |
| 21 December 2026 | Build 1: first build installed on a watch straight from the phone. |
| 22–25 December 2026 | Builds 2–13: settings kit 8, a 0.4 s info pop with smoother frames, a steadier launch, main plus extra on the middle lines, and a live preview of the face at the top of the settings page for all seven watches. |
| 28 December 2026 | Builds 14–18 (previews): the launch fills once and stops, every edge moving clockwise, after a 0.1 s beat on the empty dial; from build 17 staggered like Bar Graph's, unlit first and lit following with each fill 0.75 s overlapping 0.25 s: 1.75 s in all (was 3.25 s with two extra laps). |
| not yet | Radium 2's next store release (v2.4). |

Build-by-build detail is in [PROJECT_CONTEXT.md](../PROJECT_CONTEXT.md) (build table and version history) and [CHANGELOG.md](../CHANGELOG.md).
