# Radium 2 — Changelog

> Version numbers here are **public release** numbers. `main` can be ahead of the last release;
> everything after the latest published version is listed under "unreleased" until it ships.

---

## v2.4 (unreleased)

### Settings page: switches keep their size (2027-01-01; internal v2.37; build 31)
- **Every on/off switch on the settings page had stretched across its row**, with the knob left near the middle whether it was on or off: a row label's style (`flex:1`) outranked the switch's own. Found by rendering the pages in a real browser during the round 3 self test; fixed in settings kit 12, the copy all three faces ship.

### Settings page: a line under the name (2027-01-01; internal v2.36; build 30)
- **Every settings page now has a full-width line between the name and the preview**, the same 3 px line on all three faces, each in its own color and treatment (Sterling: "let's do the full width lines for all… keep them simple with the same size line for all and differentiate by color / treatment"). Here it is mint with the lume glow the 2 already has. It comes from settings kit 11, the copy all three faces ship.

### Self review before round 3 (2027-01-01; internal v2.35)
- **Settings page: Temperature and Distance have their own Units section**, after Info Lines, as on TallBoy's page (they sat at the foot of Info Lines). It hides with the info lines when the info display is off.
- **Tidier code, same face:** the launch notes in `main.c` now say what the intro does (the two intros, flat speed, the landed signal, the 20 fps pace) and leave the step-by-step history to this file; the always-zero `LAUNCH_T_HOLD` is gone. The preview build of `main.c` came out byte for byte the same, which shows nothing the watch draws changed. A variable that shadowed another in the info line fit has a name of its own (`pass_icon`).

### Preview: smaller package (2026-12-31; internal v2.34; preview, side branch until 2026-12-31)
- **The .pbw no longer carries `pebble-js-app.js.map`**, the source map the SDK writes next to the phone code. It only maps phone-side error traces back to source lines, and since the live settings preview it was about 360 KB, close to half the package; the package is now about 0.67 MB, was 1.1 MB. `wscript` drops it from the bundle (`leave_out_js_source_map`); the map is still written to `build/` for debugging. The watch code is unchanged, and the build installs and runs on the Classic and Time Round emulators (Pebble's 2016 firmware). One variable in the info line fit that shadowed a parameter of the same name (`extra`) is now `icon_w`; nothing it draws changes.

### Preview: 20 frames a second (2026-12-31; internal v2.33; preview, side branch until 2026-12-31)
- **The fill's frames come every 50 ms (20 a second), still drawing only what changed**, and a frame counts as late only when it is more than half a step late, so small hiccups no longer slow the pace partway through. Every hour still gets its own frame at 0.6 s a lap, and each frame has more than twice the time it needs. Sterling, of build 27 at 30 a second: "Sometimes it stutters or slips like it's buffering/loading/catching up… perhaps we need to cap the fps lower to 20 or 15?" On the Round 2 and Time 2 emulators every 50 ms step was drawn on time.

### Preview: 30 frames a second, drawing only what changed (2026-12-31; internal v2.32; preview, side branch until 2026-12-31)
- **Each fill frame of the launch draws only what changed since the frame before**: the ticks the unlit sweep newly reached, the newly lit ones and the moved tip, plus the ring, over the frame still on screen. About 15 to 30 ms a frame on the Round 2 emulator instead of 80 to 170, so the fill runs at the system's own 30 frames a second (it ran at about 7 on Sterling's Round 2, from his slow-motion video). Same timing as build 26. A frame after new settings, a changed time or a resized face, the info circle and the finished face still draw everything. Checked in the preview on all seven watches against whole-face frames: the same finished face, and the in-between frames the same on color watches (a few pixels at the moving tip on black-and-white ones). Sterling: "let's try to optimize the animation (and battery use) as much as possible while making the animations as smooth as possible. Exact methods and fps is up to you."

### Preview: quicker laps (2026-12-31; internal v2.31; preview, side branch until 2026-12-31)
- **Each fill now takes 0.6 s (was 0.8 s), still overlapping 0.2 s, at a flat speed**: fresh launch 1.4 s (unlit 0 to 0.6 s, lit 0.4 to 1.0 s, then the circle), coming back 1.0 s (lit 0 to 0.6 s, then the circle). Sterling: "Flat is the right call but feels a bit sluggish: can we try .6 sec for each lap, keeping the .2 sec overlap".

### Preview: flat speed (2026-12-31; internal v2.30; preview, side branch until 2026-12-31)
- **The launch's fills move at a flat speed** instead of easing out, on both the fresh-launch and the coming-back intros; timings unchanged (1.8 s and 1.2 s). Sterling, after side-by-side GIFs of flat, a softer curve and the current one: "Flat". The eased curve moved fastest at the start, so at the watch's 10 frames a second the first frame already showed two or three lit hours.

### Preview: one intro for a fresh launch, another for coming back (2026-12-31; internal v2.29; preview, side branch until 2026-12-31)
- **The launch reason picks the intro.** Picked in the watchface list or opened from the phone (no opening animation): the empty dial, then the unlit parts fill (0 to 0.8 s) and the lit parts follow (0.6 to 1.4 s), then the info circle grows in: 1.8 s from landing. Every other way in (back from the menu, Timeline or an app, a timeout; also start-up and a crash relaunch, which report the same reason): the unlit parts are whole in the first frame and ride in with the watch's opening animation, then only the lit parts fill (0 to 0.8 s), then the circle: 1.2 s. Sterling: "Full two cycle animation for fresh launches, lit only for menu resumes. And let's make each cycle .8 sec with .2 sec overlap on the 2 cycle one." Checked on the emulator: a return from the menu reported the system reason, an install the phone reason.
- The settings page's live preview plays the fresh launch.

### Preview: unlit pre-loaded, started on landing (2026-12-31; internal v2.28; preview to compare with v2.27)
- Same landed-signal start as v2.27, with `LAUNCH_PRELOAD_UNLIT 1`: the unlit ticks and tracks are whole in the first frame and ride in with the watch's opening animation; once it lands, the lit parts fill (0 to 0.75 s) and the info circle grows in: 1.15 s from landing.

### Preview: the launch starts when the face lands (2026-12-31; internal v2.27; preview, side branch until 2026-12-31)
- **No more guessed hold.** While the watch's own opening animation plays, it moves the face's first frame in and the face can't draw again until it lands, though its clock keeps running; so the launch used to show already partway through. Now the launch waits on its first frame until the watch says the face has landed (the focus signal), then runs. With no opening animation (picked from the watchface list, opened from the phone, start-up) that's right away. Unlit and lit staggered from black, 1.65 s after landing. On the emulator the signal came 0.15 to 0.2 s after a return from the menu.
- The settings page's live preview gets the same signal right away, like an opening with no animation.

### Preview: unlit parts ride in with the watch (2026-12-30; internal v2.26; preview, side branch until 2026-12-31; to compare with v2.25)
- **The unlit ticks and tracks are whole from the first frame**, so they slide in with the watch's own opening animation; the face holds still for 0.25 s while it lands, then only the lit hours, minutes and steps fill (0.25 to 1.0 s, battery or daylight draining from full), then the info circle grows in: 1.4 s in all. Sterling: "I'm still interested in seeing what it looks like if we pre-load all the unlit parts of the face so they slide in on load and then only draw in the lit parts after landing." `LAUNCH_PRELOAD_UNLIT` switches between the two.

### Preview: 0.25 s empty dial (2026-12-30; internal v2.25; preview, side branch until 2026-12-31)
- **0.25 s on the empty dial before the fill** (was 0.2 s), 1.9 s in all. Sterling, from slow-motion video: the face still appeared with three unlit hours in; "maybe another .05 sec of pre-hold?"

### Preview: a longer empty dial (2026-12-29; internal v2.24; preview, side branch until 2026-12-31)
- **0.2 s on the empty dial before the fill** (was 0.1 s), 1.85 s in all. Sterling, from slow-motion video on the watch: "Radium's first visible frame is about halfway through the unlit fill, so I think we need to add .1 sec to the pre-intro pause". The watch's own opening animation plays over the face's first frames for about 0.2 s.

### Preview: no stall before the info circle (2026-12-28; internal v2.23; preview, side branch until 2026-12-31)
- **The launch no longer seems to pause just before it lands.** Sterling, on his Round 2: "there's a slight pause and the l[a]st hour pops in with the info bubble... a slight stutter right at the transition of time fill to info circle". The fills' curve was so slow at its end that the face barely moved, and the last lit hour was counted down until the curve's very end, so it came in on the same frame as the info circle. Now the curve is a gentler ease-out (quadratic, was cubic), and the lit hours and minutes are rounded, so the last hour lands about 0.2 s before the circle starts. Same timings; Bar Graph uses the same curve.

### Preview: staggered launch, like Bar Graph's (2026-12-28; internal v2.22; preview, side branch until 2026-12-31)
- **The unlit ticks fill first and the lit parts follow**, as on Bar Graph. Sterling picked it from mockups of both faces both ways ("Both staggered"), then: staggered "def looks better and is maybe the proper realization of the extra motion we're were trying to do with the extra laps before. I think make each even longer and overlap less… maybe something like .75 sec each with .25 sec overlap?"
- After 0.1 s on the empty dial, the unlit ticks and steps track fill from 0.1 to 0.85 s; the lit hours, minutes and steps, and the battery or daylight draining to their level, from 0.6 to 1.35 s; then the info circle grows in over 0.4 s. **1.75 s in all**, all clockwise. Bar Graph's launch uses the same timing.

### Preview: shorter beat, longer fill, no slivers (2026-12-28; internal v2.21; preview, side branch until 2026-12-31)
- **0.1 s on the empty dial and 1.0 s of fill** (was 0.3 and 0.8), still 1.5 s with the 0.4 s pop. Sterling, from the wrist: "reduce empty time to .2 or .1 and give that time to the spin up".
- **Fixed: thin dark radial slivers on the empty dial** (Sterling: "when empty there are still some random dark radial slivers"). The ticks not yet reached were covered by 20-degree triangles, and a filled path leaves out pixels along an edge, so unlit ticks showed through at every seam, worst near the centre. One radial fill per half now covers them with no seams.

### Preview: a beat on the empty dial, battery drains again, all clockwise (2026-12-28; internal v2.20; preview, side branch until 2026-12-31)
- **The fill waits 0.3 s on the empty dial**, so the watch's own opening animation doesn't hide it (Sterling: "Add the 0.3 s hold"). 1.5 s in all: 0.3 s hold, 0.8 s fill, 0.4 s info pop.
- **Battery and daylight drain from full again**, as in build 13 (Sterling, of build 14: "The battery fills in the wrong direction now. That was not supposed to change"). Their unlit tracks stay whole under the drain; the steps track still sweeps out with the steps.
- **Rule (Sterling, 2026-12-28): "All movement should be clockwise."** Every moving edge in the launch now goes clockwise: the minutes from 12, the hours and steps from 6, and the battery, daylight and night edges as they drain.

### Preview: the launch fills once (2026-12-28; internal v2.19; preview, side branch until 2026-12-31)
- **The face fills once and stops, unlit parts included, as Bar Graph's does.** Sterling, after wearing it: "the initial fill reads well and then the fast lap spins after just kinda read as blinking… So maybe it should just fill once and stop… but much like bar graph, I think the unlit parts should fill the same way." The unlit ticks and ring tracks sweep round fast while the lit hours, minutes and ring grow to the time on the same curve, landing together after 0.8 s; then the info circle grows in over 0.4 s. **1.2 s in all, was 3.25 s** (Sterling asked for 1 to 1.5 s, the fill one to two times the pop).
- The curve is Bar Graph's cubic ease-out (fast first, landing gently), so the two faces open alike. Battery and daylight now fill from empty like steps (they drained from full). The two extra laps and their lone tips are gone, B&W tip colors included.
- **Fixed: Pebble Time and Time Round reset when the info circle first drew its lines** (emulator; builds 9 to 13). Drawing an info line went past the end of the app's small stack, a hard fault that restarts the watch. The line's text buffers (about 330 bytes) are now static instead of on the stack. The Round 2 and Time 2 have more stack and didn't fault.

### Preview: sample weather is clear (2026-12-25; internal v2.18; preview, side branch until 2026-12-31)
- The settings preview's sample weather is now clear ("72F, clear"), so the Weather line shows its long form where it fits and its short one where it doesn't, as on the watch; "partly cloudy" rarely fit, so Weather looked like Temperature (Sterling, on TallBoy's preview: "Can the live preview use the same truncation rules as the face?"). The shared SDK stand-in also logs the strings it draws, for tests.

### Live preview on the settings page (2026-12-24; internal v2.17; preview, side branch until 2026-12-31)
- **The settings page now shows the face at the top and redraws it as you change things**, as TallBoy's does (Sterling, on TallBoy's: "Wow, the live configurator is awesome!", then "we should roll out live config to all faces"). The preview is Radium's own `src/c/main.c` built as WebAssembly with a small stand-in for the SDK (`tools/preview/`, shared with TallBoy and Bar Graph), so it is the watch's own rings, overlay and text, with fixed sample data, labelled. It stays pinned at the top on black, with a button for 1:1 pixels or half size. All seven watches; each build is about 45 KB in the app (gzipped), and the page carries only its own watch's.
- **The info overlay shows in the preview whenever it is on** (Shake and 1 min show it at once, as a picture can't wait for a shake).
- `src/pkjs/message.js`: the settings-to-watch message (a copy of the settings object, whose keys are the watch's), shared by `index.js` and the preview. `config.js`: `save()` is split into `collect()` and `save()`.

### Main plus extra on the inner lines (2026-12-24; internal v2.16; preview, side branch until 2026-12-31)
- **Lines 2 and 3 (the inner, widest lines) now take an extra**, "+ if there's room": a second, related reading that joins the line's value, "12,345 · 112%", only when the pair fits the circle; when it doesn't, the line shows its own value alone. Shared with TallBoy through settings kit 10 (`EXTRA_PAIRS`: two-way pairs from related categories; Sterling: "It also allows us more combos without a huge picker").
- **Nine combos split into a value and an extra** and leave the line 2 and 3 pickers (kit `SPLIT`); a saved one moves over when the settings page opens (`migrateExtras` in index.js). Sunrise · sunset, Active · resting cal and Temp · UV · AQI stay single options. The watch still draws the old combo IDs, so nothing changes until the page is saved.
- **Watch:** `RadiumSettings.LineExtra[4]` (last in the struct, so older saves read back with no extras), message key `LineExtra` (a 4-byte array). `draw_info_line(..., extra, ...)` builds the extra's forms only when there is one and tries each pairing, the line's own value shortening first. An extra never shows as a bare number (it has no icon next to another value): steps read "12,345 steps" as an extra, and another bare form is skipped. On every watch, Classic included (its free heap drops 582 B to 5,326 B, the code for the pairing; Classic still has room).

### Intro laps at a steady pace (2026-12-24; internal v2.15; preview, side branch until 2026-12-31)
- **The laps now step evenly, at 10 frames a second where the watch can draw them that fast** (Sterling: "Try steady 10 fps", after the intro still looked "a bit jittery" on the wrist). Before, the launch asked for a frame every 33 ms, but each lap frame redraws every tick (about 50 to 160 ms in the emulators), so frames came whenever the last one finished and each showed the motion at that moment: uneven steps whenever the drawing time varied. Now each lap frame shows the motion at its own slot, 100 ms after the last, and the next frame is timed to the next slot.
- **A watch that can't keep 10 a second settles on a slower steady pace** (125, 150 ms...; up to 200) after three late frames in a row, ignoring the first half second while the face starts up. In the emulators the Time and Round 2 hold 10 a second; the Time 2 eases to about 7 late in the laps, when most ticks are lit.
- The info circle still grows in at the landing on real time, about 30 frames a second, as in v2.14.

### Smoother info circle (2026-12-23; internal v2.14; preview, side branch until 2026-12-31)
- **The info circle now draws every frame of its 0.4 s pop.** Sterling (wrist, 2026-12-23): the bubble "seems to just appear and then we see 1 frame as it sizes down from the over extension", and on the way out "just seems to show 1 frame". The cause: every frame redrew the whole face (60 minute ticks, the hour slots and the ring) under the circle, about 100 ms a frame on the Round 2 emulator, so a pop showed three or four frames. Now the first frame saves the face under the circle and later frames put it back and draw only the circle: 2 to 10 ms a frame, twelve or thirteen frames a pop on the Round 2 and Time 2 emulators, nine or ten on the Time. The same goes for the circle growing in at the end of the launch.
- **A pop's clock starts once its first frame is on screen**, so that slower first frame no longer eats the start of the animation.
- Timing and curves are unchanged (0.4 s; ease-out with a slight overshoot in, slow-fast-slow out). Not on the Classic, where it would cost about 600 bytes of memory; the clock change costs it about 260.

### Lighter launch frames on round watches (2026-12-22; internal v2.13)
- **Each tick is now drawn once per frame.** Lit ticks and hour slots used to be drawn on top of their unlit versions, so late in the hour a frame drew up to about 120 minute ticks instead of 60. That cost changed with the time shown, which fits what Sterling saw: "the radium intro was also a bit choppy, but that varies based on time". The face is pixel-for-pixel the same (checked on the Round 2 emulator at 18:33).

### Lighter info circle frames (2026-12-22; internal v2.12)
- **Each frame of the info circle growing in or shrinking away is much cheaper to draw.** The face under the circle used to be saved and put back one pixel at a time, with a distance test on every pixel: about 41,000 pixels twice a frame for the Large circle that the Round 2 uses by default. Now each row is copied in at most two pieces. Same pixels on screen (checked against the old code on 20,000 random cases). Sterling, on the wrist: the Radium animations on the Round 2 felt "a bit choppier".

### Slower info pop (2026-12-22; internal v2.11)
- **The info circle now grows in and shrinks away over 0.4 s** (was 0.35 s), on a shake and at the end of the launch. Sterling, from the wrist: "Radium info pop could be slower… maybe .4?" The launch now ends 3.25 s in.

### Permissions explained; rounded position for weather (2026-12-22; internal v2.10)
- **Store listing and README now say what each permission is for** (Health, Location, Internet). Sterling asked for "a user-friendly note as to what each is used for"; the Pebble phone app has no field for a note per permission (the SDK's manifest only takes a label for permissions a plugin defines), so the note lives in the listing and README.
- **Nothing dropped:** all three are used (health metrics on the watch; location and Internet only for Open-Meteo weather, UV, air quality and sun times). Internet was already limited to the two Open-Meteo hosts.
- **Open-Meteo now gets a rounded position** (two decimals, about 1 km) instead of the exact fix. Weather and sun times are unchanged at that scale.

### Time section moved lower in the settings (2026-12-22; internal v2.9)
- **The Time section (the one Leading zero switch) now sits just above Alerts**, near the bottom of the settings page, instead of first. Sterling: "I don't totally hate killing the leading zero, but I don't love it either: let's move it lower in the menu." Same setting and saved value; still shown only on 12-hour watches.

### Simpler leading zero control, tidier picker headings (2026-12-22; settings kit 9; internal v2.8)
- **Leading zero is now one switch** ("Leading zero", on by default: on shows 08:04, off shows 8:04) instead of two buttons labelled "08:04" and "8:04". Sterling: "The leading zero selector could be simpler/clearer". Same setting and saved value as before.
- **Info line picker headings are now "── ACTIVITY"**, with no rule after the name: the trailing rule ended at a different place for each group and wrapped onto its own line after "SUN & LIGHT" in the iPhone picker. Sterling liked the separators; this keeps them and stops the wrap.

### Settings page: presets four across, clearer color tree (2026-12-22; settings kit 8; internal v2.7)
- **Presets show four to a row** (two rows per group), so names like "Scarlet" and "Midnight" fit; eight across cut them short. Sterling, comparing the old and new pages on his phone: "color themes def should be a 4 column x 2 row grid".
- **The color tree combines the two earlier looks**, at his word: the +/- box is back on the left of each row that folds (it reads "−" when open) and an open group draws a thin line down its side, from the older page; the capital top-level rows on their own shade and the diagonal split swatches stay, from the newer one. The kit is shared, so Radium 2, TallBoy and Bar Graph 2 change together.

### Install from the phone (2026-12-21; build check, docs)
- **`wscript` now stops the build if the manifest has no `resources` block.** The Pebble app on iPhone refuses such a `.pbw` with "error side loading app" (Bar Graph hit it; an empty block fixed it). PROJECT_CONTEXT notes how to install a `.pbw` straight from the phone.

### Settings resent at every start, saved only when changed; round 2 fixes (2026-12-13; built 7/7, emulator only, JS tests pass; launches cleanly on gabbro, basalt and aplite)
- **The phone now sends the saved settings each time the face starts**, as TallBoy and Bar Graph do, and the watch writes a settings blob only when its bytes really changed. A watch whose settings an update reset gets them back on its own, and an unchanged start costs no flash write (open item 7: Arlo, Lumen and Claude Duet all picked this). The old pending flag is gone, and with it a race where an older send's success cleared the flag for a newer Save that had failed (RAD-LUM2-01, RAD-CDU-04).
- **Fewer flash writes.** The sun times are written only when they change (about once a day, was every 30 minutes; RAD-LUM2-02, AR2-RAD-02). The weather cache is written when the reading changes or its stored stamp is over two hours old, about a dozen writes a day instead of one per delivery; after a relaunch it ages out from that stamp, and the phone sends a fresh reading on every start anyway.
- **A larger info circle mid-pop no longer overruns its buffer.** The iris buffer now remembers the radius it was made for and is made again for a larger one, and a new overlay size stops a running pop (AR2-RAD-01). A resent, unchanged display mode or size no longer touches the circle, so the start's resend can't cut the launch's info circle short.
- **The solar ring stays whole when tomorrow's sunrise is missing.** A new sunrise and sunset that arrive without tomorrow's sunrise no longer leave an older one before the new sunset, which flipped the ring to its low-battery look (RAD-LUM2-06); tomorrow's sunrise is then taken as today's plus a day.
- **Typical steps are right on the days the clocks change, and read once a day.** The "typical full day" average now ends at the real next midnight, so the 23- and 25-hour days no longer count an hour too few or too many (RAD-CDU-03). It is an average of past weeks and holds all day, so it is read once a day instead of every minute, two fewer health queries a minute (RAD-LUM2-03).
- **A start no longer refetches the weather when the last refresh is recent.** Each start (back from the timeline, the menu or an app, after a settings save) ran a location fix and both requests. Now a start within 30 minutes of the last refresh resends that refresh from the phone's memory, so UV and AQI come back at once without a fetch, and the next refresh comes 30 minutes after the last one (RAD-LUM2-03, RAD-CDU-02). A resent reading can look up to 30 minutes newer than it is, well inside the three-hour limit.
- **An old last-known position is no longer used.** When the phone can't get a fix it falls back on its last one only if that is under three hours old, so weather from before a trip no longer arrives as if current (as TallBoy's TB-LUM2-02). A position saved before this update has no time and is not used.
- **A first Save no longer flips the distance unit.** Until distance has been saved, the settings page only guesses it from the phone's language, which can differ from the watch's own locale-based default; an untouched guess is now left out of the save, so the watch keeps its own (AR2-RAD-06).
- **Docs:** 44 message keys (was 41 in three places), the two 2026-12-10 combo field IDs in the never-renumber table, and the battery ring colors on by default since 2026-12-09 (AR2-RAD-03, AR2-RAD-04, AR2-RAD-05).

### The info circle follows the last lap, and the Classic's ring shows sun times when on (2026-12-12; built 7/7, emulator only)
- **The info circle grows in the moment the launch's last lap lands**, with no pause, at Sterling's word: Radium "should load the [info] right after last lap is completed". It waited 0.9 s before; the launch now takes 3.2 s. When the display mode hides the info at launch, the face simply stays in art mode. `LAUNCH_T_HOLD` is gone.
- **The Classic (aplite) keeps the outer ring hidden by default, and turned on it opens in Sunrise & Sunset mode** (Sterling: "Default to the sunrise/sunset mode", then "maybe just hide ring by default for classic too"). Its other ring mode was already called just "Battery" on the settings page; the steps half stays unlit there. Until the phone has sent sun times, the ring shows battery. Saved settings keep their ring choice.
- **Weather and air quality credit** in the store listing and README: "Weather, UV and air quality data from Open-Meteo. Air quality data is CAMS ENSEMBLE (Copernicus Atmosphere Monitoring Service) via Open-Meteo." (Sterling: "Go ahead n add the credit".)

### The info circle grows in and shrinks away (2026-12-12; built 7/7, emulator only)
- **A shake no longer pops the info circle on or off in one frame.** It grows in through the iris, as it does at the end of the launch, and shrinks away through the iris at the same pace. Sterling: "The radium info appear could be a smidge slower too, and disappear the same". Both now take 350 ms (`OVERLAY_T_POP`; the launch's grow was 250 ms), so the launch is 4.1 s in all. The 1-minute mode grows in on a shake and shrinks away when its minute is up. A second shake during a pop is ignored; a settings change shows or hides the circle at once. Where the heap can't spare the iris buffer (aplite at times), the circle shows whole once it has grown and vanishes as its shrink starts.

### AGENTS.md for coding agents (2026-12-12; docs only)
- New `AGENTS.md`: a short entry point for AI coding agents, following the open AGENTS.md convention. It points to `PROJECT_CONTEXT.md`, the build and test commands and the store listings, and states the working rules. No code change.

### Launch laps on black and white watches (2026-12-11; built, emulator only)
- **The two extra laps now show on aplite, diorite and flint.** They always ran, but the lone tip that shows them was drawn on color screens only, so the B&W dial filled and then sat still until it landed. Sterling asked for "a tip like the others but force it to be same color as the rest of the lit bars": B&W now has tips in the lit color, so the finished face is unchanged, and during the laps the lone tip runs as a dark gray gap where it crosses lit ticks (white on white wouldn't show) and as white over unlit ones.

### The 12-hour choice hides on 24-hour watches (2026-12-11; built 7/7, emulator and page script checked)
- **The Time section ("08:04" or "8:04") leaves the settings page when the watch is set to 24-hour**, where it does nothing, at Sterling's word: "Hide it". The phone can't see the watch's clock setting, so the watch reports it once per launch, after the first message from the phone (new message key `Clock24h`); on `ready` the phone sends a bare `Clock24h` when it has no settings to send, so the report comes even with no weather. The phone keeps the last report; until there is one, the page shows the choice as before. A hidden choice keeps its saved value.

### Buzz on Bluetooth loss is a switch (2026-12-10; built 7/7, emulator only)
- **A new Alerts section with one switch, "Buzz on Bluetooth loss"**, on by default, at Sterling's word: "Let's give them all the same double buzz on BT loss. (Maybe that should be an option?)" Radium already double-buzzed; TallBoy and Bar Graph now do too, with the same switch in the same place. Still skipped during Quiet Time. New message key `BtBuzz`; stored as `NoBtBuzz` at the end of the info blob, so saved settings read as buzz on. The buzz itself can't be felt in the emulator: check it on the wrist.

### Shake is the default again (2026-12-10; built 7/7, emulator only)
- **The overlay defaults to Shake, not 1 min**, at Sterling's word: "the latter reads as a bug if you don't know what's up". The face opens with the info overlay on after the launch, and a shake hides or shows it. 1 min stays an option. Saved settings carry over, so only new installs (or a reset) see the change.

### Lost-phone mark dropped, "Day/night left" (2026-12-10; built 7/7, emulator only)
- **No standalone lost-phone mark any more**, at Sterling's word: "Drop from all. Looks ugly floating alone and BT disconnects a lot in my experience. Folks can add an info line or keep wondering". A lost phone shows only on a Bluetooth or Battery · Bluetooth line someone picks (aplite's default lines include one). Gone: the rune that took a spare info line, and the disc at rest (it had moved from the center to the overlay's bottom earlier the same day). The double vibration on disconnect stays.
- **"Light left" is now "Day/night left"** in the info line pickers (and "UV · day/night left"), at Sterling's word: after sunset the line counts the time to sunrise, so the old name only told half of it. Settings kit 7; the line itself draws as before.

### Info line pickers have section headings (2026-12-10; page script tested)
- Settings kit 6, at Sterling's request: each group in an info line picker starts with a greyed, unselectable line such as "── ACTIVITY ──", instead of an `<optgroup>`, whose labels the Pebble app's picker doesn't draw on every phone.

### Two new combos and a pace icon (2026-12-10; built 7/7, emulator only)
- **New combos, at Sterling's word ("include appropriate combos that will fit"):** "Day & date · temp" (`WED SEP 30 · 72F`) and "Steps · pace" (`12,345 · 112%`), offered on the inner lines like the other combos (IDs 34 and 35, shared with TallBoy). Each falls back to its first value alone where the line is too narrow, or when there is no fresh temperature or no pace yet.
- **Pace has its own icon**, a small gauge, instead of borrowing the steps footprints (Sterling was "open to a new pace icon"). The combos keep the icon of their first value.

### Settings that don't apply are hidden (2026-12-09; page script tested in jsdom)
- **The settings page hides what can't show**, at Sterling's word: "options that are not relevant for a particular face should be hidden". With the info overlay Off, the overlay size and the Info Lines section hide. With the ring off, the ring options hide; with the sun ring, the step-ring options (pace, battery) and the Health section hide. Hidden settings keep their values and are still saved, so turning a feature back on restores them.

### Four info lines by default (2026-12-09; built 7/7, emulator only)
- **All four info lines are on by default**, set to Sterling's everyday layout: temperature, day and date, a typical day's steps by now, and today's steps below it (on aplite, which has no step counter, battery and the Bluetooth rune). Until now only day and date showed. Saved settings carry over, so only new installs (or a reset) see the change.

### Battery level colors on by default (2026-12-09; built 7/7)
- **Battery level colors are on by default** on color watches, at Sterling's word, like the pace options (color steps by pace, pace marker), which already were. Saved settings carry over, so only new installs (or a reset) see the change; anyone can still turn it off.

### Fire & Ice preset (2026-12-09; built 7/7, page script tested)
- **Fire & Ice replaces Prism** as the last preset in the Special row, at Sterling's request: orange hours and amber battery against cyan minutes and blue steps, white time, no purple. Prism was already red against cyan, so the two were merged into one. A preset only fills in colors, so anyone using Prism keeps their colors.

### Settings page keyboard use, kit 4 (2026-12-09; page script parsed, not browser-tested)
- **Every color control works from a keyboard:** presets, row swatches, fold rows and the 64 palette cells are now focusable buttons with labels. Enter or Space picks, Escape closes the picker, and focus goes back to the swatch that opened it. Fold rows report open or closed (BG2-LUM-02, C11).

### Cleanups (2026-12-09; built 7/7, emulator only)
- **Settings conversion runs at most once:** on the first launch after v2.4, the marker that says the old info-line fields were converted is now written before the converted settings. A crash between the two writes could otherwise convert them twice (RAD-CD-09).
- **Steps in the millions** get both commas (`1,234,567`), not one (ARLO-RAD-10).

### Docs pass, settings kit v3 (2026-12-09)
- **Docs brought current:** a known-issues list in `PROJECT_CONTEXT.md` with superseded notes marked, 41 message keys everywhere, the health-poll snippet, ring fill directions (battery fills counter-clockwise, steps clockwise; the drawing was always right), the 1 min default in README and design notes, Mathew Reiss's name spelled one way, heart-rate models named, one name (Sunrise & Sunset) for the sun ring, and the v2.4 draft notes in `STORE_LISTING.md`.
- **Settings page:** the note under Show now says what Shake and 1 min each do, and that 1 min also shows the info for a minute when the face opens.
- **Settings kit v3** (shared with TallBoy, Bar Graph 2 and Monogram): a platform the page doesn't recognize is no longer offered heart rate; it is still offered color and Health. diorite stays a heart-rate platform on purpose, since the phone can't tell a Pebble 2 HR from a Pebble 2 SE.

Not yet released. Sterling has looked at the overlay and ring on a Pebble Round 2 (2026-10-16 / 17); nothing else is device-tested yet.

### Current time after a notification (2026-12-09; built 7/7, emulator only)
- **A notification that stays up across a minute no longer brings the old time back with it.** Since 2026-12-06 the face holds its last finished frame while a notification is up, so the dismiss animation shows a whole face instead of a half-drawn one (RAD-CD-18). When the minute changed meanwhile, that frame showed the old time, which stepped to now as the animation ended. Now a minute that ticks during the hold repaints just the info circle (its disc, the time and the info lines) as focus comes back, quick enough that the animation slides in the current time. The ticks and the ring outside the circle can lag one minute until the animation ends; with the circle hidden the face waits for the full redraw as before.
- Checked: gabbro emulator, notification up from 07:59:50 to past 08:00: 08:00 slides in whole. Basalt's fold animation doesn't show the face, and it ends on 08:00. Not yet on a watch.

### Black and white 24h: split hour slots (2026-12-09; built 7/7, emulator only)
- On aplite, diorite and flint in 24h mode, each two-hour slot is now cut in two like on color watches: an unlit slot shows two thin halves, a lit slot two solid bars with background between them. Before, unlit slots were whole gray wedges and the lit halves sat on top of them. Minutes stay a solid filling bar. Sterling compared both at 06:30, 18:30 and 22:37 and kept the split. (RAD-CD-03.)

### Unsent settings retry, honest "--" for missing health (2026-12-09; built 7/7, emulator only)
- **Settings saved while the watch is out of reach now arrive later.** The phone marks them pending and sends them again when the face next opens or on its 30-minute refresh, until the watch accepts them. Same idea TallBoy and Bar Graph already use. (Fixes RAD-LUM-01.)
- **Missing health data shows "--", not a false zero.** When steps, distance or calories aren't available (no Health permission, no data yet), those lines read "--" instead of 0, 0.0mi or 0cal. Total and split calories hide rather than show half a sum, and the steps ring stays empty. Heart rate with calories still shows the bpm alone. (Fixes RAD-LUM-04.)
- Checked: phone tests cover pending, resend and clear; basalt emulator with all health forced missing shows four "--" lines. Not yet on a watch.

### Launch animation (2026-12-08; built 7/7, emulator only)
Designed with Sterling on emulator previews.
- **The face builds itself when it opens:** the hour slots, minute ticks and outer ring start unlit and fill clockwise on one slow, fast, slow curve. The hour and minute tips run two extra laps past their fill, and everything lands together 2.85 s in.
- **The ring follows the same curve:** battery and daylight drain from full to their level, steps fill from empty, and the pace notch rolls in from the start of the steps arc. Colors stay at their real values throughout.
- **The info circle grows in** from the centre after a short pause (about 4 s after opening), if the display mode shows it at launch. In "1 min" mode the minute counts from then.
- Shakes are ignored during the launch. The grow-in borrows a little memory while it runs and simply pops in whole if the watch can't spare it.

### Design calls (2026-12-07; built 7/7, emulator only)
- **Battery level colors** recolor only the lit part of the battery ring; the unfilled track keeps the theme's color.
- **Pace after midnight:** hidden until today's steps or typical-by-now reaches 300; until typical reaches 300, 300 is the yardstick, so an early walk shows its color at once. No change once typical passes 300. Same rule as TallBoy.
- **Sun times follow the watch's 12/24h setting** (18:23 in 24h mode). Before, always 12-hour.
- **Weather ages out after 3 hours** like UV and AQI ("--"), and the last reading survives a relaunch.
- **Lost phone always shows:** the Bluetooth rune takes a spare info line, and with the overlay hidden it sits in a small disc at the centre.
- **Phone side:** a failed location fix falls back to the last position that worked.
- **Settings:** the aplite ring choice reads "Battery"; the black & white theme is two radios (White on black / Black on white) like the siblings; lighter helper text.
- Checked in the emulator on all seven platforms (24h and 12h sun times, weather across a relaunch and after 4 hours, the rune on line 4 and at rest, battery colors at 40%). Not yet on a watch.

### Notification dismiss: no more half-drawn face (2026-12-06; built 7/7, emulator only)
Sterling's report: after dismissing a notification the face flashed up half-drawn (ticks reaching the centre, no ring, no time), and didn't look like the current time.
- **Cause (PebbleOS, not Radium's maths):** before the dismiss animation starts, the system asks the face to redraw while its window is still marked hidden, so nothing is drawn. Moments later, as focus returns, the system redraws the face while the animation is copying it to the screen, and Radium's long draw (about 150 radial fills) shows part way through.
- **Fix:** from losing focus until focus is fully back, the face keeps its last finished frame and draws nothing; the window background is now clear so the system doesn't wipe that frame either, and `draw_layer` paints the whole background itself. When the animation is done, one full redraw brings the face up to date in a single frame. A 1.5 s safety timer ends the hold if the focus event never comes.
- **What you see now:** a whole face slides in. If the time didn't change while the notification was up, nothing changes after. If it did, the face slides in as it was when the notification arrived and steps to the current time in one frame as the animation ends.

### Option: 8:04 or 08:04 (2026-12-06; built 7/7, emulator only)
Sterling's call after the review: the leading zero stays the default, and dropping it is an option.
- **Settings → Time → 12-hour time:** "08:04" (default) or "8:04". With "8:04" a one-digit hour loses its zero and the time recenters in the overlay (it was always drawn centered). 24-hour time always shows two digits.
- Watch: the choice rides in the info blob (`INFO_KEY`) as an appended `NoLeadZero` byte, so `RadiumSettings` keeps its layout and settings saved before this read it as off. New message key `LeadingZero` (1 keeps the zero, 0 drops it); the watch reformats the time as soon as it arrives.

### Review fixes, batch 1 (2026-12-06; tested in `tests/pkjs.test.js`, built 7/7, emulator only)
From the 2026-12-05 peer review. No version bump; behavior changes only where something was wrong.
- **Weather words:** showers (WMO 80-82) read "rainy", snow showers (85-86) "snowy", thunderstorms (95-99) "stormy" and overcast (3) "cloudy".
- **Sunrise and sunset in the right zone:** the forecast is asked for with `timeformat=unixtime`, so a phone set to another zone (travel, VPN) no longer shifts the times.
- **No false night:** the solar ring and "til sunrise" need a coherent set (today's sunrise, then sunset, then tomorrow's sunrise). A tomorrow-only sunrise used to pass the check and show night at noon; the phone now sends only a coherent set, the watch checks it again, and saves whenever any solar value arrives.
- **Fetches can't hang:** the forecast and air quality run side by side through one `getJSON` helper with a 15 s timeout, an error handler and a status check, and go to the watch in one message once both have finished. A send error of any shape is logged without throwing.
- **Pace settings kept:** the aplite and black & white settings pages no longer send 0 for the pace switches they don't draw, which turned them off on every Save.
- **Quiet Time:** no disconnect buzz while Quiet Time is on.
- **Fewer flash writes:** settings are saved only when a settings key arrives, not on every weather message.

### Weather fetch: bad replies no longer show as 0° (2026-12-04; tested in `tests/pkjs.test.js`)
- **A failed or partial forecast reply is skipped, not sent.** `index.js` used to send whatever the weather reply held, so a missing temperature (`null`) reached the watch as **0°**, and an error page (HTTP 429 or 500) could be parsed as data. Now `getJSON` treats a non-2xx reply or a reply that isn't a JSON object as a failure, and each value goes to the watch only when it is a real number: temperature and weather code together, UV when 0 or more, sunrise and sunset only as a pair, tomorrow's sunrise on its own. If nothing usable came back, no message is sent and the watch keeps its last good values.
- The forecast and the air-quality fetches stay independent: one failing doesn't drop the other.

### Colors: 32 presets and a new default (2026-12-04; built 7/7, emulator only)
- **Shared by every face:** the 32 presets and their rules moved from `config.js` into the settings kit (kit version 2, `THEMES`), so TallBoy, Bar Graph 2 and Monogram offer the same set, each mapped onto its own colors. Radium's page is unchanged (the built page is byte-identical).
- **The default is now Radium** (it was called Radium+): green hours and battery, cyan minutes and steps, each over a dark shade of its own color, white tips like the time, mint inner info lines and pale cyan outer ones. The old all-green default is the **Classic** preset, with its mint tips. Saved settings are unchanged; a fresh install shows the new default, and the Radium preset applies it.
- **32 presets in four rows of 8** (Dark, Light, Color, Special), down from 40 in five. Each row runs in spectrum order (red, orange, yellow, green, blue, purple, then a neutral):
  - Dark: Scarlet, Ember, Volt, Classic, Radium, Cobalt, Violet, Slate
  - Light: Ruby, Amber (new), Sepia, Jade, Sapphire, Lavender, Rose, Paper
  - Color: Crimson, Flame, Solar, Forest, Teal, Sky, Midnight, Plum
  - Special: Inferno, Rainbow, GoldEye, Poison, Aurora, Ocean, Neon, Prism
  - Cut: Mint, Dusk, Venom, Reactor, Blossom, Jungle, Ultraviolet, Ash, Boreal, Cosmos, Triadic.
- **One set of rules** (written with the presets in the shared settings kit (`src/pkjs/settings_kit.js`, `THEMES`)): the time is white on dark faces and black on light ones; tips (the current hour and minute) take the time color; unlit is a shade of the lit color, at least 3:1 contrast from lit wherever the 64-color palette allows, for e-paper; info lines are a tint of the theme color, at most two colors (inner pair, outer pair); hours and minutes may sit one step apart in hue, like Radium's green to cyan.
- Two presets stay below 3:1 lit vs unlit: Scarlet's minutes (the 2015 design, dark red on darker red) and Lavender. Their white or black tips mark the edge.
- Checked: all 32 presets drawn on the Pebble Round 2 emulator, the default on all seven. Black & white watches are unchanged (text pure black or white).

### Sibling settings page and "1 min" default (2026-12-04; built 7/7, emulator only)
- **The settings page is built on `src/pkjs/settings_kit.js`**, a kit shared with TallBoy (Bar Graph 2 and Monogram to follow), so the faces' pages have the same sections in the same order, the same controls and the same info-line picker, each in its own theme. Radium's theme echoes an old radium dial: dark face, pale green lume, glowing title.
- Sections: Info Display (Show, overlay size), Info Lines (four lines, units), Presets and Colors (or Display on black & white watches), Outer Ring, Health. The color picker works as before; the presets changed (next section).
- **Show** reads On / Off / Shake / 1 min, the same words and order as TallBoy, with a one-line note on what each does.
- **"1 min" is the default** (`OVERLAY_AUTO`): the full starburst at rest, the time and info lines for a minute after a shake. Shake was the default before. Saved settings are unchanged.
- **Chalk (Pebble Time Round) can pick the overlay size**: Small (still the default) or Medium, the two sizes the watch draws there. Before, the page offered sizes only on emery and gabbro, so chalk always saved Small.
- Checked: the new page returns the same settings as the old one for 96 saved-settings and platform cases; the one difference is the intended new default when nothing was saved.

### Info lines shared with TallBoy (2026-12-04; built 7/7, emulator only)
- **One option list for Radium and TallBoy** (TallBoy v3.71): same names, same IDs, same groups in the picker (Time & date, Activity, Body, Weather & air, Sun & light, Combos, Device). New on Radium: Weather (`72F, partly cloudy`), Typical day, Total calories, and the combos Sunrise · sunset, Steps · distance, Steps · typical, Typical · pace, Calories · heart, Active · resting cal, Temp · UV, Temp · UV · AQI, UV · light left and Battery · Bluetooth. Combos are offered on the two inner lines.
- **Every line fits**: each option has up to four forms, longest first; the watch draws the first that fits the overlay circle at that line (with its icon, then without, then the shortest). Day and Day & date are now offered on the outer lines too (`WED`, `WED 30`). A line whose first form fits draws exactly as before.
- **Units**: "Temp (F)" and "Temp (C)" are now one Temperature option plus a °F / °C setting, and distance has a miles / km setting (before, the watch chose from its language; that is still the default).
- **The picker leaves out what the watch can't show** (health options on aplite, heart rate except on Pebble Time 2 and Pebble 2 HR); a saved choice that is left out stays selected and is marked.
- Light left shows a moon at night (time to sunrise).
- **Settings carry over**: the option IDs were renumbered; saved settings are converted once on the watch (`prv_load_info`) and on the phone (`migrateInfoLines`), so every line shows what it showed before.
- Aplite uses 168 bytes less RAM than before (the per-field text buffers are gone; text is written at draw time).
- Checked in the emulator: worst-case text for every option on every line, all overlay sizes, all 7 platforms (420 lines in 120 screens); none runs past its line. Health options on aplite draw "--", as missing data always has.

### License (2026-12-03)
- Added `LICENSE`: the code is GPL-3.0-or-later. Images and written material are CC BY-SA 4.0. Details in the README's "License" section. This replaces the README's earlier one-word "MIT" line, which had no license file behind it.

### Fixes after the portfolio review (2026-12-03)
- **Settings page:** damaged saved settings on the phone no longer stop the settings page from opening, and an odd reply from the page is ignored instead of throwing (`81071fc`). Test: `node tests/pkjs.test.js`.
- **Docs:** comments, README and PROJECT_CONTEXT now say minutes fill the right half and hours the left half, as the face draws them (`b60adf2`); PROJECT_CONTEXT ring constants corrected to the per-platform values; build status updated.
- Built for all seven platforms with SDK 4.47.3.

### Code pass (2026-12-03; no behavior change; built 7/7 later the same day)
- Comments: file headers for `main.c`, `index.js` and `config.js`; the tick angle rhythm, ring paths and overlay metrics are explained; stale comments fixed (Large radius 90, 16 px icons on Medium/Large, Large nudges tuned on device).
- Cleanup: removed a rect-only `tick_thick` assignment that nothing read.
- No bug fixes; the risks found are listed in `PROJECT_CONTEXT.md` ("Current state and next steps").

### November 2026 additions (unreleased; internal label "v2.6" in `main.c`)
- **Per-platform geometry** (2026-11-04): ring thickness, gap, pace-marker width and overlay radii are defined explicitly per platform. Emery ring 6 / gap 4 and marker 5 px wide; chalk and the 144x168 watches ring 4 / gap 3; gabbro unchanged at 8 / 6. The pace notch is ring + half the gap long. Emery ring 8 / gap 6 was tried the same day and rejected (the Large circle would clip the side ticks). Chalk and 144x168 values are not yet device-tested.
- **144x168 watches (aplite, basalt, diorite, flint) offer the Small overlay only** (2026-11-04): Medium's 141 px circle is too big for a 144 px screen. A saved Medium value now draws as Small there.
- **Fit-or-shrink info lines** (2026-11-08): the long day name, day+date, typical steps and 12-hour sunrise/sunset lines switch to a shorter form (`WED`, `MON 01`, `typ 4.2k` / `typ 12k`, `10:00a`) only when the normal text would not fit the overlay circle at that line. Everything that fits today looks the same. Debug tooling used to measure text widths (`DEBUG_FIELDS`, `DEBUG_MEASURE`, `DEBUG_ALIGN`) was added and left switched off.
- **Build**: `wscript` and manifest `usesPermissions` updated for current SDKs (2026-12-03).
- Details, measurements and plan: `docs/info-line-audit.md`, `docs/info-line-curation-plan.md`.

### Three overlay sizes (emery and gabbro)
- New **Large** overlay: LECO_60 time (the biggest system font, SDK 4.9.148+, emery/gabbro only), same info lines and icons as Medium, circle radius `OVERLAY_LARGE_R` (one value on every platform; history: 84 emery / 100 gabbro, trimmed to 80 / 94, standardized to 80 on 2026-10-14, then 86, 91, 85 and finally **90** on 2026-10-16/17 — see the final state below)
- The settings page now has a Small / Medium / Large selector instead of a single "Large overlay" toggle
- Existing settings are unaffected: the stored value `1` used to mean "Large" and now means **Medium** with exactly the same look; Medium is still the default on emery/gabbro
- Large geometry (line spacing and nudges) is an estimate scaled from Medium. After the first device look the two lines below the time were moved down 4px (`bot1_nudge` -11 → -7, `bot2_nudge` -10 → -6) because the first line above the time sat farther from it than the first line below; the 4px is a guess, so adjust both nudges together if the gaps still differ. Line spacing (`line_gap`) was deliberately not widened: the outer lines already sit near the circle edge
- On other platforms Large is treated as Medium (the font does not exist there)

### New info-line fields

*The field numbers below are the original ones. The 2026-12-04 renumbering (shared with TallBoy) moved them: UV 22, AQI 29, Pace 9, Typical 8, Light Left 23, Sleep 28; the old numbers now mean other options. Saved lines are converted once on load. See the `FIELD_*` list under "Critical Constants / Message Keys" in `PROJECT_CONTEXT.md`.*

- **UV Index** (`FIELD_UV` 15) — "UV 5", sun icon. From the Open-Meteo forecast request (`current=uv_index`)
- **Air Quality** (`FIELD_AQI` 16) — "AQI 42", new haze icon. US AQI (0–500) from the Open-Meteo air-quality API (`current=us_aqi`)
- **Step Pace %** (`FIELD_PACE` 17) — steps so far vs. a typical day, e.g. "112%"
- **Typical Steps** (`FIELD_TYPICAL` 18) — typical steps by now, e.g. "typ 4,200"
- **Light Left** (`FIELD_LIGHT_LEFT` 19) — daylight remaining by day, time until sunrise by night
- **Sleep** (`FIELD_SLEEP` 20) — "Zz 7h05m", sleep since 6pm yesterday
- UV and AQI read `--` after 3 hours without a phone update; pace, typical steps and sleep read `--` when there is no usable health history

### Pace on the outer ring
- **Color steps by pace** (option, color platforms): the lit steps arc takes a pace color; fill length is still steps ÷ goal. Brightest hue per step of the spectrum: ≤30% red, ≤60% orange, ≤90% yellow, ≤200% green, ≤400% blue, ≤700% violet, beyond magenta
- **Pace marker on ring** (option): a notch where a typical day would have put you (typical-so-far ÷ goal)
- "Typical" = same-weekday average over up to 4 weeks (Pebble Health, weekly scope). Pace is hidden when typical-so-far is under 300 steps (too noisy early in the day)
- Both options **default on** (Sterling's decision, 2026-10-13); Steps & Battery ring mode only; stored in their own persist key (`PACE_KEY=10`) so `RadiumSettings` and existing saved settings are untouched
- The settings page shows both toggles checked by default, matching the watch

### Overlay alignment pass (2026-10-14; labeled "v2.5" in `main.c`, still unreleased)
- **Icons match TallBoy's**: same pixel art and the same icon-to-text relation — small tier 12px icon / 3px gap / Gothic 18 Bold / 20px box / icon top +4; large tier 16px icon / 4px gap / Gothic 24 Bold / 28px box / icon top +9. Replaces the 11px/14px icons. The BT disconnected rune is centered and the "!" dot is gone
- **Circles standardized** to 60 / 70 / 80 on every platform (Small was 58; gabbro Large was 94 → now 80)
- **Bold Lecos** (superseded 2026-10-16): Small `LECO_36_BOLD`, Large `LECO_60_BOLD_NUMBERS_AM_PM`. Sterling found the bold Large too heavy on device and it went back to the regular cut; see the final state below. No Leco 42 bold exists in the system fonts; an overstrike workaround was tried and removed
- Next Gothic Bold above 24 is `GOTHIC_28_BOLD` (not used)

### Ring gap, marker color, battery colors (2026-10-14)
- **Gabbro ring gap doubled** (superseded 2026-10-17, see below): the bg-colored gap between the outer ring and the tick radials went 2px → 4px on gabbro (`RING_GAP`) with a 6px ring (radius 124–130, ticks ending at 120). Other platforms stay at 2px; emery can follow if wanted
- **Pace marker color** (color platforms): its own color row on the settings page, shown next to the marker toggle. Every preset sets it to its time text color (`tt`, usually white). Until the settings page sends one, the marker simply follows the time color, so existing users see no change
- **Battery level colors** (option, color platforms, default **off**): ≤20% red, ≤50% yellow, above that green. Colors the **battery ring only** (Steps & Battery mode; solar mode's right side stays "day"); info line colors are untouched. On light backgrounds it switches to darker lit colors (dark red / amber / jade) and forces the unfilled track to a pale tint of the same hue; on dark backgrounds the track becomes a dark shade. Hidden on B&W platforms
- Both stored by extending the `PACE_KEY` blob (appended fields; an old 2-byte blob loads with defaults). New message keys `PaceMarkerColor`, `BattColorOverride`

### Final state after device review (2026-10-16 / 2026-10-17, Sterling)
- **Fonts**: Medium `LECO_42` regular, Large `LECO_60_NUMBERS_AM_PM` **regular** (the bold Large was too heavy and was reverted 2026-10-16), Small keeps `LECO_36_BOLD` because no regular 36 exists. TODO 2b is resolved for Large
- **Large circle radius 90** (diameter 180). Path: 80 → 86 ("+6px", which I read as +6 radius) → 91 → 85 (+10 diameter from 80, which looked identical on device) → **90**. `OVERLAY_*_R` are radii; the three circles are now 60 / 70 / 90 (diameters 120 / 140 / 180). It is one constant for all platforms, so emery's Large is also 90 and reaches the tick zone there (emery still defaults to Medium)
- **Large top info lines** moved 4px toward the time (both nudges +4; they are now `top1_nudge` 4, `top2_nudge` 1) because they sat farther from the digits than the bottom lines did
- **Gabbro ring 8px, gap 6px** (was 6 / 4): ring radius 122–130, ticks end at 116. Other platforms stay at ring 6 / gap 2. Constants `RING_THICK` and `RING_GAP` are per-platform
- **Pace marker notch** reaches ring + 3 on gabbro (11px in from the edge, halfway across the 6px gap) via `MARKER_EXTRA`; other platforms keep 2px because their gap is only 2px
- **Gabbro defaults to the Large overlay** (emery stays on Medium). A saved `OverlaySize` still wins, so an existing install keeps its choice until Large is picked once in the settings page
- **Pace marker color** now lives under Colors → Lit → Outer Ring in the settings page (it was a separate row beside the marker toggle)
- Commits: `783ce91`, `23ab04e`, `82dbb7d`, `615b57d`, `2005812`, `b677182`, `d3ae670`. Still uncompiled and not device-tested beyond the visual checks above

### Data fetch
- One location lookup, then forecast then air-quality, then a **single** AppMessage to the watch (was: separate fetch + message per data source). A failure in one request no longer blocks the other
- New message keys appended: `UvIndex`, `AqiIndex`, `PaceColor`, `PaceMarker`, `PaceMarkerColor`, `BattColorOverride` (39 total then; 41 since `TempUnit` and `DistUnit` on 2026-12-04)

### Bug fixes
- Large-overlay option now actually appears on gabbro (Pebble Round 2): `index.js` never passed `'gabbro'` to the config page. (The v2.3.1 entry below claimed this was fixed; only emery was.) Saves made while the option was hidden stored "Small", so it may show Small until set again
- Quick View on round platforms (gabbro, chalk) no longer shrinks or moves the face — it just covers it. Rect platforms still fit the visible area
- Aplite config page showed color pickers and hid the invert toggle (regression since v2.3.1 when `index.js` began passing `'aplite'`)
- Solar ring: choosing Sunrise & Sunset before any solar data had arrived drew the steps value with solar-night geometry; it now falls back to a normal steps ring
- Corrected a stale source comment that listed flint as having a heart-rate sensor (HR hardware: emery and diorite HR model only)

---

## v2.3.1

### Bug fixes
- Config page: large overlay toggle now appears on emery (Pebble Time 2); gabbro (Pebble Round 2) was *not* actually fixed here — see v2.4 (unreleased). The cause on emery was `index.js` not passing the platform string through
- Config page: large overlay toggle now defaults to checked on emery, matching the C default (`OVERLAY_LARGE`)
- Config page: `isLargePlatform` corrected to `emery || gabbro`; chalk (Pebble Time Round, small screen) was incorrectly included
- Heart rate: fixed — `health_service_metric_accessible` always returns false for HR; switched to `health_service_metric_aggregate_averaged_accessible` as the SDK requires
- Health updates (steps, distance, calories, heart rate) now all refresh once per minute in sync with the tick handler, rather than on separate background health events

---

## v2.3

### Solar ring mode
- New ring mode: **Sunrise & Sunset** — right arc = daylight remaining, left arc = night remaining until sunrise
- Day arc drains clockwise from 12 as daylight depletes; night arc drains clockwise from 6 as nighttime depletes
- Solar data fetched from Open-Meteo alongside weather: `&daily=sunrise,sunset&timezone=auto`, `forecast_days=2`
- JS sends `SunriseTime`, `SunsetTime`, `SunriseTomorrow` as Unix timestamps via AppMessage
- Config page radio: "Steps & Battery" / "Sunrise & Sunset"
- Solar cache persists independently via `SOLAR_KEY=9` (separate from settings struct)

### Sunrise/Sunset/Daylight info lines
- Three new info line fields: Sunrise time, Sunset time, Daylight duration
- Format: `6:23am` / `7:41pm` / `13h18m`
- Custom sun icon in C at both overlay sizes

### Graceful degradation on Bluetooth disconnect
- Solar data is always restored from cache on boot — no stale gate on load
- `prv_solar_present()` gates display (never expires once data received)
- Ring uses `eff_*` timestamp roll-forward loop — handles any number of days of stale data (~1 min/day drift)
- Info lines and ring degrade/recover together

### Bluetooth disconnect indicator
- `FIELD_BT`: info line showing BT rune + `!` when phone is disconnected; invisible when connected
- Custom pixel-art BT icon in C at both overlay sizes

### Heart rate info line
- `FIELD_HEART_RATE`: heart rate in BPM (`--` when unavailable)
- Custom heart icon in C at both overlay sizes
- Available on supported models only (emery, diorite HR model)

### Settings
- `SETTINGS_KEY` bumped to `8` (added `RingMode`)
- 3 new messageKeys: `RingMode`, `SunriseTime`, `SunsetTime`, `SunriseTomorrow`
- Info line dropdowns expanded: Heart Rate, Sunrise, Sunset, Daylight

### Bug fixes
- BT icon 11px upper-left diagonal: corrected to `(ox+2, oy+4)` / `(ox+1, oy+3)`
- BT icon 11px exclamation dot: 4 explicit `draw_pixel` calls (fix diagonal artifact on e-paper)
- Sun icon: drawn at `iy - 1` for correct vertical alignment with text baseline
- Solar ring multi-day stale: roll-forward changed from `if` to `while` — valid for any staleness duration

---

## v2.2

### Preset overhaul
- 5 new themes: Violet, Jungle, Lavender, Poison, Prism
- 7 themes tweaked: Volt, Dusk, Ember, Cobalt, Jade, Sapphire, Ruby
- Retired: Crimson, Hearth, Navy, Cinnabar, Horizon
- Dim color convention: monochromatic = dark hue shade; achromatic (Slate, Ash) = DarkGray

### Info lines
- 4 configurable lines (2 above, 2 below time)
- Fields: None, Day, Date, Day+Date, Steps, Distance, Calories, Temp °F, Temp °C, Battery
- Dynamic centering via `graphics_text_layout_get_content_size`

### Live weather
- Open-Meteo API (free, no key) — temp °F/°C + WMO code → 6 custom weather icons
- Plain ASCII format (e.g. "72F") — no degree symbol

### Health fields
- Distance (mi or km, locale-detected), Active calories (custom flame icon)

### Overlay improvements
- Two sizes: Small (58px/LECO_36) and Large (70px/LECO_42)
- 1-min auto-hide mode (OVERLAY_AUTO)

### Color system
- 17 color slots (added HourTipColor, MinuteTipColor, Line1–4Color)
- Leading-tick highlights independently colorable

### Bug fixes
- Rect ring battery fill: left-anchored at 6 o'clock origin (all rect platforms, since v2.0)
- Round hour tick off-by-one in 12h mode
- Calories icon 1px overflow on small overlay
- Degree symbol in weather format string caused silent render failure

---

## v2.1 (2026-03-11)

- Initial public release on Rebble appstore
- 40 color presets, 12 color slots, cascade color picker
- 3 overlay modes, battery + steps ring, 24h support, all 7 platforms, B&W invert

---

## v2.0 (2026-03-03, internal)

- From-scratch rebuild by Sterling Ely + Claude
- Full color customization, cross-platform layout, config page with preset system
