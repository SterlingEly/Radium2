// ============================================================
// Radium 2 -- radial bar graph watchface for every Pebble (aplite, basalt, chalk, diorite, emery, flint, gabbro)
//
// What it draws (all in one canvas layer, draw_layer):
//   * Minutes: 12 groups of 5 thin ticks fanning clockwise across the RIGHT half of the screen (0..180 degrees,
//     from 12 o'clock down to 6; Pebble angles start at 12 o'clock and run clockwise).
//     Each group spans 9 degrees with a 3 degree pad on each side (15 degrees per group).
//   * Hours: 12 thick wedges across the LEFT half (180..360 degrees, from 6 o'clock clockwise up to 12), same
//     9 + 3 + 3 rhythm. In 24h mode each wedge is split into two 3 degree halves, one per hour.
//   * Lit (filled) vs dim (unlit) colors show elapsed time; color platforms add a brighter "tip" on the leading tick
//     (B&W tips are the lit color, so they don't show there).
//   * Optional outer ring: steps (left half, fills from 6 o'clock up) and battery (right half), or in solar mode
//     daylight remaining (right) and night remaining (left). Steps can be colored by pace and carry a pace notch.
//   * Optional center overlay: a filled circle with the digital time and up to four info lines (two above and two
//     below the time). Shown always, never, on shake (toggle), or on shake for 60 s.
//
// Data sources: Pebble Health (steps, distance, calories, typical steps, sleep, heart rate) on the watch; weather,
// UV, AQI and sunrise/sunset from the phone (src/pkjs/index.js, Open-Meteo) over AppMessage. Settings come from the
// config page (src/pkjs/config.js) over AppMessage and are persisted on the watch.
//
// Key ideas for a reader:
//   * Geometry is per platform (the block below), not scaled from one screen. Overlay constants are RADII.
//   * Persisted structs (RadiumSettings, PaceSettings, SolarCache) live under separate keys so new options never
//     reset existing saved settings. Never reorder or renumber their fields, the FIELD_* IDs or the persist keys.
//   * Info line options use the same IDs, names and text forms as TallBoy (v2.4), so the two faces offer one list.
//     Settings saved before v2.4 used Radium's own IDs and are converted once (prv_load_info).
//   * Stale data is hidden rather than shown as current ("hide > mislead"): UV/AQI age out after 3 h, missing data
//     draws "--".
//   * Every info line option has up to four text forms, longest first; each line draws the first form that fits the
//     overlay circle at its height (prv_field_forms, prv_slot_budget, draw_info_line).
//   * Compile-time debug tooling (DEBUG_FIELDS, DEBUG_MEASURE, DEBUG_ALIGN) is off in release builds.
// See PROJECT_CONTEXT.md for the full design and history.
// ============================================================
#include <pebble.h>
#include <limits.h>   // INT_MIN marks "no weather received yet"

// ============================================================
// CONSTANTS
// ============================================================
#define SETTINGS_KEY      8          // bumped v2.3: added RingMode
#define SOLAR_KEY         9          // separate persist key for solar timestamps
#define PACE_KEY          10         // separate persist key for pace options (keeps RadiumSettings layout untouched)
#define WEATHER_KEY       12         // the last weather reading and when it arrived (11 is INFO_KEY, below)
#define DEFAULT_STEP_GOAL 10000
// Per-platform geometry, defined explicitly for each screen (Sterling, 2026-11-04): aim for parity
// across platforms, tweak per platform as needed.
//   RING_THICK / RING_GAP : outer ring thickness and the bg-colored gap between it and the tick radials (px)
//   MARKER_W              : pace notch width in px on rectangular screens (round screens use a 3 degree arc)
//   OVERLAY_*_R           : overlay circle RADII (graphics_fill_circle draws 2r+1 px across, so 90 -> 181 px)
// Pace notch length is not set per platform: it is always ring + half the gap (MARKER_EXTRA below).
// Large only exists on emery/gabbro (LECO_60); on the other platforms OVERLAY_LARGE_R is defined but unused.
#if defined(PBL_PLATFORM_GABBRO)          // 260x260 round
#define RING_THICK        8
#define RING_GAP          6              // 2026-10-17: ring 6 -> 8, gap 4 -> 6 (Sterling); ticks end at 130-8-6 = 116
#define MARKER_W          3
#define OVERLAY_SMALL_R   60
#define OVERLAY_MEDIUM_R  70
#define OVERLAY_LARGE_R   90
#elif defined(PBL_PLATFORM_EMERY)         // 200x228
#define RING_THICK        6
#define RING_GAP          4              // 2026-11-04: back to 6/4 (8/6 tried and rejected): inset 10/side = 180px interior vs the 181px Large circle
#define MARKER_W          5              // 2026-11-04: 3 -> 5
#define OVERLAY_SMALL_R   60
#define OVERLAY_MEDIUM_R  70
#define OVERLAY_LARGE_R   90             // 2026-10-17: 80 -> 85 looked unchanged on device, so 90 (181px drawn)
#elif defined(PBL_PLATFORM_CHALK)         // 180x180 round
#define RING_THICK        4
#define RING_GAP          3
#define MARKER_W          3
#define OVERLAY_SMALL_R   60
#define OVERLAY_MEDIUM_R  70
#define OVERLAY_LARGE_R   90             // unused: no LECO_60 on chalk
#else                                     // aplite, basalt, diorite, flint: 144x168
#define RING_THICK        4
#define RING_GAP          3
#define MARKER_W          3
#define OVERLAY_SMALL_R   60
#define OVERLAY_MEDIUM_R  70
#define OVERLAY_LARGE_R   90             // unused: no LECO_60 on these platforms
#endif
#define MARKER_EXTRA      (RING_GAP / 2) // pace notch length = ring + half the gap (Sterling, 2026-11-04)

// Weather, UV and AQI age out after this long without a phone update ("hide > mislead"): the temperature and its
// icon read "--" rather than pass off an old reading as current (weather joined UV and AQI on 2026-12-07; before,
// a temperature stayed up for as long as the face ran). Sunrise/sunset are astronomical and never age out.
#define ENV_MAX_AGE       (3 * 3600)

// Pace needs something real to compare. Just after midnight both today's steps and a typical day's steps so far
// are tiny, and the percentage swings wildly (20 steps against a typical 5 reads as 400%). So pace is hidden until
// EITHER number reaches this floor: puttering after midnight stays neutral, but a real walk earlier than usual
// (1,000 steps at 7am against a typical 150) shows its color straight away (Sterling, 2026-12-06: he likes the
// face turning blue when he's active earlier than usual). Until typical-by-now itself reaches the floor, the floor
// stands in for it as the yardstick, so an early walk reads as a sensible multiple (1,000 steps against a typical
// 150 is 333%, blue) rather than a runaway one (666%, violet). From then on nothing changes: once typical-by-now
// passes 300 the colors are exactly what they always were. TallBoy uses the same rule and floor.
#define PACE_MIN_EXPECTED 300

// Info-line fit (v2.4): every option has up to four text forms, longest first (WEDNESDAY -> WED, typ 4,200 -> typ 4.2k,
// 6:23am · 7:41pm -> 6:23a · 7:41p -> 6:23a). A line draws the first form that fits the overlay circle at that line with
// its icon; failing that, the first that fits without the icon; failing that, the shortest, without the icon.
// INFO_FIT_MARGIN px are held back from the circle width; 0 = text may touch the circle edge.
#define INFO_FIT_MARGIN 0

// Overlay visibility modes
#define OVERLAY_ALWAYS_ON   0
#define OVERLAY_OFF         1
#define OVERLAY_SHAKE       2
#define OVERLAY_AUTO        3        // shake to show, auto-hides after OVERLAY_AUTO_HIDE_MS
#define OVERLAY_AUTO_HIDE_MS  60000
#define HOLD_SAFETY_MS        1500     // longest the face keeps its last frame once it starts coming back (see "HOLD THE LAST FRAME")

// The info circle grows in (with a slight overshoot) and shrinks away on a shake, and grows in at the end of the
// launch, all in this time. 250 ms read as a pop; Sterling asked for a smidge slower, the same both ways (Dec 12),
// so 350 ms; then, from the wrist (Dec 22): "Radium info pop could be slower… maybe .4?", so 400 ms.
#define OVERLAY_T_POP     400

// Launch animation (see "LAUNCH ANIMATION"). Times in ms from the moment the face opens. Since 2026-12-28 the face
// fills once and stops, unlit parts included, as Bar Graph's does (Sterling: "the initial fill reads well and then
// the fast lap spins after just kinda read as blinking... So maybe it should just fill once and stop… but much like
// bar graph, I think the unlit parts should fill the same way"). He asked for the fill to be one to two times the
// info pop, "making the total radium intro 1-1.5 sec". Then a hold on the empty dial, so the watch's opening animation
// can't hide the fill (Sterling: "Add the 0.3 s hold"), and after wearing that: "reduce empty time to .2 or .1 and
// give that time to the spin up". Then, from mockups of both faces both ways, he picked "Both staggered": the unlit
// parts fill first and the lit parts follow, overlapping, as on Bar Graph (unlit 0-0.5 s, lit 0.3-1.1 s there).
// Then, of the staggered build: "make each even longer and overlap less… maybe something like .75 sec each with .25
// sec overlap" (he called it "maybe the proper realization of the extra motion we were trying to do with the extra
// laps"). Then 100 ms empty; unlit 100-850 ms; lit 600-1350 ms; then the 400 ms pop: 1.75 s. The empty dial then grew
// to 200 ms and, on 2026-12-30, to 250 ms (see LAUNCH_T_HOLD): unlit 250-1000 ms, lit 750-1500 ms, pop to 1.9 s.
// Since 2026-12-31 there is no hold (the clock starts when the face has landed) and the intro depends on how the face
// was opened: fresh, unlit 0-0.8 s, lit 0.6-1.4 s, pop to 1.8 s; otherwise unlit pre-loaded, lit 0-0.8 s, pop to 1.2 s.
// Then at flat speed (see prv_launch_linear), Sterling: "Flat is the right call but feels a bit sluggish: can we try .6
// sec for each lap, keeping the .2 sec overlap". So: fresh, unlit 0-0.6 s, lit 0.4-1.0 s, pop to 1.4 s; otherwise lit
// 0-0.6 s, pop to 1.0 s. (Builds 14-16 filled lit and
// unlit on one curve together; before them, 150 ms unlit, 2.7 s of fill with two extra laps, then the pop: 3.25 s.)
#define LAUNCH_FRAME_MS   33       // ~30 frames a second (the circle growing in; and the shake pops)
// The fill runs at a steady pace, 10 frames a second where the watch can draw them that fast (Sterling, 2026-12-24:
// "Try steady 10 fps"). Redrawing every tick takes 50 to 75 ms a frame on the 144 px emulators but 90 to 160 ms on
// the Time 2 and Round 2 ones, so asking for 30 a second gave frames at uneven times, which read as jitter. Each fill
// frame shows the motion at its own slot, an exact step of the pace after the last, and the next frame is timed to
// the next slot, so every step moves the same amount. Three late frames in a row slow the pace by LAUNCH_PACE_STEP_MS
// for the rest of the launch (up to LAUNCH_PACE_MAX_MS), so a slower watch settles on a pace it can hold rather than
// skipping now and then. A late frame or two (an extra redraw) doesn't count, and neither does anything in the first
// LAUNCH_PACE_SETTLE_MS, while the face is still starting up (500 ms while the launch ran 3.25 s; 200 now that the
// fill is about 1.25 s, so a slow watch can still settle within it). Sterling, 2026-12-28: "the initial fill reads well",
// so the fill kept this pace.
// Since 2026-12-31 the fill's frames draw only what changed since the frame before (see "Drawing only what changed"
// in draw_layer), a few radial fills instead of about eighty, so the pace is the system's own 30 frames a second
// (33 ms), the rate Pebble's animations aim for. Sterling's slow-motion video of build 23 showed the whole-face
// frames at about 7 a second on his Round 2 (the pace had slowed itself to about 150 ms); at 0.6 s a lap every hour
// needs 20 a second to get a frame of its own. His words: "let's try to optimize the animation (and battery use) as
// much as possible while making the animations as smooth as possible. Exact methods and fps is up to you." The same
// late-frame rule still slows the pace on a watch that can't keep up.
// On his wrist, build 27 (30 a second) looked great when it held but at times stuttered "like it's buffering/loading/
// catching up", and he suggested a cap of 20 or 15. So 20 a second (50 ms): every hour still gets a frame of its own
// at 0.6 s a lap, and a frame has more than twice the time the difference takes to draw (15 to 30 ms on the Round 2
// emulator). A frame now counts as late only when it is more than half a step late; at 30 a second the margin was
// 8 ms, so small hiccups slowed the pace partway through and the steps changed size, which read as a stutter.
#define LAUNCH_PACE_MS         50
#define LAUNCH_PACE_STEP_MS    25
#define LAUNCH_PACE_MAX_MS    200
#define LAUNCH_PACE_SETTLE_MS 200
// The empty dial at the start was 0.1 s until 2026-12-29. Sterling, from slow-motion video on the watch: "Radium's
// first visible frame is about halfway through the unlit fill, so I think we need to add .1 sec to the pre-intro
// pause". The watch's own opening animation (a port hole on round watches, a shutter on rect ones) runs about
// 0.2 s on top of the face's first frames, so 0.2 s of empty dial covered it in theory. On the watch, filmed in slow
// motion again (2026-12-30), the face still appeared with three unlit hours in: "another .1 second hold should cover
// it… But think that takes us to .3 total which may be a bit much… and a tiny bit of overlap is probably good… so
// maybe another .05 sec of pre-hold?" So 0.25 s.
// Then the real cause turned up in the PebbleOS source (2026-12-31): while the system's opening animation plays, it
// holds the face's first frame and moves that picture in, and the face can't draw again until it lands, though its
// code and timers keep running. So a launch timed from window load had already run on by the time anything showed,
// and a hold could only guess at the animation's length (it differs by how the face was opened, and some ways have
// none). When the animation is over, the system tells the app it has focus (did_focus); with no animation, right after
// the first frame. The launch clock now starts there (see prv_launch_go), so LAUNCH_T_HOLD is 0. Sterling: "let's test
// the use of the start signal you found: 2 builds with each animation for all, but using the pebble load signal
// instead of .25 sec of dead frames".
// Another way to try (Sterling, 2026-12-30): "pre-load all the unlit parts of the face so they slide in on load and
// then only draw in the lit parts after landing". After wearing both (2026-12-31): "Let's try the split
// implementation. Full two cycle animation for fresh launches, lit only for menu resumes. And let's make each cycle
// .8 sec with .2 sec overlap on the 2 cycle one." So the launch reason picks the intro (see prv_launch_start), and it
// is known before the first frame is drawn:
//  - fresh (picked in the watchface list, or opened from the phone; neither has an opening animation): the empty
//    dial, then the unlit parts fill (0-0.6 s) and the lit parts follow (0.4-1.0 s), then the info circle: 1.4 s.
//  - every other way (back from the menu, Timeline or an app, a timeout, and also start-up and a crash relaunch,
//    which share that launch reason): the unlit ticks and tracks are whole in the first frame, so they ride in with
//    the watch's own opening animation where there is one, then only the lit parts fill (0-0.6 s), then the circle:
//    1.0 s. (0.8 s cycles with 0.2 s overlap at first, 1.8 s and 1.2 s; then 0.6 s, as below.)
#define LAUNCH_T_HOLD     0        // extra still time after the face has landed (none: the clock starts on landing)
#define LAUNCH_LAND_SAFETY_MS 1500 // start anyway if the "landed" signal hasn't come by then
#define LAUNCH_T_UNLIT    600      // fresh launch: the unlit ticks and tracks fill, from the end of the hold
#define LAUNCH_T_LIT_AT   400      // fresh launch: the lit parts start this long after the unlit ones (0.2 s overlap)
#define LAUNCH_T_LIT      600      // the lit parts fill to the time (on every launch)
#define LAUNCH_T_GROW     OVERLAY_T_POP   // the info circle growing in, the same as it does on a shake
// From the end of the hold until everything has landed (only the lit parts fill when the unlit ones are pre-loaded),
// and the whole launch. s_launch_preload is set in prv_launch_start.
#define LAUNCH_T_FILL     (s_launch_preload ? LAUNCH_T_LIT : LAUNCH_T_LIT_AT + LAUNCH_T_LIT)
#define LAUNCH_T_TOTAL    (LAUNCH_T_HOLD + LAUNCH_T_FILL + LAUNCH_T_GROW)
#define LAUNCH_T_TOTAL_MAX (LAUNCH_T_HOLD + LAUNCH_T_LIT_AT + LAUNCH_T_LIT + LAUNCH_T_GROW)   // the fresh launch
static bool s_launch_preload = false;   // this launch starts with the unlit parts whole (see above)

// Overlay sizes. The stored value 1 was called "large" through v2.3.1; it is now "medium" and
// looks exactly the same, so existing saved settings keep working. The new Large is value 2.
// Circle radii are 60 / 70 / 90 (Large moved from 80 to 90 on 2026-10-17); icons are TallBoy's (12px / 16px).
// Medium and Large use the regular LECO_42 / LECO_60 cuts; Small keeps LECO_36 Bold because there is no
// regular LECO_36 (Sterling found the bold LECO_60 too heavy on device and had it reverted 2026-10-16).
#define OVERLAY_SMALL   0   // LECO_36 Bold time (only cut at that size), GOTHIC_18_BOLD lines, 12px icons, 60px circle
#define OVERLAY_MEDIUM  1   // LECO_42 (regular) time, GOTHIC_24_BOLD lines, 16px icons, 70px circle (default on emery)
#define OVERLAY_LARGE   2   // emery/gabbro only: LECO_60 (regular) time, same lines/icons as medium, 90px circle (default on gabbro)
// Circle radii are defined per platform in the geometry block near the top of this file.
// The system has no LECO_42 bold (the bold cuts are 20/26/32/36/38/60_BOLD_NUMBERS_AM_PM), so Medium uses regular 42.

// The LECO_60 fonts only exist in the emery/gabbro SDK headers (SDK 4.9.148+); referencing them
// on any other platform would not compile. Elsewhere Large is treated as Medium.
#if defined(PBL_PLATFORM_EMERY) || defined(PBL_PLATFORM_GABBRO)
  #define HAS_LARGE_OVERLAY 1
#endif

// History: Large circle was 84 (emery) / 100 (gabbro) in v2.3-2.4a, trimmed to 80 / 94 after the first
// device look, and standardized to 80 on both in v2.5 (Sterling, 2026-10-14). Small was 58 until v2.5.
// 2026-10-16/17: Large was tried at 86 (+6), 91 and 85 (85 looked the same as 80 on device), then set to 90 (Sterling, 2026-10-17).

// Info line options. IDs, names and order are shared with TallBoy (its SlotType), so the two faces offer one list
// with one set of names (see docs/info-line-curation-plan.md). They are what the config page sends and what
// RadiumSettings stores, so never renumber them. Before v2.4 Radium had its own IDs; prv_load_info() converts them.
// "Combo" options join two or three values with a middle dot and fall back to the first value alone when the line is
// too narrow; the config page offers them on the inner lines (2 and 3) only.
#define FIELD_NONE          0
#define FIELD_DAY           1   // "WEDNESDAY" / "WED"
#define FIELD_DATE          2   // "SEP 30"
#define FIELD_DAY_DATE      3   // "WED SEP 30" / "WED 30"
#define FIELD_TEMP          4   // weather icon + "72F" (unit: InfoSettings.TempC)
#define FIELD_WEATHER       5   // weather icon + "72F, partly cloudy" / "72F"
#define FIELD_STEPS         6   // footprints + "12,345"
#define FIELD_DISTANCE      7   // footprints + "4.2mi" (unit: InfoSettings.DistKm)
#define FIELD_TYPICAL       8   // footprints + "typ 4,200" / "typ 4.2k": a typical day's steps by this time
#define FIELD_PACE          9   // footprints + "112%": steps so far as a % of typical by now
#define FIELD_CALORIES      10  // flame + "420cal" (active)
#define FIELD_HEART_RATE    11  // heart + "72bpm" (only emery and the diorite HR model have the sensor)
#define FIELD_SUNRISE       12  // sun + "6:23am" / "6:23a"
#define FIELD_SUNSET        13  // sun + "7:41pm" / "7:41p"
#define FIELD_DAYLIGHT      14  // sun + "13h18m daylight" / "13h18m": day length
#define FIELD_BATTERY       15  // battery + "80%"
#define FIELD_BT            16  // BT rune while the phone is disconnected, blank while connected
#define FIELD_SUN_TIMES     17  // combo: sun + "6:23am · 7:41pm"
#define FIELD_STEPS_TYPICAL 18  // combo: footprints + "12,345 · typ 4,200"
#define FIELD_TYPICAL_PACE  19  // combo: footprints + "typ 4,200 · 112%"
#define FIELD_BATT_BT       20  // combo: battery + "80% · no bt" (just "80%" while connected)
#define FIELD_DEBUG         21  // developer rulers, drawn only in DEBUG_FIELDS builds; never offered
#define FIELD_UV            22  // sun + "UV 5"
#define FIELD_LIGHT_LEFT    23  // sun + "4h12m daylight left" by day, moon + "9h40m til sunrise" by night
#define FIELD_UV_LIGHT      24  // combo: sun + "UV 5 · 4h12m"
#define FIELD_TEMP_UV       25  // combo: weather icon + "72F · UV 5"
#define FIELD_TYPICAL_DAY   26  // footprints + "typ day 9,800" / "day 9.8k": a typical full day's steps
#define FIELD_CAL_TOTAL     27  // flame + "2210cal": active + resting
#define FIELD_SLEEP         28  // "Zz 7h05m": sleep since 6pm yesterday
#define FIELD_AQI           29  // haze + "AQI 42" (US AQI)
#define FIELD_TEMP_UV_AQI   30  // combo: weather icon + "72F · UV 5 · AQI 42"
#define FIELD_STEPS_DIST    31  // combo: footprints + "12,345 · 4.2mi"
#define FIELD_CAL_HEART     32  // combo: flame + "420cal · 72bpm"
#define FIELD_CAL_SPLIT     33  // combo: flame + "420 + 1790cal": active + resting
#define FIELD_DAY_DATE_TEMP 34  // combo: "WED SEP 30 · 72F" (Sterling, 2026-12-10)
#define FIELD_STEPS_PACE    35  // combo: footprints + "12,345 · 112%" (Sterling, 2026-12-10)
#define FIELD_ID_COUNT      36  // one past the last ID; anything at or above it draws nothing

// Debug rulers in every info line slot (see "DEBUG LINES" above draw_info_line). Leave commented out for release.
// #define DEBUG_FIELDS 1
// Text-width measurement: logs the pixel width of every glyph and of the worst-case info line strings in
// GOTHIC_18_BOLD and GOTHIC_24_BOLD once at startup (read the "MEAS" lines in the app log). Release builds: leave off.
// #define DEBUG_MEASURE 1
// Alignment test for the debug rulers (needs DEBUG_FIELDS): draw order rows 0-1 are RIGHT-aligned and rows 2-3 CENTERED
// (left-aligned was tested 2026-11-06). Shows which end Fill clips when aligned text is wider than its box, which
// TallBoy's right-aligned stacked column and centered lines depend on. Release builds: leave off.
// #define DEBUG_ALIGN 1

// Ring mode
#define RING_STEPS_BATTERY  0   // right=battery, left=steps (the default, but on aplite)
#define RING_SOLAR          1   // right=day progress, left=night progress toward sunrise (aplite's default, ring off)

static const char *s_short_days[] = {
  "SUN","MON","TUE","WED","THU","FRI","SAT"
};

// ============================================================
// SETTINGS  (persisted at SETTINGS_KEY)
// ============================================================
typedef struct {
  GColor BackgroundColor;
  GColor OverlayColor;
  GColor TimeColor;
  GColor LitHourColor;
  GColor LitMinuteColor;
  GColor LitBatteryColor;
  GColor LitStepsColor;
  GColor DimHourColor;
  GColor DimMinuteColor;
  GColor DimBatteryColor;
  GColor DimStepsColor;
  GColor HourTipColor;
  GColor MinuteTipColor;
  GColor Line1Color;
  GColor Line2Color;
  GColor Line3Color;
  GColor Line4Color;
  int Line1Field;
  int Line2Field;
  int Line3Field;
  int Line4Field;
  int  StepGoal;
  int  OverlayMode;
  int  OverlaySize;
  bool InvertBW;
  bool ShowRing;
  int  RingMode;
  // Each line's extra (main plus extra, 2026-12-24; FIELD_NONE: none), in line order. It joins the line's own value
  // when the pair fits ("12,345 · 112%"); when it doesn't, the line shows its own value alone. Last in the struct, so
  // settings saved before it existed read back with no extras (persist_read_data stops at the saved size).
  uint8_t LineExtra[4];
} RadiumSettings;

static RadiumSettings s_settings;

static void prv_default_settings(void) {
  s_settings.BackgroundColor = GColorBlack;
  s_settings.OverlayColor    = GColorBlack;
#if defined(PBL_COLOR)
  // The Radium preset (the default from v2.4; it was called Radium+ before): green hours and battery,
  // cyan minutes and steps, each over a dark shade of its own color; white tips, like the time; mint
  // inner info lines (day and date) and pale cyan outer ones. Keep in step with the 'Radium' preset in
  // config.js. The original all-green look is the 'Classic' preset.
  s_settings.TimeColor         = GColorWhite;
  s_settings.LitHourColor      = GColorGreen;          // #00FF00
  s_settings.LitMinuteColor    = GColorCyan;           // #00FFFF
  s_settings.LitBatteryColor   = GColorGreen;
  s_settings.LitStepsColor     = GColorCyan;
  s_settings.DimHourColor      = GColorDarkGreen;      // #005500
  s_settings.DimMinuteColor    = GColorMidnightGreen;  // #005555
  s_settings.DimBatteryColor   = GColorDarkGreen;
  s_settings.DimStepsColor     = GColorMidnightGreen;
  s_settings.HourTipColor      = GColorWhite;
  s_settings.MinuteTipColor    = GColorWhite;
  s_settings.Line1Color        = GColorCeleste;        // #AAFFFF
  s_settings.Line2Color        = GColorMintGreen;      // #AAFFAA
  s_settings.Line3Color        = GColorMintGreen;
  s_settings.Line4Color        = GColorCeleste;
#else
  s_settings.TimeColor         = GColorWhite;
  s_settings.LitHourColor      = GColorWhite;
  s_settings.LitMinuteColor    = GColorWhite;
  s_settings.LitBatteryColor   = GColorWhite;
  s_settings.LitStepsColor     = GColorWhite;
  s_settings.DimHourColor      = GColorDarkGray;
  s_settings.DimMinuteColor    = GColorDarkGray;
  s_settings.DimBatteryColor   = GColorDarkGray;
  s_settings.DimStepsColor     = GColorDarkGray;
  s_settings.HourTipColor      = GColorWhite;
  s_settings.MinuteTipColor    = GColorWhite;
  s_settings.Line1Color        = GColorWhite;
  s_settings.Line2Color        = GColorWhite;
  s_settings.Line3Color        = GColorWhite;
  s_settings.Line4Color        = GColorWhite;
#endif
  s_settings.StepGoal    = DEFAULT_STEP_GOAL;
  // Shake: the info shows when the face opens (after the launch) and each shake shows or hides it. The default
  // since 2026-12-10 (Sterling: "1 min" reads as a bug if you don't know what's up); "1 min" was before.
  s_settings.OverlayMode = OVERLAY_SHAKE;
  s_settings.InvertBW    = false;
#if defined(PBL_PLATFORM_APLITE)
  // The Classic hides the outer ring by default, so its tick art reaches the screen edge (Sterling, 2026-12-12: "maybe
  // just hide ring by default for classic too"). Shown, it opens on sunrise & sunset, since the Classic has no step
  // counter; its other mode is called just "Battery" on the settings page and the steps half stays unlit there. Until
  // the phone has sent sun times, the ring draws battery (see solar_active in draw_layer).
  s_settings.ShowRing    = false;
  s_settings.RingMode    = RING_SOLAR;
#else
  s_settings.ShowRing    = true;
  s_settings.RingMode    = RING_STEPS_BATTERY;
#endif
  // All four info lines on by default (Sterling, 2026-12-09: "That's how I want to release it as well as
  // visualize the full themes"), set to Sterling's own everyday layout: temperature on top, day and date under
  // it, then a typical day's steps by this time above today's steps, as on his own watch.
  // Until then only day and date showed.
  // Aplite has no step counter, so its bottom lines are battery and the Bluetooth rune (blank while connected).
  // Keep in step with lineDefaults in src/pkjs/config.js.
  s_settings.Line1Field  = FIELD_TEMP;
  s_settings.Line2Field  = FIELD_DAY_DATE;
#if defined(PBL_PLATFORM_APLITE)
  s_settings.Line3Field  = FIELD_BATTERY;
  s_settings.Line4Field  = FIELD_BT;
#else
  s_settings.Line3Field  = FIELD_TYPICAL;
  s_settings.Line4Field  = FIELD_STEPS;
#endif
  for (int i = 0; i < 4; i++) s_settings.LineExtra[i] = FIELD_NONE;   // no extras by default
#if defined(PBL_PLATFORM_GABBRO)
  s_settings.OverlaySize = OVERLAY_LARGE;   // gabbro defaults to Large (Sterling, 2026-10-17); saved settings still win
#elif defined(PBL_PLATFORM_EMERY)
  s_settings.OverlaySize = OVERLAY_MEDIUM;  // emery keeps the 70px overlay (same look as the old "large")
#else
  s_settings.OverlaySize = OVERLAY_SMALL;
#endif
}

// Writes a persisted blob only when it differs from what is already stored. The phone resends every setting
// each time the face starts (open item 7, round 2 review, 2026-12-13), so an unchanged launch must cost no flash
// write. A blob that can't be read back at full size (missing, or an older, shorter version) is written.
// RadiumSettings is the largest blob saved this way; the others are a few bytes.
static void prv_persist_if_changed(uint32_t key, const void *data, int size) {
  uint8_t stored[sizeof(RadiumSettings)];
  if (size <= (int)sizeof(stored) && persist_read_data(key, stored, size) == size) {
    const uint8_t *now = data;
    int i = 0;
    while (i < size && now[i] == stored[i]) i++;   // the SDK has no memcmp
    if (i == size) return;                         // nothing changed
  }
  persist_write_data(key, data, size);
}

static void prv_save_settings(void) {
  prv_persist_if_changed(SETTINGS_KEY, &s_settings, sizeof(s_settings));
}

static void prv_load_settings(void) {
  prv_default_settings();
  persist_read_data(SETTINGS_KEY, &s_settings, sizeof(s_settings));
}

// ------------------------------------------------------------
// Pace options -- deliberately a separate tiny blob (PACE_KEY) so that adding them
// never changes the RadiumSettings layout and never resets anyone's saved settings.
//   PaceColor:  color the lit steps arc by pace (fill length still = steps / goal)
//   PaceMarker: draw a notch where a typical day would put you on the steps arc
// Both default ON (Sterling, 2026-10-13). They only take effect with usable health history.
// v2.4 additions (appended -- an old 2-byte blob loads fine, new fields keep these defaults):
//   MarkerSet/MarkerColor: custom pace-marker color; until the config page sends one the marker
//                          follows TimeColor (themes set it to the hour/minute color, usually white)
//   BattColors:            OPTIONAL battery RING color override (default ON since 2026-12-09, Sterling; OFF before):
//                          <=20% red, <=50% yellow, else green.
//                          Like PaceColor it recolors the lit arc only; the unlit track keeps the theme's dim color.
// ------------------------------------------------------------
typedef struct {
  bool   PaceColor;
  bool   PaceMarker;
  bool   BattColors;
  bool   MarkerSet;
  GColor MarkerColor;
} PaceSettings;

static PaceSettings s_pace = { true, true, true, false, { 0 } };   // PaceColor, PaceMarker, BattColors on

// Battery ring color override (color platforms only): 0-20 red, 21-50 yellow, 51-100 green.
// Ring only -- info line text keeps the theme's line colors. It recolors the LIT arc only, the same as the pace
// override: the unlit track keeps the theme's dim color, so an override changes as little of the theme as it can
// (Sterling, 2026-12-06: "the less we can mess with a theme with an override the better"). Until then it also
// replaced the unlit track with a tint of the level's hue. On light backgrounds the bright hues wash out, so a
// darker shade of each is used there.
#if defined(PBL_COLOR)
static bool prv_is_light(GColor c) {
  return (c.r + c.g + c.b) >= 6;   // each channel 0..3
}

static GColor prv_batt_level_color(int pct, bool light_bg) {
  int lvl = (pct <= 20) ? 0 : (pct <= 50) ? 1 : 2;
  static const uint8_t lit_l[3] = { GColorDarkCandyAppleRedARGB8, GColorWindsorTanARGB8, GColorJaegerGreenARGB8 };
  static const uint8_t lit_d[3] = { GColorRedARGB8, GColorYellowARGB8, GColorGreenARGB8 };
  return (GColor){ .argb = light_bg ? lit_l[lvl] : lit_d[lvl] };
}
#endif

static void prv_save_pace(void) {
  prv_persist_if_changed(PACE_KEY, &s_pace, sizeof(s_pace));
}

static void prv_load_pace(void) {
  persist_read_data(PACE_KEY, &s_pace, sizeof(s_pace));
}

// ------------------------------------------------------------
// Info line units (v2.4) -- another separate blob (INFO_KEY), for the same reason as PaceSettings.
//   Version: INFO_VERSION once the Line*Field values in RadiumSettings use the shared IDs above
//   TempC:   temperature in Celsius (default Fahrenheit, as TallBoy)
//   DistKm:  distance in km; the default follows the watch language (miles for en_US, km otherwise), which was the
//            only rule before v2.4
//   NoLeadZero: 12-hour clock only: show 8:04 instead of 08:04 (default off: the zero stays). Not a unit, but another
//            "how the text reads" choice, so it rides in this blob rather than changing RadiumSettings' layout.
//            Appended after the first release of this blob: an older 3-byte blob loads fine and leaves it off.
//   NoBtBuzz: don't double-buzz when the phone disconnects (default off: the watch buzzes, as Radium always has).
//            Stored as "no" so that an older, shorter blob reads as the default. Same switch on TallBoy and Bar Graph
//            (Sterling, 2026-12-10: "Let's give them all the same double buzz on BT loss. (Maybe that should be an
//            option?)").
// Its absence next to saved RadiumSettings means the settings came from v2.3.x or earlier and use Radium's old IDs.
// ------------------------------------------------------------
#define INFO_KEY      11
#define INFO_VERSION  1
typedef struct {
  uint8_t Version;
  bool    TempC;
  bool    DistKm;
  bool    NoLeadZero;   // appended -- keep new fields at the end
  bool    NoBtBuzz;     // appended 2026-12-10
} InfoSettings;

static InfoSettings s_info;

// Radium's own field IDs before v2.4 (index) -> the shared ID. The old "Temp (F)" and "Temp (C)" (5 and 6) both become
// Temperature; a saved "Temp (C)" also sets the unit to Celsius.
static const uint8_t s_old_field_ids[21] = {
  FIELD_NONE, FIELD_DAY, FIELD_DATE, FIELD_DAY_DATE, FIELD_STEPS, FIELD_TEMP, FIELD_TEMP, FIELD_BATTERY,
  FIELD_DISTANCE, FIELD_CALORIES, FIELD_BT, FIELD_HEART_RATE, FIELD_SUNRISE, FIELD_SUNSET, FIELD_DAYLIGHT,
  FIELD_UV, FIELD_AQI, FIELD_PACE, FIELD_TYPICAL, FIELD_LIGHT_LEFT, FIELD_SLEEP
};

static int prv_old_field(int field, bool *temp_c) {
  if (field == 6) *temp_c = true;
  return (field >= 0 && field < 21) ? s_old_field_ids[field] : FIELD_NONE;
}

static void prv_save_info(void) {
  prv_persist_if_changed(INFO_KEY, &s_info, sizeof(s_info));
}

// Call after prv_load_settings(). Converts pre-v2.4 line fields once.
//
// The marker (INFO_KEY) is written BEFORE the converted settings. The two are separate persist keys,
// so a crash or flat battery could land between the two writes. With the marker first, the worst
// case is that the conversion is skipped: the lines show the wrong fields until the next save from
// the phone, which sends every field again. With the settings first, the next launch would convert
// the already-converted fields a second time, and the old and new field numbers overlap, so the
// damage would compound. Marker first means the conversion can run at most once.
static void prv_load_info(void) {
  s_info.Version = INFO_VERSION;
  s_info.TempC   = false;
  s_info.DistKm  = (strcmp(i18n_get_system_locale(), "en_US") != 0);
  s_info.NoLeadZero = false;   // an older, shorter blob doesn't overwrite this
  s_info.NoBtBuzz   = false;   // nor this: buzz on Bluetooth loss stays on
  if (persist_exists(INFO_KEY)) {
    persist_read_data(INFO_KEY, &s_info, sizeof(s_info));
    return;
  }
  if (persist_exists(SETTINGS_KEY)) {
    bool temp_c = false;
    s_settings.Line1Field = prv_old_field(s_settings.Line1Field, &temp_c);
    s_settings.Line2Field = prv_old_field(s_settings.Line2Field, &temp_c);
    s_settings.Line3Field = prv_old_field(s_settings.Line3Field, &temp_c);
    s_settings.Line4Field = prv_old_field(s_settings.Line4Field, &temp_c);
    s_info.TempC = temp_c;
    prv_save_info();        // marker first (see above)
    prv_save_settings();
    return;
  }
  prv_save_info();          // fresh install: nothing to convert, just record the current version
}

// ============================================================
// STATE
// ============================================================
static Window *s_window;
static Layer  *s_canvas_layer;

static int  s_hour       = 0;
static int  s_minute     = 0;
static int  s_battery    = 100;
static int  s_steps      = 0;
static bool s_is_charging  = false;
static bool s_bt_connected = true;
static bool s_show_overlay = true;

// Typical steps by now (same-weekday average, up to 4 weeks). -1 = unavailable. Only populated on health platforms.
static int  s_steps_expected = -1;

#if defined(PBL_HEALTH)
// The rest of the health readings exist only where Pebble Health does (every platform but aplite).
// Steps, distance and both calorie counts are -1 when Health can't give them (permission off, no data yet); their
// lines then read "--" instead of a made-up 0, and a real 0 still reads 0 (RAD-LUM-04, 2026-12-09).
static int  s_distance_m        = 0;
static int  s_calories          = 0;    // active kcal today
static int  s_calories_resting  = 0;    // resting kcal today, for the total and split calorie options
static int  s_heart_rate        = 0;    // 0 = no reading
static int  s_sleep_seconds     = -1;   // last night's sleep; -1 = unavailable
static int  s_steps_typical_day = -1;   // a typical full day's steps (same weekday, up to 4 weeks); -1 = unavailable
#endif

static time_t s_sunrise          = 0;
static time_t s_sunset           = 0;
static time_t s_sunrise_tomorrow = 0;

static int    s_weather_temp_f = INT_MIN;  // INT_MIN = not yet received
static int    s_weather_temp_c = INT_MIN;
static int    s_weather_code   = 0;
static time_t s_weather_ts     = 0;        // when the watch received that reading; drives the 3h age-out

// UV and AQI: -1 = never received (0 is a real reading). Timestamps drive the 3h age-out.
static int    s_uv_index = -1;
static time_t s_uv_ts    = 0;
static int    s_aqi      = -1;
static time_t s_aqi_ts   = 0;
static bool   s_uv_ok    = false;   // received AND fresh -- refreshed by update_env_fresh()
static bool   s_aqi_ok   = false;

static char s_time_buffer[8];
static struct tm s_now_tm;   // local time at the last tick; the date lines read it

static AppTimer *s_overlay_timer = NULL;

static GPoint    s_tri_pts[3];
static GPathInfo s_tri_info = { .num_points = 3, .points = s_tri_pts };
static GPath    *s_tri_path = NULL;

static void prv_overlay_auto_hide(void *context);

// ============================================================
// SOLAR CACHE  (persisted at SOLAR_KEY, separate from settings)
// ============================================================
typedef struct { time_t sunrise; time_t sunset; time_t sunrise_tomorrow; } SolarCache;

// The phone sends the sun times with every 30-minute refresh, but they change about once a day, so most
// deliveries match the stored copy and write nothing (round 2 review: RAD-LUM2-02 / AR2-RAD-02).
static void prv_save_solar(void) {
  SolarCache c = { s_sunrise, s_sunset, s_sunrise_tomorrow };
  prv_persist_if_changed(SOLAR_KEY, &c, sizeof(c));
}

static void prv_load_solar(void) {
  SolarCache c = { 0, 0, 0 };
  persist_read_data(SOLAR_KEY, &c, sizeof(c));
  // Always restore cached data -- stale data is still useful for display.
  // prv_solar_present() gates display; JS manages its own 30-min refresh independently.
  if (c.sunrise_tomorrow > 0) {
    s_sunrise          = c.sunrise;
    s_sunset           = c.sunset;
    s_sunrise_tomorrow = c.sunrise_tomorrow;
  }
}

// ============================================================
// WEATHER CACHE  (persisted at WEATHER_KEY, separate from settings)
// ============================================================
// The last reading and when it arrived, so a relaunch (a notification, a trip through the menu, a settings save)
// shows the temperature again at once instead of "--" until the phone's next fetch. After a relaunch it ages out
// ENV_MAX_AGE after the stored stamp (see prv_save_weather), and the phone sends a fresh reading on every launch.
typedef struct { int16_t temp_f; int16_t temp_c; int16_t code; time_t ts; } WeatherCache;

// Each reading arrives with a new receive time, so the blob differs every 30 minutes even when the weather
// doesn't. It is written when the reading itself changed, or when the stored stamp is more than
// WEATHER_RESAVE_S old, so the cache still outlives a relaunch with most of ENV_MAX_AGE left: about a dozen
// writes a day instead of one per delivery (round 2 review, 2026-12-13: TB-CDU-06 / RAD-LUM2-02).
#define WEATHER_RESAVE_S (2 * 3600)
static void prv_save_weather(void) {
  WeatherCache c = { (int16_t)s_weather_temp_f, (int16_t)s_weather_temp_c, (int16_t)s_weather_code, s_weather_ts };
  WeatherCache old;
  if (persist_read_data(WEATHER_KEY, &old, sizeof(old)) == (int)sizeof(old) &&
      old.temp_f == c.temp_f && old.temp_c == c.temp_c && old.code == c.code &&
      c.ts - old.ts < WEATHER_RESAVE_S) return;
  persist_write_data(WEATHER_KEY, &c, sizeof(c));
}

static void prv_load_weather(void) {
  WeatherCache c = { 0, 0, 0, 0 };
  if (persist_read_data(WEATHER_KEY, &c, sizeof(c)) != (int)sizeof(c) || c.ts <= 0) return;
  s_weather_temp_f = c.temp_f;
  s_weather_temp_c = c.temp_c;
  s_weather_code   = c.code;
  s_weather_ts     = c.ts;
}

// True if a usable set of solar times is cached, even if stale.
// Used for ring and info line display -- show plausible old data rather than
// going dark. Sunrise times drift only ~1min/day so missed days are negligible.
// "Usable" means the three times are in order: sunrise, then sunset, then tomorrow's sunrise. A tomorrow-only set
// (today's pair missing) would otherwise read as a zero-length day and show a false night and an empty solar ring.
static bool prv_solar_present(void) {
  return s_sunrise > 0 && s_sunset > s_sunrise && s_sunrise_tomorrow > s_sunset;
}

// Roll a cached sunrise/sunset window forward one day at a time until "tomorrow's sunrise"
// is in the future. Handles any number of days of stale data; drift is ~1min/day.
static void prv_solar_roll(time_t now_t, time_t *sunrise, time_t *sunset, time_t *sunrise_tomorrow) {
  while (now_t > *sunrise_tomorrow) {
    time_t day_dur    = *sunset - *sunrise;
    *sunrise          = *sunrise_tomorrow;
    *sunset           = *sunrise_tomorrow + day_dur;
    *sunrise_tomorrow = *sunrise_tomorrow + 86400;
  }
}

// ============================================================
// HELPERS
// ============================================================
static const char *get_day_name(int wday) {
  static const char *days[] = {
    "SUNDAY","MONDAY","TUESDAY","WEDNESDAY","THURSDAY","FRIDAY","SATURDAY"
  };
  return (wday >= 0 && wday < 7) ? days[wday] : "";
}

static const char *get_month_abbr(int mon) {
  static const char *months[] = {
    "JAN","FEB","MAR","APR","MAY","JUN",
    "JUL","AUG","SEP","OCT","NOV","DEC"
  };
  return (mon >= 0 && mon < 12) ? months[mon] : "";
}

static bool prv_overlay_visible(void) {
  return (s_settings.OverlayMode != OVERLAY_OFF) && s_show_overlay;
}

#if defined(PBL_HEALTH)
// Step count with thousands commas: "1234" -> "1,234", "1234567" -> "1,234,567".
// A day's steps never reach a million in practice, but the millions group is there so a strange
// reading still prints as a correct number rather than "1234,567".
static void prv_fmt_steps(char *buf, size_t len, int n) {
  if (n >= 1000000) {
    snprintf(buf, len, "%d,%03d,%03d", n / 1000000, (n / 1000) % 1000, n % 1000);
  } else if (n >= 1000) {
    snprintf(buf, len, "%d,%03d", n / 1000, n % 1000);
  } else {
    snprintf(buf, len, "%d", n);
  }
}
#endif

// Seconds of daylight left (by day) or until the next sunrise (by night). False when no sun times are cached.
static bool prv_light_left(int *secs, bool *is_day) {
  if (!prv_solar_present()) return false;
  time_t now_t = time(NULL);
  time_t a = s_sunrise, b = s_sunset, c = s_sunrise_tomorrow;
  prv_solar_roll(now_t, &a, &b, &c);
  int rem;
  *is_day = (now_t >= a && now_t < b);
  if (*is_day)        rem = (int)(b - now_t);   // daytime: until sunset
  else if (now_t < a) rem = (int)(a - now_t);   // before sunrise
  else                rem = (int)(c - now_t);   // after sunset: until tomorrow's sunrise
  *secs = (rem < 0) ? 0 : rem;
  return true;
}

// UV / AQI freshness: a reading older than ENV_MAX_AGE is hidden. Called every minute and whenever new data arrives.
static bool prv_env_fresh(time_t ts) {
  return ts > 0 && (time(NULL) - ts) <= ENV_MAX_AGE;
}

static void update_env_fresh(void) {
  s_uv_ok  = (s_uv_index >= 0) && prv_env_fresh(s_uv_ts);
  s_aqi_ok = (s_aqi      >= 0) && prv_env_fresh(s_aqi_ts);
}

#if defined(PBL_HEALTH)
// Steps today as a percentage of typical-by-now. -1 when there is nothing trustworthy to compare: no history
// (typical 0 or unavailable), or both numbers still under PACE_MIN_EXPECTED. Typical-by-now below that floor is
// measured against the floor instead (see PACE_MIN_EXPECTED).
static int prv_pace_pct(void) {
  if (s_steps_expected <= 0 || s_steps < 0) return -1;
  if (s_steps_expected < PACE_MIN_EXPECTED && s_steps < PACE_MIN_EXPECTED) return -1;
  int yardstick = (s_steps_expected < PACE_MIN_EXPECTED) ? PACE_MIN_EXPECTED : s_steps_expected;
  int pct = (s_steps * 100) / yardstick;
  return (pct > 999) ? 999 : pct;
}
#endif

#if defined(PBL_COLOR)
// Pace -> ring color. Brightest, boldest hue of each step of the spectrum:
//   <=30% red, <=60% orange, <=90% yellow, <=200% green (on pace / ahead),
//   <=400% blue, <=700% violet, beyond that magenta.
// Same thresholds as TallBoy's pace background.
static GColor prv_pace_color(int pct) {
  if (pct <= 30)  return GColorRed;          // #FF0000
  if (pct <= 60)  return GColorOrange;       // #FF5500
  if (pct <= 90)  return GColorYellow;       // #FFFF00
  if (pct <= 200) return GColorGreen;        // #00FF00
  if (pct <= 400) return GColorBlueMoon;     // #0055FF
  if (pct <= 700) return GColorVividViolet;  // #AA00FF
  return GColorMagenta;                      // #FF00FF
}
#endif


// Fill a triangle wedge from center outward -- the primitive for all tick marks.
static void draw_wedge(GContext *ctx, int cx, int cy, int radius,
                       int32_t a1, int32_t a2) {
  s_tri_pts[0] = GPoint(cx, cy);
  s_tri_pts[1] = GPoint(cx + radius * sin_lookup(a1) / TRIG_MAX_RATIO,
                        cy - radius * cos_lookup(a1) / TRIG_MAX_RATIO);
  s_tri_pts[2] = GPoint(cx + radius * sin_lookup(a2) / TRIG_MAX_RATIO,
                        cy - radius * cos_lookup(a2) / TRIG_MAX_RATIO);
  gpath_draw_filled(ctx, s_tri_path);
}

// Launch only: paints the background over the sector from a0 to a1 degrees (clockwise, 0 = 12 o'clock), from the
// centre out past the screen corners (`reach`), so ticks there don't show yet. One radial fill covers the whole
// sector. Triangles were tried first, but a filled path leaves out pixels along an edge, and the seams between them
// let thin radial slivers of tick through, worst near the centre (Sterling, 2026-12-28, on build 15: "when empty
// there are still some random dark radial slivers").
static void prv_cover_sector(GContext *ctx, int cx, int cy, int reach, GColor bg, int a0, int a1) {
  graphics_context_set_fill_color(ctx, bg);
  graphics_fill_radial(ctx, GRect(cx - reach, cy - reach, 2 * reach, 2 * reach), GOvalScaleModeFitCircle, reach,
                       DEG_TO_TRIGANGLE(a0), DEG_TO_TRIGANGLE(a1));
}

// ---- Drawing only what changed (launch fill frames) -------------------------------------------------------------
// One tick or slot, by its angles in degrees, in one color: a radial band on round screens, a wedge from the centre
// on rect ones, the same calls draw_layer's full drawing makes. TickGeo carries the shape of this frame's dial.
typedef struct {
  bool  round;
  GRect tick_rect;    // round: the band the ticks fill
  int   tick_thick;   // round: its thickness
  int   cx, cy, radius;   // rect: the wedges' centre and length
} TickGeo;

static void prv_tick_span(GContext *ctx, const TickGeo *tg, int a0, int a1, GColor c) {
  graphics_context_set_fill_color(ctx, c);
  if (tg->round) {
    graphics_fill_radial(ctx, tg->tick_rect, GOvalScaleModeFitCircle, tg->tick_thick,
                         DEG_TO_TRIGANGLE(a0), DEG_TO_TRIGANGLE(a1));
  } else {
    draw_wedge(ctx, tg->cx, tg->cy, tg->radius, DEG_TO_TRIGANGLE(a0), DEG_TO_TRIGANGLE(a1));
  }
}

// Minute tick i (0..59): 1 degree wide, at 3 + 2i + 5 * (i / 5), so groups of five with a 5-degree pad. On B&W rect
// screens a tick is 2 degrees (they touch), but no wider than its group (the group ends 9 degrees after it starts).
static void prv_tick_minute(GContext *ctx, const TickGeo *tg, int i, GColor c) {
  int a = 3 + 2 * i + 5 * (i / 5);
  int a1 = a + (tg->round ? 1 : PBL_IF_COLOR_ELSE(1, 2));
  int group_end = 3 + 15 * (i / 5) + 9;
  if (a1 > group_end) a1 = group_end;
  prv_tick_span(ctx, tg, a, a1, c);
}

// Hour unit u: in 12h mode a whole slot (slot u spans 183 + 15u .. +9 degrees); in 24h mode half a slot, an even unit
// the slot's first 3 degrees and an odd one its last 3. On color rect screens a 12h slot is followed by its 1-degree
// background cut, as in the full drawing.
static void prv_tick_hour(GContext *ctx, const TickGeo *tg, bool is_24h, int u, GColor c, GColor bg) {
  int slot = is_24h ? u / 2 : u;
  int a = 183 + 15 * slot;
  if (!is_24h)       prv_tick_span(ctx, tg, a, a + 9, c);
  else if (u % 2 == 0) prv_tick_span(ctx, tg, a, a + 3, c);
  else                 prv_tick_span(ctx, tg, a + 6, a + 9, c);
#if defined(PBL_COLOR)
  if (!tg->round && !is_24h) prv_tick_span(ctx, tg, a + 9, a + 10, bg);
#endif
}

// What the last launch frame drew, so the next one can draw only the difference. The screen keeps the last frame
// (the window background is clear, see "HOLD THE LAST FRAME"), so each fill frame of the launch only adds: ticks the
// unlit sweep has newly reached, ticks newly lit, and the tip moved on one; the ring is cheap and redrawn whole. Any
// redraw during the fill can do this, the system's own included, unless the time, the clock style or the face's size
// has changed or new settings came in (inbox_received); those, the circle and the launch's end draw the whole face.
typedef struct {
  bool valid;
  int  lit_m, lit_h;     // lit minutes and hour units drawn
  int  rev_m, rev_h;     // minutes and hour units the unlit sweep had reached
  int  minute, hour;     // the time they were drawn for
  bool is_24h;
  bool circle;           // the info circle was drawn over it
  int  w, h;             // the face's size (Quick View shrinks it on rect screens)
} IncrState;
static IncrState s_incr;
static bool      s_incr_drawing = false;   // the frame being drawn draws only the difference

// Fills `len` px of one half of the rect ring, a strip `t` px thick around the screen edge (see the rect ring in
// draw_layer). Each half is a path of three straight runs: half the bottom edge, one side and half the top edge,
// split at 12 and 6 o'clock with `gap` px each side of centre. `right` picks the half; `from_bottom` starts the
// path at 6 o'clock (battery, daylight and steps) instead of 12 (night, which runs from 12 down toward 6).
static void prv_ring_rect_run(GContext *ctx, int w, int h, int t, int gap, bool right, bool from_bottom, int len) {
  int cx     = w / 2;
  int half_w = cx - gap;
  int seg;
  // First run: along the bottom (or top) edge, from the centre gap outward.
  if (len <= 0) return;
  seg = (len < half_w) ? len : half_w;
  int y0 = from_bottom ? h - t : 0;
  graphics_fill_rect(ctx, GRect(right ? cx + gap : cx - gap - seg, y0, seg, t), 0, GCornerNone);
  len -= seg;
  // Second run: up (or down) the side.
  if (len <= 0) return;
  seg = (len < h) ? len : h;
  graphics_fill_rect(ctx, GRect(right ? w - t : 0, from_bottom ? h - seg : 0, t, seg), 0, GCornerNone);
  len -= seg;
  // Third run: along the opposite edge, from the corner back toward the centre gap.
  if (len <= 0) return;
  seg = (len < half_w) ? len : half_w;
  int y1 = from_bottom ? 0 : h - t;
  graphics_fill_rect(ctx, GRect(right ? cx + gap + half_w - seg : 0, y1, seg, t), 0, GCornerNone);
}

// ============================================================
// WEATHER CODE -> ICON TYPE  (WMO code mapping)
// ============================================================
static int weather_icon_for_code(int code) {
  if (code == 0)                              return 0; // clear
  if (code >= 1  && code <= 3)               return 1; // partly cloudy
  if (code >= 45 && code <= 48)              return 2; // fog
  if ((code >= 51 && code <= 67) ||
      (code >= 80 && code <= 82))            return 3; // rain
  if ((code >= 71 && code <= 77) ||
      (code >= 85 && code <= 86))            return 4; // snow
  if (code >= 95 && code <= 99)              return 5; // storm
  return 2;                                            // default: cloud
}

// ============================================================
// ICON DRAWING
// v2.5: TallBoy's icon set and spacing. Two tiers, same numbers as TallBoy's per-platform values:
//   small = 12px icon + 3px gap, Gothic 18 Bold   (TallBoy: UNIT 6 platforms)
//   large = 16px icon + 4px gap, Gothic 24 Bold   (TallBoy: UNIT 8 platforms)
// The icon sits at (text box top + ICON_DY): (LINE_H - ICON_W)/2 - ICON_V_ADJUST from TallBoy,
// i.e. 4 for small and 9 for large. Text boxes are TallBoy's INFO_LINE_H (20 / 28).
// ============================================================
#define SMALL_FONT_PAD  8     // line placement only (not the icon)
#define LARGE_FONT_PAD  10
#define SMALL_ICON_W    12
#define LARGE_ICON_W    16
#define SMALL_ICON_GAP  3
#define LARGE_ICON_GAP  4
#define SMALL_ICON_DY   4
#define LARGE_ICON_DY   9
#define SMALL_BOX_H     20
#define LARGE_BOX_H     28

static void draw_footprint(GContext *ctx, int fx, int fy, GColor col, bool large) {
  graphics_context_set_fill_color(ctx, col);
  if (large) {
    graphics_fill_rect(ctx, GRect(fx,   fy,   5, 8), 2, GCornersAll);
    graphics_fill_rect(ctx, GRect(fx+1, fy+7, 3, 5), 1, GCornersAll);
  } else {
    graphics_fill_rect(ctx, GRect(fx,   fy,   4, 6), 2, GCornersAll);
    graphics_fill_rect(ctx, GRect(fx+1, fy+5, 2, 4), 1, GCornersAll);
  }
}
static void draw_steps_icon(GContext *ctx, int ox, int oy, GColor col, bool large) {
  if (large) {
    draw_footprint(ctx, ox+10, oy+0, col, true);
    draw_footprint(ctx, ox+0,  oy+3, col, true);
  } else {
    draw_footprint(ctx, ox+7, oy+0, col, false);
    draw_footprint(ctx, ox+0, oy+3, col, false);
  }
}
#if defined(PBL_HEALTH)   // pace needs step data, so aplite (no Pebble Health) leaves the icon out
// Pace: a small gauge with its needle past the middle (Sterling asked for an icon of its own, 2026-12-10; until then
// pace borrowed the steps footprints). Drawn from pixel rows, '#' = ink, so the shape can be read straight off the
// source. TallBoy draws the same rows.
static const char *const s_pace_rows_small[] = {
  "....####....",
  "..##....##..",
  ".#........#.",
  ".#......#.#.",
  "#......#...#",
  "#.....#....#",
  "#...##.....#",
  "#...##.....#",
};
static const char *const s_pace_rows_large[] = {
  "....########....",
  "..##........##..",
  ".#............#.",
  ".#..........#.#.",
  "#..........#...#",
  "#.........#....#",
  "#........#.....#",
  "#.......#......#",
  "#.....###......#",
  "#.....###......#",
  "#.....###......#",
};
// Fills each run of '#' in the rows as one rectangle.
static void prv_draw_rows(GContext *ctx, int ox, int oy, const char *const *rows, int n_rows) {
  for (int y = 0; y < n_rows; y++) {
    const char *r = rows[y];
    for (int x = 0; r[x]; ) {
      if (r[x] != '#') { x++; continue; }
      int x0 = x;
      while (r[x] == '#') x++;
      graphics_fill_rect(ctx, GRect(ox + x0, oy + y, x - x0, 1), 0, GCornerNone);
    }
  }
}
static void draw_pace_icon(GContext *ctx, int ox, int oy, GColor col, bool large) {
  graphics_context_set_fill_color(ctx, col);
  if (large) prv_draw_rows(ctx, ox, oy + 3, s_pace_rows_large, ARRAY_LENGTH(s_pace_rows_large));
  else       prv_draw_rows(ctx, ox, oy + 2, s_pace_rows_small, ARRAY_LENGTH(s_pace_rows_small));
}
#endif
static void draw_battery_icon(GContext *ctx, int ox, int oy, GColor col, int pct, bool large) {
  graphics_context_set_fill_color(ctx, col);
  if (s_is_charging) {
    if (large) {
      graphics_fill_rect(ctx, GRect(ox+7,oy+0,5,1),0,GCornerNone); graphics_fill_rect(ctx, GRect(ox+6,oy+1,5,1),0,GCornerNone);
      graphics_fill_rect(ctx, GRect(ox+5,oy+2,5,1),0,GCornerNone); graphics_fill_rect(ctx, GRect(ox+4,oy+3,5,1),0,GCornerNone);
      graphics_fill_rect(ctx, GRect(ox+3,oy+4,5,1),0,GCornerNone); graphics_fill_rect(ctx, GRect(ox+1,oy+5,11,2),0,GCornerNone);
      graphics_fill_rect(ctx, GRect(ox+5,oy+7,5,1),0,GCornerNone); graphics_fill_rect(ctx, GRect(ox+4,oy+8,5,1),0,GCornerNone);
      graphics_fill_rect(ctx, GRect(ox+3,oy+9,5,1),0,GCornerNone); graphics_fill_rect(ctx, GRect(ox+2,oy+10,5,1),0,GCornerNone);
      graphics_fill_rect(ctx, GRect(ox+1,oy+11,5,1),0,GCornerNone);
    } else {
      graphics_fill_rect(ctx, GRect(ox+5,oy+0,4,1),0,GCornerNone); graphics_fill_rect(ctx, GRect(ox+4,oy+1,4,1),0,GCornerNone);
      graphics_fill_rect(ctx, GRect(ox+3,oy+2,4,1),0,GCornerNone); graphics_fill_rect(ctx, GRect(ox+1,oy+3,8,2),0,GCornerNone);
      graphics_fill_rect(ctx, GRect(ox+3,oy+5,4,1),0,GCornerNone); graphics_fill_rect(ctx, GRect(ox+2,oy+6,4,1),0,GCornerNone);
      graphics_fill_rect(ctx, GRect(ox+1,oy+7,4,1),0,GCornerNone);
    }
  } else {
    graphics_context_set_stroke_color(ctx, col); graphics_context_set_stroke_width(ctx, 1);
    if (large) {
      graphics_draw_rect(ctx, GRect(ox+1,oy+3,12,10));
      graphics_fill_rect(ctx, GRect(ox+13,oy+6,2,4),0,GCornerNone);
      int fw = (10*pct)/100; if (fw<1&&pct>0) fw=1;
      if (fw>0) graphics_fill_rect(ctx, GRect(ox+2,oy+4,fw,8),0,GCornerNone);
    } else {
      graphics_draw_rect(ctx, GRect(ox+1,oy+2,9,7));
      graphics_fill_rect(ctx, GRect(ox+10,oy+4,2,3),0,GCornerNone);
      int fw = (7*pct)/100; if (fw<1&&pct>0) fw=1;
      if (fw>0) graphics_fill_rect(ctx, GRect(ox+2,oy+3,fw,5),0,GCornerNone);
    }
  }
}
static void draw_bt_icon(GContext *ctx, int ox, int oy, GColor col, bool large) {
  graphics_context_set_stroke_color(ctx, col); graphics_context_set_stroke_width(ctx, 1);
  if (large) {
    graphics_draw_line(ctx, GPoint(ox+5,oy+1),  GPoint(ox+5,oy+14));
    graphics_draw_pixel(ctx, GPoint(ox+4,oy+5)); graphics_draw_pixel(ctx, GPoint(ox+3,oy+4)); graphics_draw_pixel(ctx, GPoint(ox+2,oy+3));
    graphics_draw_pixel(ctx, GPoint(ox+4,oy+10)); graphics_draw_pixel(ctx, GPoint(ox+3,oy+11)); graphics_draw_pixel(ctx, GPoint(ox+2,oy+12));
    graphics_draw_pixel(ctx, GPoint(ox+6,oy+2)); graphics_draw_pixel(ctx, GPoint(ox+7,oy+3)); graphics_draw_pixel(ctx, GPoint(ox+8,oy+4));
    graphics_draw_pixel(ctx, GPoint(ox+9,oy+5)); graphics_draw_pixel(ctx, GPoint(ox+8,oy+6)); graphics_draw_pixel(ctx, GPoint(ox+7,oy+7)); graphics_draw_pixel(ctx, GPoint(ox+6,oy+8));
    graphics_draw_pixel(ctx, GPoint(ox+6,oy+9)); graphics_draw_pixel(ctx, GPoint(ox+7,oy+10)); graphics_draw_pixel(ctx, GPoint(ox+8,oy+11));
    graphics_draw_pixel(ctx, GPoint(ox+9,oy+12)); graphics_draw_pixel(ctx, GPoint(ox+8,oy+13)); graphics_draw_pixel(ctx, GPoint(ox+7,oy+14));
  } else {
    graphics_draw_line(ctx, GPoint(ox+3,oy+0),  GPoint(ox+3,oy+10));
    graphics_draw_pixel(ctx, GPoint(ox+2,oy+3)); graphics_draw_pixel(ctx, GPoint(ox+1,oy+2));
    graphics_draw_pixel(ctx, GPoint(ox+2,oy+7)); graphics_draw_pixel(ctx, GPoint(ox+1,oy+8));
    graphics_draw_pixel(ctx, GPoint(ox+4,oy+1)); graphics_draw_pixel(ctx, GPoint(ox+5,oy+2)); graphics_draw_pixel(ctx, GPoint(ox+6,oy+3));
    graphics_draw_pixel(ctx, GPoint(ox+7,oy+4)); graphics_draw_pixel(ctx, GPoint(ox+6,oy+5)); graphics_draw_pixel(ctx, GPoint(ox+5,oy+6)); graphics_draw_pixel(ctx, GPoint(ox+4,oy+7));
    graphics_draw_pixel(ctx, GPoint(ox+5,oy+8)); graphics_draw_pixel(ctx, GPoint(ox+6,oy+9));
    graphics_draw_pixel(ctx, GPoint(ox+7,oy+10)); graphics_draw_pixel(ctx, GPoint(ox+6,oy+11));
  }
}
static void draw_heart_icon(GContext *ctx, int ox, int oy, GColor col, bool large) {
  graphics_context_set_fill_color(ctx, col);
  if (large) {
    int y = oy + 3;
    graphics_fill_rect(ctx,GRect(ox+1,y+0,4,2),1,GCornersTop); graphics_fill_rect(ctx,GRect(ox+9,y+0,4,2),1,GCornersTop);
    graphics_fill_rect(ctx,GRect(ox+0,y+1,5,1),0,GCornerNone); graphics_fill_rect(ctx,GRect(ox+9,y+1,4,1),0,GCornerNone);
    graphics_fill_rect(ctx,GRect(ox+0,y+2,6,1),0,GCornerNone); graphics_fill_rect(ctx,GRect(ox+8,y+2,5,1),0,GCornerNone);
    graphics_fill_rect(ctx,GRect(ox+0,y+3,13,1),0,GCornerNone); graphics_fill_rect(ctx,GRect(ox+1,y+4,11,1),0,GCornerNone);
    graphics_fill_rect(ctx,GRect(ox+2,y+5,9,1),0,GCornerNone); graphics_fill_rect(ctx,GRect(ox+3,y+6,7,1),0,GCornerNone);
    graphics_fill_rect(ctx,GRect(ox+4,y+7,5,1),0,GCornerNone); graphics_fill_rect(ctx,GRect(ox+5,y+8,3,1),0,GCornerNone);
    graphics_fill_rect(ctx,GRect(ox+6,y+9,1,1),0,GCornerNone);
  } else {
    int y = oy + 2;
    graphics_fill_rect(ctx,GRect(ox+1,y+0,3,2),1,GCornersTop); graphics_fill_rect(ctx,GRect(ox+7,y+0,3,2),1,GCornersTop);
    graphics_fill_rect(ctx,GRect(ox+0,y+1,4,1),0,GCornerNone); graphics_fill_rect(ctx,GRect(ox+7,y+1,3,1),0,GCornerNone);
    graphics_fill_rect(ctx,GRect(ox+0,y+2,10,1),0,GCornerNone); graphics_fill_rect(ctx,GRect(ox+1,y+3,8,1),0,GCornerNone);
    graphics_fill_rect(ctx,GRect(ox+2,y+4,6,1),0,GCornerNone); graphics_fill_rect(ctx,GRect(ox+3,y+5,4,1),0,GCornerNone);
    graphics_fill_rect(ctx,GRect(ox+4,y+6,2,1),0,GCornerNone); graphics_fill_rect(ctx,GRect(ox+5,y+7,1,1),0,GCornerNone);
  }
}
static void draw_calories_icon(GContext *ctx, int ox, int oy, GColor col, bool large) {
  graphics_context_set_fill_color(ctx, col);
  if (large) {
    graphics_fill_rect(ctx,GRect(ox+3,oy+10,10,5),2,GCornersBottom);
    graphics_fill_rect(ctx,GRect(ox+4,oy+6,8,5),0,GCornerNone);
    graphics_fill_rect(ctx,GRect(ox+5,oy+3,4,4),0,GCornerNone);
    graphics_fill_rect(ctx,GRect(ox+6,oy+1,2,3),0,GCornerNone);
  } else {
    graphics_fill_rect(ctx,GRect(ox+2,oy+7,8,4),2,GCornersBottom);
    graphics_fill_rect(ctx,GRect(ox+3,oy+4,6,4),0,GCornerNone);
    graphics_fill_rect(ctx,GRect(ox+4,oy+2,3,3),0,GCornerNone);
    graphics_fill_rect(ctx,GRect(ox+5,oy+1,1,2),0,GCornerNone);
  }
}
static void draw_sun_icon(GContext *ctx, int ox, int oy, GColor col, bool large) {
  int sz  = large ? 16 : 12;
  int icx = ox + sz/2, icy = oy + sz/2;
  int cr  = large ? 3 : 2;
  // Filled disc
  graphics_context_set_fill_color(ctx, col);
  graphics_fill_radial(ctx, GRect(icx-cr, icy-cr, cr*2, cr*2),
                        GOvalScaleModeFitCircle, (uint16_t)cr, 0, DEG_TO_TRIGANGLE(360));
  // Thin rays: stroke_width 1, all pointing directly away from center.
  // Diagonal rays: start near circle edge and extend outward along the true 45 degree diagonal.
  // top-right and bottom-left were previously mirrored -- now corrected.
  graphics_context_set_stroke_color(ctx, col); graphics_context_set_stroke_width(ctx, 1);
  if (large) {
    // Cardinal rays (3px)
    graphics_draw_line(ctx, GPoint(icx, oy+0),   GPoint(icx, oy+2));    // top
    graphics_draw_line(ctx, GPoint(icx, oy+13),  GPoint(icx, oy+15));   // bottom
    graphics_draw_line(ctx, GPoint(ox+0,  icy),  GPoint(ox+2,  icy));   // left
    graphics_draw_line(ctx, GPoint(ox+13, icy),  GPoint(ox+15, icy));   // right
    // Diagonal rays (3px): from near edge outward along each 45 degree axis
    graphics_draw_line(ctx, GPoint(ox+5, oy+5),  GPoint(ox+3, oy+3));   // top-left
    graphics_draw_line(ctx, GPoint(ox+11,oy+5),  GPoint(ox+13,oy+3));   // top-right
    graphics_draw_line(ctx, GPoint(ox+5, oy+11), GPoint(ox+3, oy+13));  // bottom-left
    graphics_draw_line(ctx, GPoint(ox+11,oy+11), GPoint(ox+13,oy+13));  // bottom-right
  } else {
    // Cardinal rays (2px)
    graphics_draw_line(ctx, GPoint(icx, oy+0),  GPoint(icx, oy+1));    // top
    graphics_draw_line(ctx, GPoint(icx, oy+10), GPoint(icx, oy+11));   // bottom
    graphics_draw_line(ctx, GPoint(ox+0, icy),  GPoint(ox+1, icy));    // left
    graphics_draw_line(ctx, GPoint(ox+10,icy),  GPoint(ox+11,icy));    // right
    // Diagonal rays (2px)
    graphics_draw_line(ctx, GPoint(ox+4, oy+4),  GPoint(ox+2, oy+2));  // top-left
    graphics_draw_line(ctx, GPoint(ox+8, oy+4),  GPoint(ox+10,oy+2));  // top-right
    graphics_draw_line(ctx, GPoint(ox+4, oy+8),  GPoint(ox+2, oy+10)); // bottom-left
    graphics_draw_line(ctx, GPoint(ox+8, oy+8),  GPoint(ox+10,oy+10)); // bottom-right
  }
}
static void draw_cloud_icon(GContext *ctx, int ox, int oy, GColor col, bool large) {
  graphics_context_set_fill_color(ctx, col);
  if (large) {
    graphics_fill_rect(ctx,GRect(ox+3,oy+4,5,1),0,GCornerNone); graphics_fill_rect(ctx,GRect(ox+4,oy+2,4,3),0,GCornerNone);
    graphics_fill_rect(ctx,GRect(ox+8,oy+3,5,2),0,GCornerNone);
    graphics_fill_rect(ctx,GRect(ox+1,oy+5,14,7),0,GCornerNone);
  } else {
    graphics_fill_rect(ctx,GRect(ox+2,oy+3,4,1),0,GCornerNone); graphics_fill_rect(ctx,GRect(ox+3,oy+2,3,2),0,GCornerNone);
    graphics_fill_rect(ctx,GRect(ox+6,oy+2,4,2),0,GCornerNone);
    graphics_fill_rect(ctx,GRect(ox+1,oy+4,10,5),0,GCornerNone);
  }
}
static void draw_partly_cloudy_icon(GContext *ctx, int ox, int oy, GColor col, bool large) {
  graphics_context_set_stroke_color(ctx, col); graphics_context_set_stroke_width(ctx, 1);
  if (large) {
    graphics_draw_circle(ctx, GPoint(ox+11,oy+4), 3);
    graphics_draw_pixel(ctx,GPoint(ox+11,oy+0)); graphics_draw_pixel(ctx,GPoint(ox+15,oy+4)); graphics_draw_pixel(ctx,GPoint(ox+11,oy+8));
    graphics_context_set_fill_color(ctx, col);
    graphics_fill_rect(ctx,GRect(ox+2,oy+6,4,1),0,GCornerNone); graphics_fill_rect(ctx,GRect(ox+6,oy+6,3,1),0,GCornerNone);
    graphics_fill_rect(ctx,GRect(ox+1,oy+7,10,6),0,GCornerNone);
  } else {
    graphics_draw_circle(ctx, GPoint(ox+8,oy+3), 2);
    graphics_draw_pixel(ctx,GPoint(ox+8,oy+0)); graphics_draw_pixel(ctx,GPoint(ox+11,oy+3)); graphics_draw_pixel(ctx,GPoint(ox+8,oy+6));
    graphics_context_set_fill_color(ctx, col);
    graphics_fill_rect(ctx,GRect(ox+1,oy+5,3,1),0,GCornerNone); graphics_fill_rect(ctx,GRect(ox+4,oy+5,2,1),0,GCornerNone);
    graphics_fill_rect(ctx,GRect(ox+0,oy+6,7,4),0,GCornerNone);
  }
}
static void draw_rain_icon(GContext *ctx, int ox, int oy, GColor col, bool large) {
  draw_cloud_icon(ctx,ox,oy,col,large);
  graphics_context_set_stroke_color(ctx,col); graphics_context_set_stroke_width(ctx,1);
  if (large) {
    graphics_draw_pixel(ctx,GPoint(ox+3,oy+13)); graphics_draw_pixel(ctx,GPoint(ox+3,oy+15));
    graphics_draw_pixel(ctx,GPoint(ox+8,oy+13)); graphics_draw_pixel(ctx,GPoint(ox+8,oy+15));
    graphics_draw_pixel(ctx,GPoint(ox+13,oy+13)); graphics_draw_pixel(ctx,GPoint(ox+13,oy+15));
  } else {
    graphics_draw_pixel(ctx,GPoint(ox+2,oy+10)); graphics_draw_pixel(ctx,GPoint(ox+2,oy+12));
    graphics_draw_pixel(ctx,GPoint(ox+6,oy+10)); graphics_draw_pixel(ctx,GPoint(ox+6,oy+12));
    graphics_draw_pixel(ctx,GPoint(ox+10,oy+10)); graphics_draw_pixel(ctx,GPoint(ox+10,oy+12));
  }
}
static void draw_snow_icon(GContext *ctx, int ox, int oy, GColor col, bool large) {
  graphics_context_set_stroke_color(ctx,col); graphics_context_set_stroke_width(ctx,1);
  int sz = large ? 16 : 12, c = sz/2;
  graphics_draw_line(ctx,GPoint(ox+1,oy+c),GPoint(ox+sz-2,oy+c));
  graphics_draw_line(ctx,GPoint(ox+c,oy+1),GPoint(ox+c,oy+sz-2));
  graphics_draw_line(ctx,GPoint(ox+2,oy+2),GPoint(ox+sz-3,oy+sz-3));
  graphics_draw_line(ctx,GPoint(ox+sz-3,oy+2),GPoint(ox+2,oy+sz-3));
}
static void draw_storm_icon(GContext *ctx, int ox, int oy, GColor col, bool large) {
  draw_cloud_icon(ctx,ox,oy,col,large);
  graphics_context_set_stroke_color(ctx,col); graphics_context_set_stroke_width(ctx,1);
  if (large) {
    graphics_draw_pixel(ctx,GPoint(ox+8,oy+12)); graphics_draw_pixel(ctx,GPoint(ox+8,oy+13));
    graphics_draw_pixel(ctx,GPoint(ox+7,oy+13)); graphics_draw_pixel(ctx,GPoint(ox+7,oy+14));
    graphics_draw_pixel(ctx,GPoint(ox+9,oy+14)); graphics_draw_pixel(ctx,GPoint(ox+9,oy+15));
    graphics_draw_pixel(ctx,GPoint(ox+8,oy+15));
  } else {
    graphics_draw_pixel(ctx,GPoint(ox+6,oy+9));  graphics_draw_pixel(ctx,GPoint(ox+6,oy+10));
    graphics_draw_pixel(ctx,GPoint(ox+5,oy+10)); graphics_draw_pixel(ctx,GPoint(ox+5,oy+11));
    graphics_draw_pixel(ctx,GPoint(ox+7,oy+11));
  }
}
static void draw_haze_icon(GContext *ctx, int ox, int oy, GColor col, bool large) {
  // Three horizontal wavy lines representing hazy/polluted air
  graphics_context_set_stroke_color(ctx, col); graphics_context_set_stroke_width(ctx, 1);
  if (large) {
    graphics_draw_line(ctx, GPoint(ox+1, oy+4),  GPoint(ox+6, oy+4));
    graphics_draw_line(ctx, GPoint(ox+7, oy+5),  GPoint(ox+8, oy+5));
    graphics_draw_line(ctx, GPoint(ox+9, oy+4),  GPoint(ox+14,oy+4));
    graphics_draw_line(ctx, GPoint(ox+1, oy+8),  GPoint(ox+6, oy+8));
    graphics_draw_line(ctx, GPoint(ox+7, oy+9),  GPoint(ox+8, oy+9));
    graphics_draw_line(ctx, GPoint(ox+9, oy+8),  GPoint(ox+14,oy+8));
    graphics_draw_line(ctx, GPoint(ox+1, oy+12), GPoint(ox+6, oy+12));
    graphics_draw_line(ctx, GPoint(ox+7, oy+11), GPoint(ox+8, oy+11));
    graphics_draw_line(ctx, GPoint(ox+9, oy+12), GPoint(ox+14,oy+12));
  } else {
    graphics_draw_line(ctx, GPoint(ox+1, oy+3),  GPoint(ox+4, oy+3));
    graphics_draw_line(ctx, GPoint(ox+5, oy+4),  GPoint(ox+6, oy+4));
    graphics_draw_line(ctx, GPoint(ox+7, oy+3),  GPoint(ox+10,oy+3));
    graphics_draw_line(ctx, GPoint(ox+1, oy+6),  GPoint(ox+4, oy+6));
    graphics_draw_line(ctx, GPoint(ox+5, oy+7),  GPoint(ox+6, oy+7));
    graphics_draw_line(ctx, GPoint(ox+7, oy+6),  GPoint(ox+10,oy+6));
    graphics_draw_line(ctx, GPoint(ox+1, oy+9),  GPoint(ox+4, oy+9));
    graphics_draw_line(ctx, GPoint(ox+5, oy+8),  GPoint(ox+6, oy+8));
    graphics_draw_line(ctx, GPoint(ox+7, oy+9),  GPoint(ox+10,oy+9));
  }
}
// Moon (TallBoy's): a filled disc with an offset disc in the background color cut out of it, leaving a crescent.
// Marks "light left" between sunset and sunrise, so the line reads as time until sunrise.
static void draw_moon_icon(GContext *ctx, int ox, int oy, GColor col, GColor bg, bool large) {
  int sz = large ? 16 : 12;
  int r  = sz / 2 - 1;
  GPoint c = GPoint(ox + sz / 2, oy + sz / 2);
  graphics_context_set_fill_color(ctx, col);
  graphics_fill_circle(ctx, c, r);
  graphics_context_set_fill_color(ctx, bg);
  graphics_fill_circle(ctx, GPoint(c.x + r / 2 + 1, c.y - r / 2), r - 1);
}
static void draw_weather_icon(GContext *ctx, int ox, int oy, GColor col, int type, bool large) {
  switch (type) {
    case 0: draw_sun_icon(ctx, ox, oy, col, large);           break;
    case 1: draw_partly_cloudy_icon(ctx, ox, oy, col, large); break;
    case 2: draw_cloud_icon(ctx, ox, oy, col, large);         break;
    case 3: draw_rain_icon(ctx, ox, oy, col, large);          break;
    case 4: draw_snow_icon(ctx, ox, oy, col, large);          break;
    case 5: draw_storm_icon(ctx, ox, oy, col, large);         break;
    default: draw_cloud_icon(ctx, ox, oy, col, large);        break;
  }
}

// ============================================================
// INFO LINE DEBUG RULERS
// ============================================================
// ------------------------------------------------------------
// DEBUG LINES (build-time only; remove the #define to ship)
// Uncomment `#define DEBUG_FIELDS 1` (or 2) near the top of this file. Every info line then becomes a
// ruler: a colored box exactly the size of the line's text box, a left-aligned ruler string that is
// simply cut off at the box edge (no ellipsis), 10px ticks along the box bottom (taller every 50px),
// and two marks at the overlay circle's usable width at that line (the narrowest point of the box).
// Numbers go to the app log: "DBG y=.. box=WxH chord=.. icon_text=..". icon_text is the chord minus
// the icon and its gap, i.e. the pixel budget for a line that has an icon.
//   DEBUG_FIELDS 1: four lines (two above + two below the time)  -- the tight stacked layout
//   DEBUG_FIELDS 2: one line above + one below the time           -- the roomier single layout
// Change the overlay size in the config page to measure Small / Medium / Large.
// ------------------------------------------------------------
static int prv_isqrt(int n) {
  int r = 0;
  while ((r + 1) * (r + 1) <= n) r++;
  return r;
}

#ifdef DEBUG_FIELDS
static int s_dbg_cy  = 0;
static int s_dbg_r   = 0;
static int s_dbg_row = 0;

static void draw_debug_line(GContext *ctx, int y, int w, int cx, bool large) {
  GFont font = large ? fonts_get_system_font(FONT_KEY_GOTHIC_24_BOLD)
                     : fonts_get_system_font(FONT_KEY_GOTHIC_18_BOLD);
  int box_h    = large ? LARGE_BOX_H   : SMALL_BOX_H;
  int icon_w   = large ? LARGE_ICON_W  : SMALL_ICON_W;
  int icon_gap = large ? LARGE_ICON_GAP : SMALL_ICON_GAP;

  int row  = s_dbg_row++;
  bool odd = (row % 2) != 0;
  GTextAlignment align = GTextAlignmentLeft;
  const char *align_name = "L";
#ifdef DEBUG_ALIGN
  // Draw order is f2, f1, f3, f4. On screen top to bottom that is: row 1 (outer top, spaced, right), row 0 (inner top,
  // unspaced, right), row 2 (inner bottom, unspaced, center), row 3 (outer bottom, spaced, center).
  if (row % 4 < 2) { align = GTextAlignmentRight;  align_name = "R"; }
  else             { align = GTextAlignmentCenter; align_name = "C"; }
#endif
  graphics_context_set_fill_color(ctx, odd ? PBL_IF_COLOR_ELSE(GColorCyan, GColorLightGray)
                                           : PBL_IF_COLOR_ELSE(GColorChromeYellow, GColorWhite));
  graphics_fill_rect(ctx, GRect(0, y, w, box_h), 0, GCornerNone);

  // Ruler: digits, with a letter marking each full ten characters so the count is unambiguous.
  // Rows alternate: yellow/white rows = no spaces (pure character cut); cyan/gray rows = a space after
  // every 5th/10th character, to test whether GTextOverflowModeFill wraps at a space (a wrapped second
  // line, or a whole word vanishing, would show up here).
  graphics_context_set_text_color(ctx, GColorBlack);
  graphics_draw_text(ctx, odd ? "12345 6789A 12345 6789B 12345 6789C 12345 6789D 12345 6789E 12345 6789F"
                              : "123456789A123456789B123456789C123456789D123456789E", font,
    GRect(0, y, w, box_h), GTextOverflowModeFill, align, NULL);

  // Pixel ruler along the bottom edge of the box.
  graphics_context_set_stroke_color(ctx, GColorBlack);
  graphics_context_set_stroke_width(ctx, 1);
  for (int x = 0; x < w; x += 10) {
    int len = (x % 50 == 0) ? 6 : 3;
    graphics_draw_line(ctx, GPoint(x, y + box_h - 1), GPoint(x, y + box_h - 1 - len));
  }

  // Usable width inside the overlay circle: measured at the box edge farthest from center.
  int top_d = y - s_dbg_cy;            if (top_d < 0) top_d = -top_d;
  int bot_d = y + box_h - s_dbg_cy;    if (bot_d < 0) bot_d = -bot_d;
  int far_d = (top_d > bot_d) ? top_d : bot_d;
  int c2    = s_dbg_r * s_dbg_r - far_d * far_d;
  int half  = (c2 > 0) ? prv_isqrt(c2) : 0;
  graphics_context_set_stroke_color(ctx, PBL_IF_COLOR_ELSE(GColorRed, GColorBlack));
  graphics_draw_line(ctx, GPoint(cx - half, y), GPoint(cx - half, y + box_h - 1));
  graphics_draw_line(ctx, GPoint(cx + half, y), GPoint(cx + half, y + box_h - 1));

  int chord = 2 * half + 1;
  APP_LOG(APP_LOG_LEVEL_INFO, "DBG y=%d box=%dx%d chord=%d icon_text=%d align=%s",
          y, w, box_h, chord, chord - icon_w - icon_gap, align_name);
}
#endif

// Width in px the overlay circle allows for a text line whose text box top is `y`. Measured at the farthest corner of the
// digit/cap ink inside the box (rows 7..17 of a 20px box with Gothic 18, rows 10..23 of a 28px box with Gothic 24 -- measured
// on device 2026-11-07), because the glyphs sit low in the box. Inner/outer and top/bottom slots fall out of the geometry.
static int prv_slot_budget(int cy, int r, int y, bool large) {
  int a  = large ? 10 : 7;
  int b  = large ? 23 : 17;
  int d1 = y + a - cy;  if (d1 < 0) d1 = -d1;
  int d2 = y + b - cy;  if (d2 < 0) d2 = -d2;
  int d  = (d1 > d2) ? d1 : d2;
  int c2 = r * r - d * d;
  return (c2 > 0) ? (2 * prv_isqrt(c2) + 1 - INFO_FIT_MARGIN) : 0;
}

// Fit test and placement both use this measure (the widest single line, no wrapping).
static int prv_text_w(const char *text, GFont font) {
  return graphics_text_layout_get_content_size(text, font, GRect(0, 0, 400, 40),
                                               GTextOverflowModeFill, GTextAlignmentLeft).w;
}

// ============================================================
// INFO LINE TEXT: FORMS  (v2.4; the option list and the forms are shared with TallBoy v3.71)
// ============================================================
// prv_field_forms() writes up to INFO_FORMS_MAX versions of an option's text, longest first, packed back to back with
// a '\0' after each. draw_info_line() draws the first that fits. The texts keep Radium's look: capital dates and units
// joined to their number ("SEP 30", "420cal", "72bpm"); TallBoy writes the same values in its own style.
#define INFO_FORMS_MAX  4
#define INFO_FORMS_BUF  72   // the longest set (temp · UV · AQI and its fallbacks) is about 50 bytes
#define INFO_FORM_LEN   40   // the longest single form, with its terminator
#define DOT             " \xc2\xb7 "   // middle dot between the parts of a combo (UTF-8; both Gothic fonts have it)

typedef struct { char buf[INFO_FORMS_BUF]; int used; int n; } FormBuf;

// Add one form. An empty form, one identical to the form before it, or one that would overflow is skipped.
static void prv_form_add(FormBuf *fb, const char *text) {
  int len = (int)strlen(text);
  if (fb->n >= INFO_FORMS_MAX || len == 0 || fb->used + len + 1 > INFO_FORMS_BUF) return;
  if (fb->n > 0) {
    const char *prev = fb->buf + fb->used - 1;   // the previous form starts after the previous terminator
    while (prev > fb->buf && prev[-1] != '\0') prev--;
    if (strcmp(prev, text) == 0) return;
  }
  memcpy(fb->buf + fb->used, text, len + 1);
  fb->used += len + 1;
  fb->n++;
}
// FORM(fb, "%dcal", n): format one form and add it.
#define FORM(fb, ...) do { char f_[INFO_FORM_LEN]; snprintf(f_, sizeof(f_), __VA_ARGS__); \
                           prv_form_add((fb), f_); } while (0)

// The icon drawn in front of a line's text. ICON_WEATHER and ICON_BATTERY read the current weather / charge.
typedef enum { ICON_NONE, ICON_STEPS, ICON_FLAME, ICON_HEART, ICON_SUN, ICON_MOON, ICON_WEATHER, ICON_HAZE,
               ICON_BATTERY, ICON_PACE } InfoIcon;

// What prv_field_forms() found: forms to draw, missing or stale data (drawn as a centered "--", as Radium always has),
// or nothing at all (no option, an unknown ID, or the Bluetooth line while connected).
typedef enum { LINE_BLANK, LINE_NODATA, LINE_TEXT } LineKind;

#if defined(PBL_HEALTH)
// "12,345", and the compact "950" / "4.2k" / "12k" for the shortest forms.
static void prv_fmt_k(char *buf, size_t len, int n) {
  if (n < 1000)       snprintf(buf, len, "%d", n);
  else if (n < 10000) snprintf(buf, len, "%d.%dk", n / 1000, (n % 1000) / 100);
  else                snprintf(buf, len, "%dk", n / 1000);
}
#endif

// A clock time for the sun lines, following the watch's 12/24h setting like the big time does (the face never
// forces either). 12h: "6:23am", or "6:23a" when short_ampm. 24h: "06:23" and "18:23" (short_ampm has nothing to
// shorten). Before 2026-12-07 sun times were always 12-hour.
static void prv_fmt_clock(char *buf, size_t len, time_t when, bool short_ampm) {
  struct tm *lt = localtime(&when);
  if (clock_is_24h_style()) { snprintf(buf, len, "%02d:%02d", lt->tm_hour, lt->tm_min); return; }
  int h = lt->tm_hour % 12; if (h == 0) h = 12;
  const char *ap = (lt->tm_hour >= 12) ? (short_ampm ? "p" : "pm") : (short_ampm ? "a" : "am");
  snprintf(buf, len, "%d:%02d%s", h, lt->tm_min, ap);
}

#if defined(PBL_HEALTH)
static void prv_fmt_dist(char *buf, size_t len) {
  int tenths = s_info.DistKm ? (s_distance_m * 10) / 1000 : (s_distance_m * 10) / 1609;
  snprintf(buf, len, "%d.%d%s", tenths / 10, tenths % 10, s_info.DistKm ? "km" : "mi");
}
#endif

// WMO weather code -> a short word for the weather option (TallBoy uses the same table).
// The codes are grouped, not continuous, so each group is named on its own: 80-82 are rain SHOWERS and 85-86 snow
// showers, not storms; only 95-99 are thunderstorms. Codes outside these groups show no word.
static const char *prv_weather_word(int code) {
  if (code == 0)                return "clear";
  if (code == 1 || code == 2)   return "partly cloudy";
  if (code == 3)                return "cloudy";           // overcast
  if (code == 45 || code == 48) return "foggy";
  if (code >= 51 && code <= 67) return "rainy";            // drizzle, rain, freezing rain
  if (code >= 71 && code <= 77) return "snowy";            // snow, snow grains
  if (code >= 80 && code <= 82) return "rainy";            // rain showers
  if (code >= 85 && code <= 86) return "snowy";            // snow showers
  if (code >= 95 && code <= 99) return "stormy";           // thunderstorm, with or without hail
  return NULL;
}

// Writes the forms of one option, longest first, and picks its icon. Combos end with their first value alone, so a
// combo on a narrow line still shows something useful. Philosophy: hide > mislead (stale UV/AQI reads "--").
static LineKind prv_field_forms(FormBuf *fb, int field, InfoIcon *icon) {
  const struct tm *t = &s_now_tm;
  int  temp      = s_info.TempC ? s_weather_temp_c : s_weather_temp_f;
  char unit      = s_info.TempC ? 'C' : 'F';
  bool have_temp = (s_weather_temp_f != INT_MIN) && prv_env_fresh(s_weather_ts);   // none yet, or over 3h old
  // Scratch for the parts of a form. Static, not on the stack: the app's stack is small, and draw_layer -> draw_info
  // -> the firmware's text layout went past its end on the Time Round and Time (emulator hard fault, 2026-12-28).
  // Nothing here is reentrant; each call copies what it keeps into fb.
  static char a[16], b[16], c[16], d[16];
  int  secs;
  bool is_day;
  *icon = ICON_NONE;

  switch (field) {
    // ---- Time & date ----
    case FIELD_DAY:
      FORM(fb, "%s", get_day_name(t->tm_wday));
      FORM(fb, "%s", s_short_days[t->tm_wday]);
      return LINE_TEXT;
    case FIELD_DATE:
      FORM(fb, "%s %02d", get_month_abbr(t->tm_mon), t->tm_mday);
      return LINE_TEXT;
    case FIELD_DAY_DATE:
      FORM(fb, "%s %s %02d", s_short_days[t->tm_wday], get_month_abbr(t->tm_mon), t->tm_mday);
      FORM(fb, "%s %02d", s_short_days[t->tm_wday], t->tm_mday);
      return LINE_TEXT;
    case FIELD_DAY_DATE_TEMP:   // day & date · temperature; the day & date alone without a fresh reading
      if (have_temp) {
        FORM(fb, "%s %s %02d" DOT "%d%c", s_short_days[t->tm_wday], get_month_abbr(t->tm_mon), t->tm_mday, temp, unit);
        FORM(fb, "%s %02d" DOT "%d%c", s_short_days[t->tm_wday], t->tm_mday, temp, unit);
      }
      FORM(fb, "%s %s %02d", s_short_days[t->tm_wday], get_month_abbr(t->tm_mon), t->tm_mday);
      FORM(fb, "%s %02d", s_short_days[t->tm_wday], t->tm_mday);
      return LINE_TEXT;

    // ---- Weather & air (temperature options share one path; each adds its own longer forms) ----
    case FIELD_TEMP:
    case FIELD_WEATHER:
    case FIELD_TEMP_UV:
    case FIELD_TEMP_UV_AQI: {
      if (!have_temp) return LINE_NODATA;
      *icon = ICON_WEATHER;
      const char *word = prv_weather_word(s_weather_code);
      if (field == FIELD_WEATHER && word) FORM(fb, "%d%c, %s", temp, unit, word);
      if (field == FIELD_TEMP_UV_AQI && s_uv_ok && s_aqi_ok)
        FORM(fb, "%d%c" DOT "UV %d" DOT "AQI %d", temp, unit, s_uv_index, s_aqi);
      if ((field == FIELD_TEMP_UV || field == FIELD_TEMP_UV_AQI) && s_uv_ok)
        FORM(fb, "%d%c" DOT "UV %d", temp, unit, s_uv_index);
      else if (field == FIELD_TEMP_UV_AQI && s_aqi_ok)
        FORM(fb, "%d%c" DOT "AQI %d", temp, unit, s_aqi);
      FORM(fb, "%d%c", temp, unit);
      return LINE_TEXT; }
    case FIELD_UV:
      if (!s_uv_ok) return LINE_NODATA;
      *icon = ICON_SUN;
      FORM(fb, "UV %d", s_uv_index);
      return LINE_TEXT;
    case FIELD_AQI:
      if (!s_aqi_ok) return LINE_NODATA;
      *icon = ICON_HAZE;
      FORM(fb, "AQI %d", s_aqi);
      return LINE_TEXT;

    // ---- Sun & light ----
    case FIELD_SUNRISE:
    case FIELD_SUNSET: {
      if (s_sunrise == 0) return LINE_NODATA;
      time_t when = (field == FIELD_SUNRISE) ? s_sunrise : s_sunset;
      *icon = ICON_SUN;
      prv_fmt_clock(a, sizeof(a), when, false);
      prv_fmt_clock(b, sizeof(b), when, true);
      FORM(fb, "%s", a);
      FORM(fb, "%s", b);
      return LINE_TEXT; }
    case FIELD_SUN_TIMES:
      if (s_sunrise == 0) return LINE_NODATA;
      *icon = ICON_SUN;
      prv_fmt_clock(a, sizeof(a), s_sunrise, false);  prv_fmt_clock(b, sizeof(b), s_sunset, false);
      prv_fmt_clock(c, sizeof(c), s_sunrise, true);   prv_fmt_clock(d, sizeof(d), s_sunset, true);
      FORM(fb, "%s" DOT "%s", a, b);
      FORM(fb, "%s" DOT "%s", c, d);
      FORM(fb, "%s", c);
      return LINE_TEXT;
    case FIELD_DAYLIGHT:
      if (s_sunrise == 0 || s_sunset <= s_sunrise) return LINE_NODATA;
      *icon = ICON_SUN;
      secs = (int)(s_sunset - s_sunrise);
      FORM(fb, "%dh%02dm daylight", secs / 3600, (secs % 3600) / 60);   // tells day length from light left
      FORM(fb, "%dh%02dm", secs / 3600, (secs % 3600) / 60);
      return LINE_TEXT;
    case FIELD_LIGHT_LEFT:
      if (!prv_light_left(&secs, &is_day)) return LINE_NODATA;
      *icon = is_day ? ICON_SUN : ICON_MOON;
      FORM(fb, is_day ? "%dh%02dm daylight left" : "%dh%02dm til sunrise", secs / 3600, (secs % 3600) / 60);
      FORM(fb, "%dh%02dm left", secs / 3600, (secs % 3600) / 60);
      FORM(fb, "%dh%02dm", secs / 3600, (secs % 3600) / 60);
      return LINE_TEXT;
    case FIELD_UV_LIGHT:
      if (!s_uv_ok) return LINE_NODATA;
      *icon = ICON_SUN;
      if (prv_light_left(&secs, &is_day)) FORM(fb, "UV %d" DOT "%dh%02dm", s_uv_index, secs / 3600, (secs % 3600) / 60);
      FORM(fb, "UV %d", s_uv_index);
      return LINE_TEXT;

    // ---- Device ----
    case FIELD_BATTERY:
      *icon = ICON_BATTERY;
      FORM(fb, "%d%%", s_battery);
      return LINE_TEXT;
    case FIELD_BATT_BT:
      *icon = ICON_BATTERY;
      if (!s_bt_connected) FORM(fb, "%d%%" DOT "no bt", s_battery);
      FORM(fb, "%d%%", s_battery);
      return LINE_TEXT;

#if defined(PBL_HEALTH)
    // ---- Activity ----
    case FIELD_STEPS:
      if (s_steps < 0) return LINE_NODATA;
      *icon = ICON_STEPS;
      prv_fmt_steps(a, sizeof(a), s_steps);
      FORM(fb, "%s", a);
      return LINE_TEXT;
    case FIELD_DISTANCE:
      if (s_distance_m < 0) return LINE_NODATA;
      *icon = ICON_STEPS;
      prv_fmt_dist(a, sizeof(a));
      FORM(fb, "%s", a);
      return LINE_TEXT;
    case FIELD_TYPICAL:
      if (s_steps_expected < PACE_MIN_EXPECTED) return LINE_NODATA;
      *icon = ICON_STEPS;
      prv_fmt_steps(a, sizeof(a), s_steps_expected);  prv_fmt_k(b, sizeof(b), s_steps_expected);
      FORM(fb, "typ %s", a);
      FORM(fb, "typ %s", b);
      return LINE_TEXT;
    case FIELD_PACE:
      if (prv_pace_pct() < 0) return LINE_NODATA;
      *icon = ICON_PACE;
      FORM(fb, "%d%%", prv_pace_pct());
      return LINE_TEXT;
    case FIELD_TYPICAL_DAY:
      if (s_steps_typical_day <= 0) return LINE_NODATA;
      *icon = ICON_STEPS;
      prv_fmt_steps(a, sizeof(a), s_steps_typical_day);  prv_fmt_k(b, sizeof(b), s_steps_typical_day);
      FORM(fb, "typ day %s", a);
      FORM(fb, "day %s", a);
      FORM(fb, "day %s", b);
      return LINE_TEXT;
    case FIELD_STEPS_DIST:
      if (s_steps < 0) return LINE_NODATA;
      *icon = ICON_STEPS;
      prv_fmt_steps(a, sizeof(a), s_steps);  prv_fmt_dist(b, sizeof(b));
      if (s_distance_m > 0) FORM(fb, "%s" DOT "%s", a, b);
      FORM(fb, "%s", a);
      return LINE_TEXT;
    case FIELD_STEPS_PACE:      // steps · pace %; the steps alone until there is a pace
      if (s_steps < 0) return LINE_NODATA;
      *icon = ICON_STEPS;   // a combo takes the icon of its first value
      prv_fmt_steps(a, sizeof(a), s_steps);
      if (prv_pace_pct() >= 0) FORM(fb, "%s" DOT "%d%%", a, prv_pace_pct());
      FORM(fb, "%s", a);
      return LINE_TEXT;
    case FIELD_STEPS_TYPICAL:
      if (s_steps < 0) return LINE_NODATA;
      *icon = ICON_STEPS;
      prv_fmt_steps(a, sizeof(a), s_steps);
      if (s_steps_expected >= PACE_MIN_EXPECTED) {
        prv_fmt_steps(b, sizeof(b), s_steps_expected);  prv_fmt_k(c, sizeof(c), s_steps_expected);
        FORM(fb, "%s" DOT "typ %s", a, b);
        FORM(fb, "%s" DOT "typ %s", a, c);
      }
      FORM(fb, "%s", a);
      return LINE_TEXT;
    case FIELD_TYPICAL_PACE:
      if (prv_pace_pct() < 0) return LINE_NODATA;
      *icon = ICON_STEPS;
      prv_fmt_steps(a, sizeof(a), s_steps_expected);  prv_fmt_k(b, sizeof(b), s_steps_expected);
      FORM(fb, "typ %s" DOT "%d%%", a, prv_pace_pct());
      FORM(fb, "typ %s" DOT "%d%%", b, prv_pace_pct());
      FORM(fb, "%d%%", prv_pace_pct());
      return LINE_TEXT;

    case FIELD_CALORIES:
      if (s_calories < 0) return LINE_NODATA;
      *icon = ICON_FLAME;
      FORM(fb, "%dcal", s_calories);
      return LINE_TEXT;
    case FIELD_CAL_TOTAL:   // either part missing would make half a total look whole
      if (s_calories < 0 || s_calories_resting < 0) return LINE_NODATA;
      if (s_calories + s_calories_resting <= 0) return LINE_NODATA;
      *icon = ICON_FLAME;
      FORM(fb, "%dcal", s_calories + s_calories_resting);
      return LINE_TEXT;
    case FIELD_CAL_SPLIT:
      if (s_calories < 0 || s_calories_resting < 0) return LINE_NODATA;
      if (s_calories + s_calories_resting <= 0) return LINE_NODATA;
      *icon = ICON_FLAME;
      if (s_calories_resting > 0) FORM(fb, "%d + %dcal", s_calories, s_calories_resting);
      FORM(fb, "%dcal", s_calories + s_calories_resting);
      return LINE_TEXT;

    // ---- Body ----
    case FIELD_HEART_RATE:
      *icon = ICON_HEART;
      if (s_heart_rate > 0) FORM(fb, "%dbpm", s_heart_rate);
      else                  FORM(fb, "--");   // no reading (yet): the heart stays so the line keeps its place
      return LINE_TEXT;
    case FIELD_CAL_HEART:
      if (s_calories < 0) {   // no calorie data: the heart rate alone, or "--" if there is none either
        if (s_heart_rate <= 0) return LINE_NODATA;
        *icon = ICON_HEART;
        FORM(fb, "%dbpm", s_heart_rate);
        return LINE_TEXT;
      }
      *icon = ICON_FLAME;
      if (s_heart_rate > 0) FORM(fb, "%dcal" DOT "%dbpm", s_calories, s_heart_rate);
      FORM(fb, "%dcal", s_calories);
      return LINE_TEXT;
    case FIELD_SLEEP:
      if (s_sleep_seconds <= 0) return LINE_NODATA;
      FORM(fb, "Zz %dh%02dm", s_sleep_seconds / 3600, (s_sleep_seconds % 3600) / 60);
      return LINE_TEXT;
#else
    // Health options on a watch without Pebble Health (aplite). The config page does not offer them there.
    case FIELD_STEPS: case FIELD_DISTANCE: case FIELD_TYPICAL: case FIELD_PACE: case FIELD_TYPICAL_DAY:
    case FIELD_STEPS_DIST: case FIELD_STEPS_TYPICAL: case FIELD_TYPICAL_PACE: case FIELD_STEPS_PACE: case FIELD_CALORIES:
    case FIELD_CAL_TOTAL: case FIELD_CAL_SPLIT: case FIELD_HEART_RATE: case FIELD_CAL_HEART: case FIELD_SLEEP:
      return LINE_NODATA;
#endif

    default:
      return LINE_BLANK;   // FIELD_NONE, FIELD_BT (drawn by draw_info_line), FIELD_DEBUG, unknown IDs
  }
}

// True for text that is only a number ("72", "12,345", "4.2"): no unit or label to say what it counts.
static bool prv_is_bare_number(const char *t) {
  for (; *t; t++) if (!((*t >= '0' && *t <= '9') || *t == ',' || *t == '.' || *t == '-' || *t == ' ')) return false;
  return true;
}

// The combos (two or three values in one option). A combo is never an extra: the extra is one more reading.
static bool prv_field_is_combo(int field) {
  switch (field) {
    case FIELD_SUN_TIMES: case FIELD_STEPS_TYPICAL: case FIELD_TYPICAL_PACE: case FIELD_BATT_BT: case FIELD_UV_LIGHT:
    case FIELD_TEMP_UV: case FIELD_TEMP_UV_AQI: case FIELD_STEPS_DIST: case FIELD_CAL_HEART: case FIELD_CAL_SPLIT:
    case FIELD_DAY_DATE_TEMP: case FIELD_STEPS_PACE: return true;
    default: return false;
  }
}

// ============================================================
// INFO LINE DRAWING
// ============================================================
// Draws one info line whose text box top is `y`, centered on `cx`. `budget` is the width the overlay circle allows at
// that line (prv_slot_budget). `bg` is the overlay color, for icons that cut a shape out (the moon).
// `extra` is the line's extra (main plus extra; FIELD_NONE for none): with the icon, the first pairing of the two
// values' forms that fits is drawn, the main value shortening first ("12,345 steps · 112%", then "12,345 · 112%"),
// then the extra. When no pairing fits, or the extra has no data, the line is drawn as without it.
// The first form that fits with its icon is drawn with it; failing that, the first that fits alone; failing that,
// the shortest form alone. When the first form fits, the line is drawn exactly as before v2.4.
static bool prv_field_is_combo(int field);
static void draw_info_line(GContext *ctx, int field, int extra, int y, int w, int cx,
                           GColor col, GColor bg, bool large, int budget) {
  if (field <= FIELD_NONE || field >= FIELD_ID_COUNT) return;
#ifdef DEBUG_FIELDS
  if (field == FIELD_DEBUG) { draw_debug_line(ctx, y, w, cx, large); return; }
#endif

  GFont font   = large ? fonts_get_system_font(FONT_KEY_GOTHIC_24_BOLD)
                       : fonts_get_system_font(FONT_KEY_GOTHIC_18_BOLD);
  int box_h    = large ? LARGE_BOX_H   : SMALL_BOX_H;
  int icon_w   = large ? LARGE_ICON_W  : SMALL_ICON_W;
  int icon_gap = large ? LARGE_ICON_GAP : SMALL_ICON_GAP;
  int iy       = y + (large ? LARGE_ICON_DY : SMALL_ICON_DY);   // TallBoy's icon/text relation
  graphics_context_set_text_color(ctx, col);

  // Bluetooth: a lone rune while the phone is disconnected, nothing while connected.
  if (field == FIELD_BT) {
    if (!s_bt_connected) draw_bt_icon(ctx, cx - (large ? 5 : 4), iy, col, large);   // centre the rune, not its box
    return;
  }

  // The forms, the extra's forms and the pair are static for the same reason as prv_field_forms' scratch: they cost
  // about 280 bytes of a small stack, under the deepest calls of a frame (the firmware's text layout).
  static FormBuf fb;
  fb.used = 0;
  fb.n    = 0;
  InfoIcon icon;
  LineKind kind = prv_field_forms(&fb, field, &icon);
  if (kind == LINE_BLANK) return;
  if (kind == LINE_NODATA || fb.n == 0) {
    graphics_draw_text(ctx, "--", font, GRect(0, y, w, box_h), GTextOverflowModeFill, GTextAlignmentCenter, NULL);
    return;
  }

  // Pick the form (see the comment above). Without a budget (never expected) the first form is drawn.
  int icon_space = icon_w + icon_gap;
  bool show_icon = (icon != ICON_NONE);
  const char *pick = NULL, *form = fb.buf, *last = fb.buf;
  int pick_w = 0;
  // Main plus extra: the pair, with the icon where the line has one. The extra's forms are built only now, and only
  // for a real extra (not the line's own value, not a combo, not the Bluetooth rune).
  static char pair[INFO_FORM_LEN * 2];
  if (extra > FIELD_NONE && extra < FIELD_ID_COUNT && extra != field && extra != FIELD_BT && !prv_field_is_combo(extra)
      && budget > 0) {
    static FormBuf xb;
    xb.used = 0; xb.n = 0;
    InfoIcon xicon;
    if (prv_field_forms(&xb, extra, &xicon) == LINE_TEXT && xb.n > 0) {
      int dot_w = prv_text_w(DOT, font), room = budget - (show_icon ? icon_space : 0);
      // An extra has no icon, so a bare number ("12,345") would say nothing next to another value: steps get their
      // word ("12,345 steps"), and any other bare form is skipped (its forms with a unit or label still pair).
      const char *xf = xb.buf;
      static char xs[INFO_FORM_LEN];
      for (int j = 0; j < xb.n && !pick; j++, xf += strlen(xf) + 1) {
        const char *xt = xf;
        if (prv_is_bare_number(xf)) {
          if (extra != FIELD_STEPS) continue;
          snprintf(xs, sizeof(xs), "%s steps", xf);
          xt = xs;
        }
        int xw = prv_text_w(xt, font);
        const char *mf = fb.buf;
        for (int f = 0; f < fb.n; f++, mf += strlen(mf) + 1) {
          int tw = prv_text_w(mf, font);
          if (tw + dot_w + xw <= room) {
            snprintf(pair, sizeof(pair), "%s" DOT "%s", mf, xt);
            pick = pair; pick_w = tw + dot_w + xw;
            break;
          }
        }
      }
    }
  }
  for (int pass = show_icon ? 0 : 1; pass < 2 && !pick; pass++) {
    int icon_w = (pass == 0) ? icon_space : 0;   // room the icon takes in this pass
    form = fb.buf;
    for (int f = 0; f < fb.n; f++) {
      int tw = prv_text_w(form, font);
      if (budget <= 0 || icon_w + tw <= budget) { pick = form; pick_w = tw; show_icon = (pass == 0); break; }
      last = form;
      form += strlen(form) + 1;
    }
  }
  if (!pick) { pick = last; pick_w = prv_text_w(last, font); show_icon = false; }

  if (!show_icon) {
    graphics_draw_text(ctx, pick, font, GRect(0, y, w, box_h), GTextOverflowModeFill, GTextAlignmentCenter, NULL);
    return;
  }
  // Icon + text, centered as one unit.
  int icon_x = cx - (icon_space + pick_w) / 2;
  int text_x = icon_x + icon_space;
  switch (icon) {
    case ICON_STEPS:   draw_steps_icon(ctx, icon_x, iy, col, large);                                         break;
    case ICON_FLAME:   draw_calories_icon(ctx, icon_x, iy, col, large);                                      break;
    case ICON_HEART:   draw_heart_icon(ctx, icon_x, iy, col, large);                                         break;
    case ICON_SUN:     draw_sun_icon(ctx, icon_x, iy, col, large);                                           break;
    case ICON_MOON:    draw_moon_icon(ctx, icon_x, iy, col, bg, large);                                      break;
    case ICON_WEATHER: draw_weather_icon(ctx, icon_x, iy, col, weather_icon_for_code(s_weather_code), large); break;
    case ICON_HAZE:    draw_haze_icon(ctx, icon_x, iy, col, large);                                          break;
    case ICON_BATTERY: draw_battery_icon(ctx, icon_x, iy, col, s_battery, large);                            break;
#if defined(PBL_HEALTH)
    case ICON_PACE:    draw_pace_icon(ctx, icon_x, iy, col, large);                                          break;
#endif
    default: break;
  }
  graphics_draw_text(ctx, pick, font, GRect(text_x, y, w - text_x, box_h),
                     GTextOverflowModeFill, GTextAlignmentLeft, NULL);
}

// ============================================================
// HOLD THE LAST FRAME WHILE A SYSTEM WINDOW IS UP
// ============================================================
// Why this exists (RAD-CD-18): when a notification is dismissed, the system animates it away over the face's last
// frame. Two things in PebbleOS make that animation show a half-drawn, out-of-date face:
//   1. Before the animation starts, the system asks the face to redraw, but the face's window is still marked as
//      hidden at that moment, so nothing is drawn and the animation starts from whatever frame was left behind.
//   2. Moments later, as the face gets focus back, the system redraws the face *while the animation is copying it to
//      the screen*. Radium's full draw is long (about 150 radial fills), so the animation shows it part way through:
//      a cleared background, ticks reaching the center, no ring and no time.
// The fix: from the moment the face loses focus until the system says it has focus again, the face draws nothing and
// leaves its last finished frame in place (the window background is clear, so the system doesn't wipe it either). The
// animation then shows a whole face. When focus is back and the animation is done, one full redraw brings the face up
// to date in a single frame. If nothing changed while the notification was up, that redraw changes no pixels at all.
//
// The time can change under the notification, though, and then the held frame shows the old time. So a minute that
// ticks during the hold marks the frame stale, and the next draw request during the hold (the system's redraw as focus
// comes back) repaints only the info circle (its disc, the time and the info lines) over the held frame. That is a
// handful of fills and text runs rather than the full draw, short enough that the dismiss animation picks up the new
// time whole, early in the slide, instead of the old time stepping to now at the end. The ticks and the ring outside
// the circle can be one minute behind for the length of the animation; the full redraw when focus is back fixes them.
// With the circle hidden there is nothing cheap to repaint, so the frame waits for that full redraw as before.
static bool      s_hold_frame      = false;   // true from losing focus until focus is fully back
static bool      s_hold_stale      = false;   // the minute changed during the hold: the held circle shows an old time
static AppTimer *s_hold_safety     = NULL;    // ends the hold if the "focus is back" event never arrives

// Ends the hold and brings the face up to date with one full draw.
static void prv_hold_end(void *unused) {
  s_hold_safety = NULL;
  if (!s_hold_frame) return;
  s_hold_frame = false;
  s_hold_stale = false;
  layer_mark_dirty(s_canvas_layer);
}

// Focus is about to change. Losing it (a notification or other system window is coming up) starts the hold.
static void prv_will_focus(bool in_focus) {
  if (!in_focus) s_hold_frame = true;
}

// Launch: the first frame waits for the face to land (see prv_launch_go in "LAUNCH ANIMATION").
static void      prv_launch_go(void *unused);
static bool      s_launch_wait = false;   // first frame shown, waiting for the face to land
static AppTimer *s_land_safety = NULL;    // starts the launch anyway if the landed signal never comes

// Focus has fully changed, which happens after the system's animation has finished. Gaining it ends the hold, and
// at launch it is the signal that the face has landed, so the launch's clock starts.
static void prv_did_focus(bool in_focus) {
  if (!in_focus) return;
  if (s_launch_wait) {
    if (s_land_safety) { app_timer_cancel(s_land_safety); s_land_safety = NULL; }
    prv_launch_go(NULL);
  }
  if (s_hold_safety) { app_timer_cancel(s_hold_safety); s_hold_safety = NULL; }
  prv_hold_end(NULL);
}

// Called by draw_layer when it skips a draw because of the hold. A draw only reaches the face while it is (becoming)
// visible again, so focus is on its way back; this timer makes sure the face can never stay frozen if it doesn't come.
static void prv_hold_arm_safety(void) {
  if (!s_hold_safety) s_hold_safety = app_timer_register(HOLD_SAFETY_MS, prv_hold_end, NULL);
}

// ============================================================
// LAUNCH ANIMATION
// ============================================================
// When the face opens it builds itself instead of popping in, staggered like Bar Graph's (Sterling, 2026-12-28: "Both
// staggered"). After a moment on the empty dial, the unlit parts fill first: the minute ticks clockwise from 12, the
// hour slots and the steps track clockwise from 6. Partway through, the lit parts follow and fill to the time, the
// battery, daylight and night arcs draining from full to their level (every moving edge goes clockwise: Sterling,
// "All movement should be clockwise"). The unlit fill gives the face its shape at once; the lit fill lands last
// (Sterling, of Bar Graph's launch: "because unlit is always there and full, it loads quickly, giving some guaranteed
// visual interest, while the active elements load more slowly"). As the lit parts land, the info circle grows in
// from the centre, if the overlay mode shows it at launch.
//
// Both fills move at a flat speed (prv_launch_linear; Bar Graph is to follow). Colors stay
// at their real values throughout. Shakes are ignored until the launch is over, so raising the wrist can't toggle
// the overlay mid-launch.
//
// Each frame is placed by the real time since launch, not by a frame count, so a slow draw drops a frame instead
// of stretching the animation (see prv_launch_step for the fill's steady pace).

// What one frame of the launch shows. When no launch is running, prv_launch_frame() gives the finished face.
typedef struct {
  int minutes;       // lit minute ticks, 0..60
  int hour_units;    // lit hour units: slots in 12h mode (1..12), half slots in 24h mode (0..23)
  int sweep;         // how far round its half each unlit part has filled, 0..1000
  int lit;           // how much of its share each lit part of the ring has filled, 0..1000
  int overlay;       // info circle size, per mille of its full radius: 0 = not shown yet, ~1100 at the overshoot
} LaunchFrame;

static bool      s_launch_on    = false;   // a launch is running
static int       s_launch_ms    = 0;       // ms since launch, as of the last frame
static time_t    s_launch_sec0  = 0;       // when the launch started (seconds and ms)
static uint16_t  s_launch_ms0   = 0;
static AppTimer *s_launch_timer = NULL;
static int       s_fill_slot    = 0;       // the motion's time in the last fill frame (see LAUNCH_PACE_MS)
static int       s_fill_pace    = LAUNCH_PACE_MS;   // ms between fill frames this launch
static int       s_fill_late    = 0;       // fill frames in a row that ran late

// Hour units lit by the real time: one slot per hour in 12h mode (12 at noon and midnight), one half slot per hour
// in 24h mode (each slot is two hours).
static int prv_hour_units_now(void) {
  return clock_is_24h_style() ? s_hour : ((s_hour % 12) ?: 12);
}

// Smootherstep, 6x^5 - 15x^4 + 10x^3, for the info circle shrinking away: starts and ends at rest with no jolt and
// peaks at about 1.9x the average speed halfway. x is progress in 0..10000 (fine steps, so ~30 frames a second move evenly); returns 0..1000.
// Worked as x^3 * (6x^2 - 15x + 10) with every product under 2^31, accurate to within 2 (the SDK can't link
// 64-bit division). Cutting each power of x down to 0..1000 before the next one, as an earlier lab version did,
// loses so much that the curve stalls for a frame and even steps back, which shows as a stutter.
static int prv_ease_smoother(int x) {
  int x2 = x * x / 10000, x3 = x2 * x / 10000;          // x^2 and x^3, 0..10000
  int poly = x * (6 * x - 150000) / 10000 + 100000;    // 6x^2 - 15x + 10, in units of 1/10000 (1..10)
  return x3 * poly / 100000;                           // 0..1000
}

// The launch's fills move at a flat speed: progress is simply the share of the time gone, clamped to 0..1000.
// Sterling, 2026-12-31, after side-by-side GIFs of flat, softer and the eased curve: "Flat". The eased curves were
// "too clever": they moved fastest at the very start, so at the watch's 10 frames a second the first frame after the
// face landed already showed two or three lit hours (seen in his slow-motion video of build 23). Flat speed moves an
// even share each frame. History: a cubic ease-out until 2026-12-28 (it seemed to stall before the info circle),
// then a quadratic one.
static int prv_launch_linear(int x) {
  if (x <= 0) return 0;
  if (x >= 1000) return 1000;
  return x;
}

// Ease-out with a slight overshoot (about 10%) and settle, for the info circle growing in. x and result 0..1000.
static int prv_ease_back_out(int x) {
  int u = x - 1000;                                    // -1000..0
  return 1000 + 27 * ((u * u / 1000) * u / 1000) / 10 + 17 * (u * u / 1000) / 10;   // 1 + 2.7u^3 + 1.7u^2
}

// ---- Info circle pop: growing in and shrinking away on a shake ------------------------------------------------
// A shake (or the 1-minute timeout) no longer pops the circle on or off in one frame. It grows in exactly as it does
// at the end of the launch, through the same iris, and shrinks away through it at the same pace, both over
// OVERLAY_T_POP. The circle counts as shown (s_show_overlay) until it has shrunk away. Like the launch, each frame
// is placed by the real time since the pop started, so a slow draw drops a frame instead of stretching the pop.
static int       s_pop_dir   = 0;       // +1 growing in, -1 shrinking away, 0 no pop running
static int       s_pop_ms    = 0;       // ms since the pop started, as of the last frame
static time_t    s_pop_sec0  = 0;       // when the pop started (seconds and ms)
static uint16_t  s_pop_ms0   = 0;
static AppTimer *s_pop_timer = NULL;
// The pop's clock starts once its first frame is on screen (see draw_layer). That frame draws the whole face, which
// is slow on the big watches; timing from the shake instead would spend a quarter of the pop on that one frame.
static bool      s_pop_clock_wait = false;

// The circle's size during a pop, per mille of its full radius. Growing in uses an ease-out with a slight
// overshoot. Shrinking away uses the slow-fast-slow curve instead: the grow run backwards would sit nearly full for
// most of the time and then vanish in the last tenth of a second, which reads as a snap, not the same pace.
static int prv_pop_scale(void) {
  int x = s_pop_ms >= OVERLAY_T_POP ? 1000 : s_pop_ms * 1000 / OVERLAY_T_POP;
  return s_pop_dir > 0 ? prv_ease_back_out(x) : 1000 - prv_ease_smoother(x * 10);
}

// The launch's last part: the tips have landed and the info circle grows in over a still face.
static bool prv_launch_growing(void) { return s_launch_ms > LAUNCH_T_HOLD + LAUNCH_T_FILL; }
// The circle grows or shrinks over a face that stays still: a pop, or the end of the launch.
static bool prv_circle_moving(void) {
  return s_launch_on ? prv_launch_growing() : s_pop_dir != 0;
}

static void prv_launch_frame(LaunchFrame *lf) {
  int min_end  = s_minute;                     // where each fill lands: the real time
  int hour_end = prv_hour_units_now();

  lf->minutes = min_end;  lf->hour_units = hour_end;  lf->sweep = lf->lit = 1000;
  lf->overlay = (s_pop_dir != 0) ? prv_pop_scale() : 1000;   // mid-pop, the circle's size
  if (!s_launch_on) return;                    // the finished face

  // Motion: the empty dial for LAUNCH_T_HOLD, then the unlit fill over LAUNCH_T_UNLIT, and the lit fill over
  // LAUNCH_T_LIT from LAUNCH_T_LIT_AT after the hold. The lit one starts later and runs no faster round the dial, so a
  // lit tick never shows ahead of the unlit ones.
  // With the unlit parts pre-loaded (s_launch_preload) they are whole from the start and the lit fill begins right
  // after the hold.
  int tu = s_launch_ms - LAUNCH_T_HOLD;
  int tl;
  if (s_launch_preload) {
    tl = tu;
    lf->sweep = 1000;
  } else {
    tl = tu - LAUNCH_T_LIT_AT;
    lf->sweep = prv_launch_linear(tu <= 0 ? 0 : (tu >= LAUNCH_T_UNLIT ? 1000 : tu * 1000 / LAUNCH_T_UNLIT));
  }
  lf->lit        = prv_launch_linear(tl <= 0 ? 0 : (tl >= LAUNCH_T_LIT   ? 1000 : tl * 1000 / LAUNCH_T_LIT));
  // Rounded, not truncated: truncated, the last lit hour (or minute) waited for the curve's very end and came in on
  // the same frame as the info circle; rounded, it lands as the fill reaches its last half step. The unlit sweep is
  // rounded up and runs ahead, so a lit unit still never shows past it.
  lf->minutes    = (min_end  * lf->lit + 500) / 1000;
  lf->hour_units = (hour_end * lf->lit + 500) / 1000;

  // Info circle: nothing until everything has landed, then it grows in.
  int g = s_launch_ms - LAUNCH_T_HOLD - LAUNCH_T_FILL;
  lf->overlay = (g <= 0) ? 0 : (g >= LAUNCH_T_GROW ? 1000 : prv_ease_back_out(g * 1000 / LAUNCH_T_GROW));
}

// ---- Iris: the info circle reveals its contents as it grows --------------------------------------------------
// The circle is drawn at its full layout with only the disc scaled, so its time and lines would show outside a
// small disc. To reveal them through the growing disc instead, the face under the circle is saved before the circle
// is drawn, and after the frame is finished every pixel outside the disc is put back. Needs one byte a pixel (one
// bit on black-and-white screens) for the square around the circle, held only while the circle grows. If the heap
// can't spare it, the circle simply appears whole once grown.
static uint8_t *s_iris_buf = NULL;
static int      s_iris_buf_R = 0;   // the radius s_iris_buf was sized for; a larger iris needs a new buffer
static int      s_iris_cx, s_iris_cy, s_iris_R, s_iris_r;
static GRect    s_iris_clip;                   // only pixels inside this are put back (keeps the ring strips clean)
static bool     s_iris_saved = false;
// Fast circle frames (Sterling, 2026-12-23: the bubble "seems to just appear", and shows one frame on the way out).
// The face under a growing or shrinking circle doesn't change, but redrawing it (60 minute ticks, the hour slots
// and the ring) took about 100 ms a frame on the Round 2 emulator, so a 400 ms pop showed only three or four frames
// (2 to 10 ms a frame with this, so all twelve or so show). Once a
// frame has saved the face under the circle's square, later frames of the same pop put that square back from the
// buffer and draw only the circle: the face outside the square is still on screen from the frame before.
// s_iris_face says the buffer holds that face for the current pop (or the launch's grow), at s_iris_face_min.
// Not on the Classic, where it would cost about 600 bytes of its small memory (2026-12-23).
#if defined(PBL_PLATFORM_APLITE)
  #define CIRCLE_FAST 0
#else
  #define CIRCLE_FAST 1
#endif
static bool     s_iris_face = false;
static int      s_iris_face_min = -1;

static void prv_iris_free(void) {
  s_iris_face = false;   // the saved face goes with the buffer
  free(s_iris_buf);
  s_iris_buf = NULL;
  s_iris_buf_R = 0;
}

static int prv_iris_px(GBitmapFormat fmt, const GBitmapDataRowInfo *row, int x) {
  return (fmt == GBitmapFormat1Bit) ? (row->data[x >> 3] >> (x & 7)) & 1 : row->data[x];
}

// The whole-number square root of n (n >= 0), found by stepping from a nearby guess: from one row of a circle to
// the next it moves by only a few, so this costs a few steps instead of counting up from 0.
static int prv_isqrt_near(int n, int w) {
  while (w > 0 && w * w > n) w--;
  while ((w + 1) * (w + 1) <= n) w++;
  return w;
}

// Allocates the save buffer for an iris of radius R. False if it can't (or the screen format is unknown).
// A buffer made for a smaller radius is freed first: the overlay size can change mid-pop, and saving a larger
// iris into the old buffer overran it (round 2 review, 2026-12-13: AR2-RAD-01).
static bool prv_iris_alloc(GContext *ctx, int R) {
  if (s_iris_buf && R <= s_iris_buf_R) return true;
  prv_iris_free();
  GBitmap *fb = graphics_capture_frame_buffer(ctx);
  if (!fb) return false;
  GBitmapFormat fmt = gbitmap_get_format(fb);
  graphics_release_frame_buffer(ctx, fb);
  int side  = 2 * R + 1;
  int bytes = (fmt == GBitmapFormat1Bit) ? (side * side + 7) / 8
            : (fmt == GBitmapFormat8Bit || fmt == GBitmapFormat8BitCircular) ? side * side : 0;
  if (bytes == 0 || (int)heap_bytes_free() < bytes + 4096) return false;   // keep a margin for the rest of the face
  s_iris_buf = malloc(bytes);
  if (s_iris_buf) s_iris_buf_R = R;
  return s_iris_buf != NULL;
}

// Saves the face within radius R of (cx, cy). r is this frame's disc radius; clip is where the face may be put back.
static void prv_iris_save(GContext *ctx, int cx, int cy, int R, int r, GRect clip) {
  GBitmap *fb = graphics_capture_frame_buffer(ctx);
  if (!fb) return;
  GBitmapFormat fmt = gbitmap_get_format(fb);
  GRect b = gbitmap_get_bounds(fb);
  int side = 2 * R + 1;
  if (fmt == GBitmapFormat1Bit) memset(s_iris_buf, 0, (side * side + 7) / 8);
  for (int y = cy - R; y <= cy + R; y++) {
    if (y < 0 || y >= b.size.h) continue;
    GBitmapDataRowInfo row = gbitmap_get_data_row_info(fb, y);
    if (fmt != GBitmapFormat1Bit) {
      // Color: copy the row's part of the square in one go (a test per pixel made each pop frame slow on the
      // Round 2, whose Large circle saves about 41,000 pixels a frame; Sterling, 2026-12-22: "choppier").
      // Only pixels on the screen are saved, and the restore reads back only those.
      int x0 = cx - R > row.min_x ? cx - R : row.min_x;
      int x1 = cx + R < row.max_x ? cx + R : row.max_x;
      if (x1 >= x0) memcpy(&s_iris_buf[(y - cy + R) * side + (x0 - cx + R)], &row.data[x0], x1 - x0 + 1);
      continue;
    }
    for (int x = cx - R; x <= cx + R; x++) {
      if (x < row.min_x || x > row.max_x) continue;
      int i = (y - cy + R) * side + (x - cx + R);
      if (fmt == GBitmapFormat1Bit) s_iris_buf[i >> 3] |= prv_iris_px(fmt, &row, x) << (i & 7);
      else                          s_iris_buf[i] = row.data[x];
    }
  }
  graphics_release_frame_buffer(ctx, fb);
  s_iris_cx = cx;  s_iris_cy = cy;  s_iris_R = R;  s_iris_r = r;  s_iris_clip = clip;  s_iris_saved = true;
}

// Puts the saved face back outside the disc (but inside the circle of radius R, which stays clear of the ring).
// With whole, puts back all of it, the disc included: the start of a fast circle frame, which wipes the last
// frame's circle (see s_iris_face).
static void prv_iris_put_back(GContext *ctx, bool whole) {
  GBitmap *fb = graphics_capture_frame_buffer(ctx);
  if (!fb) return;
  GBitmapFormat fmt = gbitmap_get_format(fb);
  GRect b = gbitmap_get_bounds(fb);
  int cx = s_iris_cx, cy = s_iris_cy, R = s_iris_R, r = whole ? -1 : s_iris_r, side = 2 * R + 1;
  GRect c = s_iris_clip;
  int wo = 0, wi = 0;   // this row's outer and inner half-widths, carried from row to row (they change by little)
  for (int y = cy - R; y <= cy + R; y++) {
    if (y < 0 || y >= b.size.h || y < c.origin.y || y >= c.origin.y + c.size.h) continue;
    GBitmapDataRowInfo row = gbitmap_get_data_row_info(fb, y);
    int dy = y - cy;
    if (fmt != GBitmapFormat1Bit) {
      // Color: the pixels to put back on this row are the two spans with r*r < dx*dx + dy*dy <= R*R, that is
      // wi < |dx| <= wo, where wo and wi are the whole-number square roots of R*R - dy*dy and r*r - dy*dy
      // (wi = -1 when the row misses the disc). Each span goes back with one copy, the same pixels the test per
      // pixel put back, at a fraction of the cost.
      wo = prv_isqrt_near(R * R - dy * dy, wo);
      int in2 = r * r - dy * dy;
      wi = (r >= 0 && in2 >= 0) ? prv_isqrt_near(in2, wi < 0 ? 0 : wi) : -1;
      int lo = row.min_x > c.origin.x ? row.min_x : c.origin.x;
      int hi = c.origin.x + c.size.w - 1;
      if (row.max_x < hi) hi = row.max_x;
      for (int k = 0; k < 2; k++) {
        int x0 = k == 0 ? cx - wo     : cx + wi + 1;
        int x1 = k == 0 ? cx - wi - 1 : cx + wo;
        if (x0 < lo) x0 = lo;
        if (x1 > hi) x1 = hi;
        if (x1 >= x0) memcpy(&row.data[x0], &s_iris_buf[(y - cy + R) * side + (x0 - cx + R)], x1 - x0 + 1);
      }
      continue;
    }
    for (int x = cx - R; x <= cx + R; x++) {
      if (x < row.min_x || x > row.max_x || x < c.origin.x || x >= c.origin.x + c.size.w) continue;
      int dx = x - cx, d2 = dx * dx + dy * dy;
      if ((r >= 0 && d2 <= r * r) || d2 > R * R) continue;
      int i = (y - cy + R) * side + (x - cx + R);
      if (fmt == GBitmapFormat1Bit) {
        uint8_t bit = 1 << (x & 7);
        if ((s_iris_buf[i >> 3] >> (i & 7)) & 1) row.data[x >> 3] |= bit; else row.data[x >> 3] &= ~bit;
      } else {
        row.data[x] = s_iris_buf[i];
      }
    }
  }
  graphics_release_frame_buffer(ctx, fb);
}

// The end of a frame that grew or shrank the circle: the face back outside its disc.
static void prv_iris_restore(GContext *ctx) {
  if (!s_iris_saved) return;
  s_iris_saved = false;
  prv_iris_put_back(ctx, false);
}

// Advances the launch: records the time since launch, redraws, and schedules the next frame until it's over.
// Up to the landing, a frame shows the motion at the last multiple of the pace (or at the landing itself) and the
// next is timed to the next one, so the fill steps evenly. From the landing the circle grows in on real time
// at LAUNCH_FRAME_MS, which its fast frames can keep up with (see s_iris_face).
static void prv_launch_step(void *unused) {
  s_launch_timer = NULL;
  time_t sec;  uint16_t ms;
  time_ms(&sec, &ms);
  int now  = (int)(sec - s_launch_sec0) * 1000 + (int)ms - (int)s_launch_ms0;
  int land = LAUNCH_T_HOLD + LAUNCH_T_FILL;
  if (now >= LAUNCH_T_TOTAL) {
    s_launch_ms = now;
    s_launch_on = false;                         // the finished face from here on
    prv_iris_free();
  } else if (now < land) {
    int due = s_fill_slot + s_fill_pace;          // the slot this step was timed for
    bool late = due >= LAUNCH_PACE_SETTLE_MS && now - due > s_fill_pace / 2;   // more than half a step late
    s_fill_late = late ? s_fill_late + 1 : 0;
    if (s_fill_late >= 3 && s_fill_pace < LAUNCH_PACE_MAX_MS) { s_fill_pace += LAUNCH_PACE_STEP_MS;  s_fill_late = 0; }
    int slot = due;
    while (slot + s_fill_pace <= now) slot += s_fill_pace;            // never show a slot already a whole step old
    s_fill_slot  = slot;
    s_launch_ms = slot < land ? slot : land;
    int next = slot + s_fill_pace;
    if (next > land) next = land;                                    // a frame exactly on the landing
    s_launch_timer = app_timer_register(next > now ? next - now : 1, prv_launch_step, NULL);
  } else {
    s_launch_ms = now;
    s_launch_timer = app_timer_register(LAUNCH_FRAME_MS, prv_launch_step, NULL);
  }
  layer_mark_dirty(s_canvas_layer);
}

// The launch's first frame (s_launch_ms 0) is drawn when the window loads and is the picture the system's opening
// animation moves in. The clock waits on it until the face has landed: prv_did_focus calls prv_launch_go, or, if that
// signal never comes (a system window up at launch, say), the safety timer does after LAUNCH_LAND_SAFETY_MS.
// (s_launch_wait and s_land_safety are declared above prv_did_focus, which uses them.)
static void prv_launch_go(void *unused) {
  s_land_safety = NULL;
  if (!s_launch_wait) return;
  s_launch_wait = false;
  time_ms(&s_launch_sec0, &s_launch_ms0);
  s_fill_slot  = 0;
  s_fill_pace  = LAUNCH_PACE_MS;
  s_fill_late  = 0;
  s_launch_timer = app_timer_register(LAUNCH_PACE_MS, prv_launch_step, NULL);
}

static void prv_launch_start(void) {
  // Fresh launch (picked in the watchface list, or opened from the phone): the whole intro from the empty dial.
  // Every other way in: the unlit parts are pre-loaded. See the timing notes at LAUNCH_T_HOLD.
  AppLaunchReason why = launch_reason();
  s_launch_preload = !(why == APP_LAUNCH_USER || why == APP_LAUNCH_PHONE);
  s_launch_ms   = 0;
  s_launch_on   = true;
  s_launch_wait = true;
  s_land_safety = app_timer_register(LAUNCH_LAND_SAFETY_MS, prv_launch_go, NULL);
}

static void prv_launch_stop(void) {
  if (s_launch_timer) { app_timer_cancel(s_launch_timer); s_launch_timer = NULL; }
  if (s_land_safety)  { app_timer_cancel(s_land_safety);  s_land_safety  = NULL; }
  s_launch_wait = false;
  s_launch_on = false;
  prv_iris_free();
}

// Advances a pop (see "Info circle pop"): records the time since it started, redraws, and schedules the next frame
// until it's over. A finished shrink hides the circle.
static void prv_pop_step(void *unused) {
  s_pop_timer = NULL;
  time_t sec;  uint16_t ms;
  time_ms(&sec, &ms);
  // No first frame yet (the screen is held by a system window, say): the clock starts now instead.
  if (s_pop_clock_wait) { s_pop_clock_wait = false;  s_pop_sec0 = sec;  s_pop_ms0 = ms; }
  s_pop_ms = (int)(sec - s_pop_sec0) * 1000 + (int)ms - (int)s_pop_ms0;
  if (s_pop_ms >= OVERLAY_T_POP) {
    if (s_pop_dir < 0) s_show_overlay = false;   // shrunk away: the plain face from here on
    s_pop_dir = 0;
    prv_iris_free();
  } else {
    s_pop_timer = app_timer_register(LAUNCH_FRAME_MS, prv_pop_step, NULL);
  }
  layer_mark_dirty(s_canvas_layer);
}

// Starts the circle growing in (dir +1) or shrinking away (dir -1). The circle shows from the first frame of either.
static void prv_pop_start(int dir) {
  if (s_pop_timer) app_timer_cancel(s_pop_timer);
  time_ms(&s_pop_sec0, &s_pop_ms0);
  s_pop_clock_wait = true;   // restarted when the first frame is drawn
  s_pop_ms = 0;
  s_pop_dir = dir;
  s_show_overlay = true;
  s_pop_timer = app_timer_register(LAUNCH_FRAME_MS, prv_pop_step, NULL);
  layer_mark_dirty(s_canvas_layer);
}

// Ends any pop at once, leaving s_show_overlay as the caller sets it (a settings change).
static void prv_pop_stop(void) {
  if (s_pop_timer) { app_timer_cancel(s_pop_timer); s_pop_timer = NULL; }
  s_pop_dir = 0;
  prv_iris_free();
}

// ============================================================
// MAIN DRAW
// ============================================================
static void draw_layer(Layer *layer, GContext *ctx) {
  // A system window is up or animating away: keep the last finished frame (see "HOLD THE LAST FRAME" above). If the
  // minute changed under it and the info circle shows, repaint just the circle over the held frame: `circle_only`
  // skips the background, the ticks and the ring below, and the next full draw (when focus is back) redoes them.
  bool circle_only = false;
  bool fast_circle = false;   // only the info circle changes this frame (see s_iris_face)
  if (s_hold_frame) {
    prv_hold_arm_safety();
    if (!s_hold_stale || !prv_overlay_visible() || s_launch_on) return;
    circle_only  = true;
    s_hold_stale = false;   // one repaint is enough until the next minute
  }

#if defined(PBL_ROUND)
  // Round: ignore Quick View entirely. Draw against the full screen and let the
  // Quick View panel simply cover the bottom of the face -- no resize, no reflow.
  GRect bounds = layer_get_bounds(layer);
#else
  // Rect: face is fitted to the area not covered by Quick View.
  GRect bounds = layer_get_unobstructed_bounds(layer);
#endif
  int w  = bounds.size.w;
  int h  = bounds.size.h;
  int cx = w / 2;
  int cy = h / 2;

#if defined(PBL_ROUND)
  const bool is_round = true;
#else
  const bool is_round = false;
#endif

  // Overlay size. Medium and Large both use the 16px icon set and GOTHIC_24_BOLD lines ("large"
  // here means that tier); Large additionally uses the LECO_60 time font and a bigger circle.
  // `large` = Medium or Large (font/icon tier); `xl` = Large only (time font and circle).
  int osize = s_settings.OverlaySize;
#if !defined(HAS_LARGE_OVERLAY)
  if (osize > OVERLAY_MEDIUM) osize = OVERLAY_MEDIUM;   // the largest LECO font only exists on emery/gabbro
#endif
#if !defined(PBL_ROUND) && !defined(HAS_LARGE_OVERLAY)
  osize = OVERLAY_SMALL;   // 144x168 rects (aplite/basalt/diorite/flint): Small only; Medium is too big (Sterling, 2026-11-04)
#endif
  bool large = (osize >= OVERLAY_MEDIUM);
  bool xl    = (osize == OVERLAY_LARGE);

  // A fast circle frame (see s_iris_face) when a pop, or the launch's grow, is under way and the buffer holds the face
  // for this very layout: the same circle size and center, and the same minute. Anything else draws the whole face.
  {
    int fr = xl ? OVERLAY_LARGE_R : (large ? OVERLAY_MEDIUM_R : OVERLAY_SMALL_R);
    fast_circle = CIRCLE_FAST && !circle_only && prv_circle_moving() && s_iris_face && s_iris_buf
               && s_iris_face_min == s_minute && s_iris_cx == cx && s_iris_cy == cy && s_iris_R == fr + fr / 8;
    if (fast_circle) circle_only = true;   // skips the background, the ticks and the ring below
  }

  // What this frame shows: the launch animation's in-between values, or the finished face (see "LAUNCH ANIMATION").
  LaunchFrame lf;
  prv_launch_frame(&lf);
  bool is_24h_face = clock_is_24h_style();

  // Drawing only what changed (see IncrState): a launch frame after a launch frame of the same time, clock style and
  // size, with every count at or past the last frame's and no circle on screen. Anything else draws the whole face.
  int lap_units = is_24h_face ? 24 : 12;                     // hour units round the dial
  int rev_m = (lf.sweep >= 1000) ? 60 : (60 * lf.sweep + 999) / 1000;               // minutes the sweep reached
  int rev_h = (lf.sweep >= 1000) ? lap_units : (lap_units * lf.sweep + 999) / 1000;  // hour units it reached
  bool incr = s_incr.valid && s_launch_on && !circle_only && s_incr.w == w && s_incr.h == h
              && s_incr.minute == s_minute && s_incr.hour == s_hour && s_incr.is_24h == is_24h_face
              && lf.minutes >= s_incr.lit_m && lf.hour_units >= s_incr.lit_h
              && rev_m >= s_incr.rev_m && rev_h >= s_incr.rev_h
              && !s_incr.circle;   // no circle on screen: the grow's first frame saves the face under it (the iris)
  s_incr_drawing = incr;

  // Hour fill from lit hour units: 12h, one slot per unit; 24h, two units (hours) per slot, the odd one a half slot.
  int hour_slots = is_24h_face ? lf.hour_units / 2 : lf.hour_units;
  int hour_half  = is_24h_face ? lf.hour_units % 2 : 0;
  int hour_tip   = lf.hour_units - 1;   // hour unit lit as the tip, -1 = none
  int min_tip    = lf.minutes - 1;      // minute tick lit as the tip, -1 = none

#if defined(PBL_BW)
  GColor bw_lit    = s_settings.InvertBW ? GColorBlack     : GColorWhite;
  GColor bw_dim    = s_settings.InvertBW ? GColorLightGray : GColorDarkGray;
  GColor col_bg    = s_settings.InvertBW ? GColorWhite     : GColorBlack;
  GColor col_time  = s_settings.InvertBW ? GColorBlack     : GColorWhite;
  GColor col_hour  = bw_lit;
  GColor col_min   = bw_lit;
  GColor col_batt  = bw_lit;
  GColor col_step  = bw_lit;
  GColor col_dhour = bw_dim;
  GColor col_dmin  = bw_dim;
  GColor col_dbatt = bw_dim;
  GColor col_dstep = bw_dim;
  GColor col_obg   = col_bg;
  GColor col_l1    = col_time;
  GColor col_l2    = col_time;
  GColor col_l3    = col_time;
  GColor col_l4    = col_time;
  // Tips. B&W screens have no tip shade, so the tip is the lit color (Sterling, 2026-12-11: a tip like the others,
  // the same color as the lit bars).
  GColor col_min_tip  = bw_lit;
  GColor col_hour_tip = bw_lit;
#else
  GColor col_bg       = s_settings.BackgroundColor;
  GColor col_obg      = s_settings.OverlayColor;
  GColor col_time     = s_settings.TimeColor;
  GColor col_hour     = s_settings.LitHourColor;
  GColor col_min      = s_settings.LitMinuteColor;
  GColor col_batt     = s_settings.LitBatteryColor;
  GColor col_step     = s_settings.LitStepsColor;
  GColor col_dhour    = s_settings.DimHourColor;
  GColor col_dmin     = s_settings.DimMinuteColor;
  GColor col_dbatt    = s_settings.DimBatteryColor;
  GColor col_dstep    = s_settings.DimStepsColor;
  GColor col_hour_tip = s_settings.HourTipColor;
  GColor col_min_tip  = s_settings.MinuteTipColor;
  GColor col_l1       = s_settings.Line1Color;
  GColor col_l2       = s_settings.Line2Color;
  GColor col_l3       = s_settings.Line3Color;
  GColor col_l4       = s_settings.Line4Color;
#endif

  bool show_ring  = s_settings.ShowRing;
  int  inset      = show_ring ? (RING_THICK + RING_GAP) : 0;
  GRect tick_rect = GRect(inset, inset, w - 2*inset, h - 2*inset);
  int inner_short = (tick_rect.size.w < tick_rect.size.h)
                    ? tick_rect.size.w : tick_rect.size.h;

  // Round tick band thickness: the full inner radius, so round ticks run from the center to the ring.
  // (Rect draws center wedges instead and never reads this.)
  int tick_thick = inner_short;

  // Rect wedge length: longer than the screen diagonal reach so every wedge runs off the edge (then gets clipped).
  int radius = ((w > h) ? w : h) - RING_THICK - 1;

  // Background. Fill the whole layer, not just the face area: the window background is clear (see "HOLD THE LAST
  // FRAME"), so on rect screens the strip under Quick View is ours to paint too.
  graphics_context_set_stroke_width(ctx, 0);
  graphics_context_set_fill_color(ctx, col_bg);
  if (!circle_only && !incr) graphics_fill_rect(ctx, layer_get_bounds(layer), 0, GCornerNone);

  if (circle_only) {
    // Repainting only the info circle over the held frame (see the top of draw_layer): no ticks.
  } else if (incr) {
    // ---- A LAUNCH FRAME: ONLY WHAT CHANGED ---- (see IncrState). The last frame is still on screen; add the ticks
    // the unlit sweep has newly reached (those not lit this frame), the newly lit ones, then move the tip: the old tip
    // back to the lit color, the new one in the tip color. Lit never runs ahead of the sweep, so nothing goes back.
    TickGeo tg = { is_round, tick_rect, tick_thick, cx, cy, radius };
#if defined(PBL_BW)
    if (!is_round) {
      // B&W rect: the full drawing fills a minute group as one wedge, unlit or lit (its 2-degree ticks touch), and
      // only a partly lit group as separate lit ticks over its unlit wedge. Separate wedges leave thin seams between
      // them, so here a group's unlit part is one wedge from its first unlit tick to the newest one reached, and a
      // group that is now wholly lit is one wedge too.
      for (int i = s_incr.rev_m; i < rev_m; i++) {
        if (i < lf.minutes) continue;
        int g = i / 5, first = (g * 5 > lf.minutes) ? g * 5 : lf.minutes;
        int a0 = 3 + 2 * first + 5 * g, a1 = 3 + 2 * i + 5 * g + 2, ge = 3 + 15 * g + 9;
        prv_tick_span(ctx, &tg, a0, a1 > ge ? ge : a1, col_dmin);
      }
      for (int i = s_incr.lit_m; i < lf.minutes; i++) {
        int g = i / 5;
        if (lf.minutes >= g * 5 + 5) prv_tick_span(ctx, &tg, 3 + 15 * g, 3 + 15 * g + 9, col_min);   // group done
        else                         prv_tick_minute(ctx, &tg, i, col_min);
      }
    } else
#endif
    {
      for (int i = s_incr.rev_m; i < rev_m; i++) if (i >= lf.minutes) prv_tick_minute(ctx, &tg, i, col_dmin);
      for (int i = s_incr.lit_m; i < lf.minutes; i++)                prv_tick_minute(ctx, &tg, i, col_min);
    }
    for (int u = s_incr.rev_h; u < rev_h; u++)
      if (u >= lf.hour_units) prv_tick_hour(ctx, &tg, is_24h_face, u, col_dhour, col_bg);
    for (int u = s_incr.lit_h; u < lf.hour_units; u++) prv_tick_hour(ctx, &tg, is_24h_face, u, col_hour, col_bg);
    // Tips: round screens are all color; rect screens show a tip on B&W too, the lit color, so moving it is harmless.
    if (lf.minutes != s_incr.lit_m) {
      if (s_incr.lit_m > 0) prv_tick_minute(ctx, &tg, s_incr.lit_m - 1, col_min);
      if (min_tip >= 0) {
        if (is_round) prv_tick_minute(ctx, &tg, min_tip, col_min_tip);
        else {
          // As the full drawing, but no wider than its group: a B&W tip on a group's last tick would leave its extra
          // degree in the pad behind it, which a whole frame would clear and a difference doesn't.
          prv_tick_minute(ctx, &tg, min_tip, col_min_tip);
        }
      }
    }
    if (lf.hour_units != s_incr.lit_h) {
      if (s_incr.lit_h > 0) prv_tick_hour(ctx, &tg, is_24h_face, s_incr.lit_h - 1, col_hour, col_bg);
      if (hour_tip >= 0)    prv_tick_hour(ctx, &tg, is_24h_face, hour_tip, col_hour_tip, col_bg);
    }
  } else if (!is_round) {
    // ---- RECT ----
    // Ticks are triangles from the screen center (draw_wedge) cut long enough to reach the corners; the overlay,
    // the ring strips and the screen edge clip them. Minute group g spans degrees 3+15g .. 3+15g+9 (0 = 12 o'clock,
    // clockwise). On color screens each group is split into five 1-degree minute ticks by drawing 1-degree
    // background-colored cuts between them; B&W screens draw 2-degree ticks with no cuts.
    int filled_groups = lf.minutes / 5;
    int partial_min   = lf.minutes % 5;
    int first_empty   = filled_groups + (partial_min > 0 ? 1 : 0);

    int tip_deg = 3 + 15*(min_tip / 5) + 2*(min_tip % 5);   // minute i: group i/5, tick i%5 within it
    int tip_w   = PBL_IF_COLOR_ELSE(1, 2);                     // tick width in degrees: 1 on color, 2 on B&W

    // Dim (unlit) minute groups
    graphics_context_set_fill_color(ctx, col_dmin);
    for (int g = first_empty; g < 12; g++) {
      int a = 3 + 15*g;
      draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 9));
    }
#if defined(PBL_COLOR)
    graphics_context_set_fill_color(ctx, col_bg);
    for (int g = first_empty; g < 12; g++) {
      int a = 3 + 15*g;
      for (int i = 0; i < 4; i++) {
        int gap = a + 2*i + 1;
        draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(gap), DEG_TO_TRIGANGLE(gap + 1));
      }
    }
#endif

    // Lit (filled) minute groups
    graphics_context_set_fill_color(ctx, col_min);
    for (int g = 0; g < filled_groups; g++) {
      int a = 3 + 15*g;
      draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 9));
    }
#if defined(PBL_COLOR)
    graphics_context_set_fill_color(ctx, col_bg);
    for (int g = 0; g < filled_groups; g++) {
      int a = 3 + 15*g;
      for (int i = 0; i < 4; i++) {
        int gap = a + 2*i + 1;
        draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(gap), DEG_TO_TRIGANGLE(gap + 1));
      }
    }
#endif

    // Partial minute group
    if (partial_min > 0) {
      int a = 3 + 15*filled_groups;
      graphics_context_set_fill_color(ctx, col_dmin);
      draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 9));
#if defined(PBL_COLOR)
      graphics_context_set_fill_color(ctx, col_bg);
      for (int i = 0; i < 4; i++) {
        int gap = a + 2*i + 1;
        draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(gap), DEG_TO_TRIGANGLE(gap + 1));
      }
      graphics_context_set_fill_color(ctx, col_min);
      for (int i = 0; i < partial_min; i++) {
        int ta = a + 2*i;
        draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(ta), DEG_TO_TRIGANGLE(ta + 1));
      }
#else
      graphics_context_set_fill_color(ctx, col_min);
      for (int i = 0; i < partial_min; i++) {
        int ta = a + 2*i;
        draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(ta), DEG_TO_TRIGANGLE(ta + 2));
      }
#endif
    }

    // Leading minute tip (every rect screen; on B&W see the tip colors above)
    if (min_tip >= 0) {
      graphics_context_set_fill_color(ctx, col_min_tip);
      draw_wedge(ctx, cx, cy, radius,
                 DEG_TO_TRIGANGLE(tip_deg), DEG_TO_TRIGANGLE(tip_deg + tip_w));
    }

    bool is_24h       = is_24h_face;
    int  filled_slots = hour_slots;
    int  filled_half  = hour_half;

    // The tip's slot; in 24h mode an even unit is the first half of its slot and an odd unit the second half.
    int hour_tip_slot = is_24h ? hour_tip / 2 : hour_tip;

    // Dim hour slots. Hour slot h spans 183+15h .. 183+15h+9 degrees (the minute rhythm mirrored onto the left
    // half). 12h mode: one slot per hour, 12 at the top. 24h mode: each slot is two hours, drawn as two 3-degree
    // halves with a 3-degree gap.
    graphics_context_set_fill_color(ctx, col_dhour);
    for (int h2 = 0; h2 < 12; h2++) {
      int a = 183 + 15*h2;
      draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 9));
    }
#if defined(PBL_COLOR)
    graphics_context_set_fill_color(ctx, col_bg);
    for (int h2 = 0; h2 < 12; h2++) {
      int a = 183 + 15*h2;
      draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(a + 9), DEG_TO_TRIGANGLE(a + 10));
    }
    if (is_24h) {
      for (int h2 = 0; h2 < 12; h2++) {
        int a = 183 + 15*h2 + 3;
        draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 3));
      }
    }
#else
    // B&W 24h: cut the same 3-degree gap in every slot, so an unlit two-hour slot shows as two thin halves and a lit
    // slot as two solid bars with background between them, as on color screens. Minutes stay a solid filling bar on
    // B&W: 1-degree ticks don't survive the low resolution. Before 2026-12-09 the unlit hour slots were whole wedges
    // and the lit halves sat on top of them (Sterling's original B&W choice); deleting this block restores that.
    if (is_24h) {
      graphics_context_set_fill_color(ctx, col_bg);
      for (int h2 = 0; h2 < 12; h2++) {
        int a = 183 + 15*h2 + 3;
        draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 3));
      }
    }
#endif

    // Lit hour slots
    if (!is_24h) {
      graphics_context_set_fill_color(ctx, col_hour);
      for (int h2 = 0; h2 < filled_slots; h2++) {
        int a = 183 + 15*h2;
        draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 9));
      }
    } else {
      // 24h: two 3° sub-ticks per slot with a 3° gap between them
      graphics_context_set_fill_color(ctx, col_hour);
      for (int h2 = 0; h2 < filled_slots; h2++) {
        int a = 183 + 15*h2;
        draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(a),     DEG_TO_TRIGANGLE(a + 3));
        draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(a + 6), DEG_TO_TRIGANGLE(a + 9));
      }
      if (filled_half == 1 && filled_slots < 12) {
        int a = 183 + 15*filled_slots;
        draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 3));
      }
    }

    // Leading hour tip (every rect screen; on B&W see the tip colors above)
    if (hour_tip >= 0) {
      int a = 183 + 15*hour_tip_slot;
      graphics_context_set_fill_color(ctx, col_hour_tip);
      if (!is_24h)               draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(a),     DEG_TO_TRIGANGLE(a + 9));
      else if (hour_tip % 2 == 0) draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(a),     DEG_TO_TRIGANGLE(a + 3));
      else                        draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(a + 6), DEG_TO_TRIGANGLE(a + 9));
    }
#if defined(PBL_COLOR)
    // Trailing gap cuts (keep slots separated)
    graphics_context_set_fill_color(ctx, col_bg);
    for (int h2 = 0; h2 < filled_slots && h2 < 12; h2++) {
      int a = 183 + 15*h2;
      draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(a + 9), DEG_TO_TRIGANGLE(a + 10));
    }
    if (filled_slots > 0) {
      int tip_a = 183 + 15*(filled_slots - 1);
      draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(tip_a + 9), DEG_TO_TRIGANGLE(tip_a + 10));
    }
    if (is_24h) {
      int cut_to = (filled_half == 1) ? filled_slots + 1 : filled_slots;
      for (int h2 = 0; h2 < cut_to && h2 < 12; h2++) {
        int a = 183 + 15*h2 + 3;
        draw_wedge(ctx, cx, cy, radius, DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 3));
      }
    }
#endif

  } else {
    // ---- ROUND ----
    // Same angles as rect, drawn with graphics_fill_radial into tick_rect (inset by the ring), so ticks are true
    // radial bands of thickness tick_thick. Minute i sits at 3 + 2i + 5*(i/5) degrees: 1-degree ticks 2 degrees
    // apart, with the 5-degree pad between groups.
    // Unlit ticks first, then lit ones, each tick drawn once: a lit tick used to be drawn over an unlit one, up to
    // 120 radial fills a frame late in the hour, which made the launch uneven on the Round 2 (Sterling,
    // 2026-12-22: "the radium intro was also a bit choppy, but that varies based on time").
    graphics_context_set_fill_color(ctx, col_dmin);
    for (int i = lf.minutes; i < 60; i++) {
      int a = 3 + 2*i + 5*(i/5);
      graphics_fill_radial(ctx, tick_rect, GOvalScaleModeFitCircle, tick_thick,
                           DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 1));
    }
    graphics_context_set_fill_color(ctx, col_min);
    for (int i = 0; i < lf.minutes; i++) {
      int a = 3 + 2*i + 5*(i/5);
      graphics_fill_radial(ctx, tick_rect, GOvalScaleModeFitCircle, tick_thick,
                           DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 1));
    }
#if defined(PBL_COLOR)
    // Recolor the tip: the last lit tick
    if (min_tip >= 0) {
      graphics_context_set_fill_color(ctx, col_min_tip);
      int a = 3 + 2*min_tip + 5*(min_tip/5);
      graphics_fill_radial(ctx, tick_rect, GOvalScaleModeFitCircle, tick_thick,
                           DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 1));
    }
#endif

    {
      bool is_24h       = is_24h_face;
      int  filled_slots = hour_slots;
      int  filled_half  = hour_half;

#if defined(PBL_COLOR)
      // The tip's slot; in 24h mode an even unit is the first half of its slot and an odd unit the second half.
      int hour_tip_slot = is_24h ? hour_tip / 2 : hour_tip;
#endif

      // Unlit slots only: a filled slot is drawn whole in the lit color below (both halves in 24h mode, whose
      // middle cut is drawn in the background color either way).
      graphics_context_set_fill_color(ctx, col_dhour);
      for (int h2 = filled_slots; h2 < 12; h2++) {
        int a = 183 + 15*h2;
        graphics_fill_radial(ctx, tick_rect, GOvalScaleModeFitCircle, tick_thick,
                             DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 9));
      }
      if (is_24h) {
        graphics_context_set_fill_color(ctx, col_bg);
        for (int h2 = 0; h2 < 12; h2++) {
          int a = 183 + 15*h2 + 3;
          graphics_fill_radial(ctx, tick_rect, GOvalScaleModeFitCircle, tick_thick,
                               DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 3));
        }
      }

      if (!is_24h) {
        graphics_context_set_fill_color(ctx, col_hour);
        for (int h2 = 0; h2 < filled_slots; h2++) {
          int a = 183 + 15*h2;
          graphics_fill_radial(ctx, tick_rect, GOvalScaleModeFitCircle, tick_thick,
                               DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 9));
        }
      } else {
        graphics_context_set_fill_color(ctx, col_hour);
        for (int h2 = 0; h2 < filled_slots; h2++) {
          int a = 183 + 15*h2;
          graphics_fill_radial(ctx, tick_rect, GOvalScaleModeFitCircle, tick_thick,
                               DEG_TO_TRIGANGLE(a),     DEG_TO_TRIGANGLE(a + 3));
          graphics_fill_radial(ctx, tick_rect, GOvalScaleModeFitCircle, tick_thick,
                               DEG_TO_TRIGANGLE(a + 6), DEG_TO_TRIGANGLE(a + 9));
        }
        if (filled_half == 1 && filled_slots < 12) {
          int a = 183 + 15*filled_slots;
          graphics_fill_radial(ctx, tick_rect, GOvalScaleModeFitCircle, tick_thick,
                               DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 3));
        }
        graphics_context_set_fill_color(ctx, col_bg);
        int cut_to = (filled_half == 1) ? filled_slots + 1 : filled_slots;
        for (int h2 = 0; h2 < cut_to && h2 < 12; h2++) {
          int a = 183 + 15*h2 + 3;
          graphics_fill_radial(ctx, tick_rect, GOvalScaleModeFitCircle, tick_thick,
                               DEG_TO_TRIGANGLE(a), DEG_TO_TRIGANGLE(a + 3));
        }
      }

#if defined(PBL_COLOR)
      if (hour_tip >= 0) {
        int a = 183 + 15*hour_tip_slot;
        int a0 = a, a1 = a + 9;                                  // 12h: the whole slot
        if (is_24h) { if (hour_tip % 2 == 0) a1 = a + 3; else a0 = a + 6; }   // 24h: its half
        graphics_context_set_fill_color(ctx, col_hour_tip);
        graphics_fill_radial(ctx, tick_rect, GOvalScaleModeFitCircle, tick_thick,
                             DEG_TO_TRIGANGLE(a0), DEG_TO_TRIGANGLE(a1));
      }
#endif
    }
  }

  // Launch: the unlit ticks sweep in ahead of the lit ones (see "LAUNCH ANIMATION"). Every tick has been drawn above;
  // here the background goes back over the part of each half the unlit sweep hasn't reached. The lit ticks start
  // later and never pass the unlit sweep, so only unlit ticks are covered. The minutes run
  // clockwise from 12, the hours clockwise from 6; a sector starts where the first tick not yet reached starts.
  if (lf.sweep < 1000 && !incr && !circle_only) {
    int reach = w + h;                                       // past every screen corner
    int dm = (60 * lf.sweep + 999) / 1000;                   // minute ticks reached so far, rounded up
    // Each sector starts a little before its first tick and ends a little past 6 or 12 o'clock, inside the gaps
    // there, so no edge of a covering wedge lies along a tick's own edge (a path's edge pixels can be left out).
    // Back 2 degrees across a group's 5-degree pad, 1 across the 1-degree gap between colour ticks, none on B&W,
    // whose minute ticks touch.
    if (dm < 60) {
      int back = (dm % 5 == 0) ? 2 : PBL_IF_COLOR_ELSE(1, 0);
      prv_cover_sector(ctx, cx, cy, reach, col_bg, 3 + 2*dm + 5*(dm/5) - back, 181);
    }
    int lap = is_24h_face ? 24 : 12;                         // hour units round the dial
    int du  = (lap * lf.sweep + 999) / 1000;                 // hour units reached so far, rounded up
    if (du < lap) {
      int a = is_24h_face ? 183 + 15*(du/2) + 6*(du%2)       // 24h: a unit is half a slot (its second half at +6)
                          : 183 + 15*du;
      prv_cover_sector(ctx, cx, cy, reach, col_bg, a - 2, 361);   // slots and halves have 3+ degrees of gap before
    }
  }

  // What this frame's dial shows, for the next launch frame to draw only the difference (see IncrState).
  if (!circle_only) {
    s_incr = (IncrState){ s_launch_on, lf.minutes, lf.hour_units, rev_m, rev_h, s_minute, s_hour, is_24h_face, false,
                          w, h };
  }

  int overlay_r = xl ? OVERLAY_LARGE_R : (large ? OVERLAY_MEDIUM_R : OVERLAY_SMALL_R);
  // During the launch the info circle waits, then grows in through the iris (see "LAUNCH ANIMATION"); a shake grows
  // it in or shrinks it away the same way (see "Info circle pop").
  bool overlay_on = prv_overlay_visible() && lf.overlay > 0;
  if (fast_circle) {
    // A fast circle frame (see s_iris_face): the face back under the whole square, then only the circle on top.
    prv_iris_put_back(ctx, true);
    if (overlay_on) {
      overlay_r = overlay_r * lf.overlay / 1000;
      s_iris_r = overlay_r;  s_iris_saved = true;            // and the face back outside the new disc at the end
    }
  } else if (prv_overlay_visible() && (prv_circle_moving() || (overlay_on && lf.overlay != 1000))) {
    // The iris: also on a pop's or the launch grow's first frame, even with the circle at nothing or full size, so
    // that the face under it is saved at once and every later frame of it is a fast one.
    int R = overlay_r + overlay_r / 8;                       // room for the overshoot
    if (prv_iris_alloc(ctx, R)) {
      // Put the face back only inside the tick area, so the cleared strips around a rect ring stay clear.
      GRect clip = show_ring && !is_round ? GRect(RING_THICK + RING_GAP, RING_THICK + RING_GAP,
                                                  w - 2 * (RING_THICK + RING_GAP), h - 2 * (RING_THICK + RING_GAP))
                                          : GRect(0, 0, w, h);
      overlay_r = overlay_r * lf.overlay / 1000;
      prv_iris_save(ctx, cx, cy, R, overlay_r, clip);
      // Saved before the circle is drawn, so it is the face alone: later frames of this pop (or of the launch's
      // grow, whose ticks have landed) can reuse it.
      s_iris_face = prv_circle_moving();
      s_iris_face_min = s_minute;
    } else {
      overlay_on = (lf.overlay >= 1000);                     // no room for the iris: it appears whole once grown
    }
  }
  if (overlay_on && !circle_only) s_incr.circle = true;   // the next frame can't be drawn as a difference
  if (overlay_on) {
    graphics_context_set_fill_color(ctx, col_obg);
    graphics_fill_circle(ctx, GPoint(cx, cy), overlay_r);
  }

#if !defined(PBL_ROUND)
  // Erase ring area corners so tick radials don't bleed into ring padding
  if (show_ring && !circle_only) {
    int strip = RING_THICK + RING_GAP;
    graphics_context_set_fill_color(ctx, col_bg);
    graphics_fill_rect(ctx, GRect(0,         0,         w,     strip), 0, GCornerNone);
    graphics_fill_rect(ctx, GRect(0,         h - strip, w,     strip), 0, GCornerNone);
    graphics_fill_rect(ctx, GRect(0,         0,         strip, h    ), 0, GCornerNone);
    graphics_fill_rect(ctx, GRect(w - strip, 0,         strip, h    ), 0, GCornerNone);
  }
#endif

  if (show_ring && !circle_only) {
    // Solar mode only counts as active when solar data exists; otherwise the ring falls back to
    // Steps & Battery (values AND geometry -- previously the steps value was drawn with solar-night geometry).
    bool solar_active = (s_settings.RingMode == RING_SOLAR && prv_solar_present());
    int right_pct, left_pct;

    if (solar_active) {
      time_t now_t = time(NULL);

      time_t eff_sunrise          = s_sunrise;
      time_t eff_sunset           = s_sunset;
      time_t eff_sunrise_tomorrow = s_sunrise_tomorrow;
      prv_solar_roll(now_t, &eff_sunrise, &eff_sunset, &eff_sunrise_tomorrow);

      if (now_t >= eff_sunrise && now_t < eff_sunset) {
        // Daytime: day arc drains, night arc empty
        int day_len = (int)(eff_sunset - eff_sunrise);
        right_pct = (day_len > 0) ? (int)((eff_sunset - now_t) * 100 / day_len) : 0;
        left_pct  = 0;
      } else {
        // Nighttime: night arc drains toward next sunrise
        time_t prev_sunset  = (now_t < eff_sunrise) ? (eff_sunset - 86400) : eff_sunset;
        time_t next_sunrise = (now_t < eff_sunrise) ? eff_sunrise           : eff_sunrise_tomorrow;
        int night_len = (int)(next_sunrise - prev_sunset);
        left_pct  = (night_len > 0) ? (int)((next_sunrise - now_t) * 100 / night_len) : 0;
        right_pct = 0;
      }
      if (left_pct  < 0)   left_pct  = 0;
      if (left_pct  > 100) left_pct  = 100;
      if (right_pct < 0)   right_pct = 0;
      if (right_pct > 100) right_pct = 100;
    } else {
      // Steps & Battery mode (default), or solar selected but no data yet
      right_pct = s_battery;
      left_pct  = (s_settings.StepGoal > 0 && s_steps > 0)   // no step data (-1) draws an empty arc
        ? (s_steps * 100) / s_settings.StepGoal : 0;
      if (left_pct > 100) left_pct = 100;
    }

    // Optional battery color override (Steps & Battery mode only; solar mode's right side is "day").
#if defined(PBL_COLOR)
    if (s_pace.BattColors && !solar_active) {
      col_batt = prv_batt_level_color(s_battery, prv_is_light(col_bg));   // lit arc only; col_dbatt stays the theme's
    }
#endif

    // Steps arc color: preset color, or pace color when enabled (fill length is unaffected).
    GColor col_step_draw = col_step;
#if defined(PBL_COLOR)
    if (s_pace.PaceColor && !solar_active) {
      int pace = prv_pace_pct();
      if (pace >= 0) col_step_draw = prv_pace_color(pace);
    }
#endif

    // Pace marker: where a typical day would have put you on the steps arc (0..100% of goal).
    GColor col_marker = col_time;
#if defined(PBL_COLOR)
    if (s_pace.MarkerSet) col_marker = s_pace.MarkerColor;
#endif
    int marker_pct = -1;
    if (s_pace.PaceMarker && !solar_active && s_settings.StepGoal > 0
        && s_steps_expected >= PACE_MIN_EXPECTED) {
      marker_pct = (s_steps_expected * 100) / s_settings.StepGoal;
      if (marker_pct > 100) marker_pct = 100;
    }

    // Launch: the ring builds with the ticks (see "LAUNCH ANIMATION"), each half on the same curve. Battery, daylight
    // and night drain from full to their value over their whole unlit track; steps fill from empty while their
    // unlit track sweeps out with them, and the pace notch rolls in along the steps arc (hidden until then). An arc
    // that is empty for real stays empty. Colors were set above from the real values, so they hold steady.
    // Sterling, 2026-12-28, when build 14 had battery filling up from empty: "The battery fills in the wrong
    // direction now. That was not supposed to change." Keep the draining halves draining.
    int lit        = lf.lit;
    int step_sweep = solar_active ? 1000 : lf.sweep;       // how much of the left half's unlit track shows
    if (lit < 1000) {
      if (right_pct > 0 || !solar_active) right_pct = 100 - (100 - right_pct) * lit / 1000;
      if (solar_active) { if (left_pct > 0) left_pct = 100 - (100 - left_pct) * lit / 1000; }
      else              left_pct = left_pct * lit / 1000;
    }
    if (marker_pct >= 0) marker_pct = (lit == 0) ? -1 : marker_pct * lit / 1000;

    if (is_round) {
      // Round ring: right half 3..177 degrees (battery / day), left half 183..357 (steps / night); 174 degrees of
      // travel each, with 3-degree gaps at 12 and 6 o'clock.
      // Unlit tracks: the right half's always whole (its fill drains from full during the launch); the steps track
      // sweeps out from 6 o'clock with the steps (whole once the launch is over).
      // A launch frame drawn as a difference (see IncrState) clears the ring's band first, so the pace notch, which
      // rolls in and reaches into the gap, leaves no trail.
      if (s_incr_drawing) {
        graphics_context_set_fill_color(ctx, col_bg);
        graphics_fill_radial(ctx, bounds, GOvalScaleModeFitCircle, RING_THICK + MARKER_EXTRA, 0, TRIG_MAX_ANGLE);
      }
      graphics_context_set_fill_color(ctx, col_dbatt);
      graphics_fill_radial(ctx, bounds, GOvalScaleModeFitCircle, RING_THICK,
                           DEG_TO_TRIGANGLE(3), DEG_TO_TRIGANGLE(177));
      int span = 174 * step_sweep / 1000;
      if (span > 0) {
        graphics_context_set_fill_color(ctx, col_dstep);
        graphics_fill_radial(ctx, bounds, GOvalScaleModeFitCircle, RING_THICK,
                             DEG_TO_TRIGANGLE(183), DEG_TO_TRIGANGLE(183 + span));
      }
      if (right_pct > 0) {
        graphics_context_set_fill_color(ctx, col_batt);
        graphics_fill_radial(ctx, bounds, GOvalScaleModeFitCircle, RING_THICK,
                             DEG_TO_TRIGANGLE(177 - 174 * right_pct / 100),
                             DEG_TO_TRIGANGLE(177));
      }
      if (left_pct > 0) {
        graphics_context_set_fill_color(ctx, col_step_draw);
        if (solar_active) {
          graphics_fill_radial(ctx, bounds, GOvalScaleModeFitCircle, RING_THICK,
                               DEG_TO_TRIGANGLE(357 - 174 * left_pct / 100),
                               DEG_TO_TRIGANGLE(357));
        } else {
          graphics_fill_radial(ctx, bounds, GOvalScaleModeFitCircle, RING_THICK,
                               DEG_TO_TRIGANGLE(183),
                               DEG_TO_TRIGANGLE(183 + 174 * left_pct / 100));
        }
      }
      if (marker_pct >= 0) {
        // ~3 degree notch, protruding MARKER_EXTRA px inward past the ring
        int a  = 183 + (174 * marker_pct) / 100;
        int a0 = a - 1; if (a0 < 181) a0 = 181;
        int a1 = a + 2; if (a1 > 359) a1 = 359;
        graphics_context_set_fill_color(ctx, col_marker);
        graphics_fill_radial(ctx, bounds, GOvalScaleModeFitCircle, RING_THICK + MARKER_EXTRA,
                             DEG_TO_TRIGANGLE(a0), DEG_TO_TRIGANGLE(a1));
      }
    } else {
      // Rect ring: a rectangular track around the screen edge split at 12 and 6 o'clock with a 5px gap each side
      // of center (gap). Each half is a path of length total = bottom half + side + top half; a percentage fills
      // that path as straight segments.
      int t      = RING_THICK;
      int gap    = 5;
      int half_w = cx - gap;
      int total  = half_w + h + half_w;

      // Clear ring area
      graphics_context_set_fill_color(ctx, col_bg);
      graphics_fill_rect(ctx, GRect(0,   0,   w, t), 0, GCornerNone);
      graphics_fill_rect(ctx, GRect(0,   h-t, w, t), 0, GCornerNone);
      graphics_fill_rect(ctx, GRect(0,   0,   t, h), 0, GCornerNone);
      graphics_fill_rect(ctx, GRect(w-t, 0,   t, h), 0, GCornerNone);

      // Each half's unlit track, then its fill, as runs along the half's path (prv_ring_rect_run). The right half
      // (battery or daylight) starts at 6 o'clock and runs counter-clockwise (6 -> 3 -> 12); the left half starts at
      // 6 for steps (6 -> 9 -> 12) and at 12 for night (12 -> 9 -> 6). During the launch the steps track sweeps out
      // with the steps (see "LAUNCH ANIMATION"); the draining halves' tracks are whole throughout.
      graphics_context_set_fill_color(ctx, col_dbatt);
      prv_ring_rect_run(ctx, w, h, t, gap, true,  true,          total);
      graphics_context_set_fill_color(ctx, col_batt);
      prv_ring_rect_run(ctx, w, h, t, gap, true,  true,          total * right_pct / 100);
      graphics_context_set_fill_color(ctx, col_dstep);
      prv_ring_rect_run(ctx, w, h, t, gap, false, !solar_active, total * step_sweep / 1000);
      graphics_context_set_fill_color(ctx, col_step_draw);
      prv_ring_rect_run(ctx, w, h, t, gap, false, !solar_active, total * left_pct / 100);

      if (marker_pct >= 0) {
        // Pace notch along the steps path (bottom -> left -> top), MARKER_W px wide, protruding MARKER_EXTRA px inward.
        int pos = (total * marker_pct) / 100;
        graphics_context_set_fill_color(ctx, col_marker);
        if (pos <= half_w) {
          int x = cx - gap - pos;
          graphics_fill_rect(ctx, GRect(x - MARKER_W / 2, h - t - MARKER_EXTRA, MARKER_W, t + MARKER_EXTRA), 0, GCornerNone);
        } else if (pos <= half_w + h) {
          int y = h - (pos - half_w);
          graphics_fill_rect(ctx, GRect(0, y - MARKER_W / 2, t + MARKER_EXTRA, MARKER_W), 0, GCornerNone);
        } else {
          int x = pos - half_w - h;
          graphics_fill_rect(ctx, GRect(x - MARKER_W / 2, 0, MARKER_W, t + MARKER_EXTRA), 0, GCornerNone);
        }
      }
    }
  }

  if (overlay_on) {
    // Per-size overlay metrics (all px). The nudges are hand-tuned vertical corrections for how each LECO
    // font sits in its text box. Small and Medium were tuned on device; Large was tuned on a gabbro watch
    // on 2026-10-16/17 (see the notes inside the Large block).
    //   time_h        : height of the time text box
    //   cap_h         : ink height of the info line font (11 for Gothic 18 Bold, 14 for Gothic 24 Bold)
    //   line_gap      : space between two stacked info lines; stride = cap_h + line_gap
    //   single_offset : distance from the time to a lone info line (only one line above or below)
    //   time_dy       : vertical correction for the time digits
    //   top/bot*_nudge: per-slot corrections (1 = lone or inner line, 2 = the pair)
    int time_h, cap_h, line_gap, single_offset;
    int time_dy, top1_nudge, top2_nudge, bot1_nudge, bot2_nudge;
    GFont time_font;

    if (!large) {
      // Small
      time_font     = fonts_get_system_font(FONT_KEY_LECO_36_BOLD_NUMBERS);
      time_h        = 40;
      cap_h         = 11;
      line_gap      = 6;
      single_offset = 12;
      time_dy       = -3;
      top1_nudge    = 0;
      top2_nudge    = 0;
      bot1_nudge    = -1;
      bot2_nudge    = 0;
    } else {
      // Medium (the old "large")
      time_font     = fonts_get_system_font(FONT_KEY_LECO_42_NUMBERS);
      time_h        = 52;
      cap_h         = 14;
      line_gap      = 7;
      single_offset = 16;
      time_dy       = -1;
      top1_nudge    = 0;
      top2_nudge    = -2;
      bot1_nudge    = -8;
      bot2_nudge    = -7;
#if defined(HAS_LARGE_OVERLAY)
      if (xl) {
        // Large: same lines and icons as Medium, much bigger time
        time_font     = fonts_get_system_font(FONT_KEY_LECO_60_NUMBERS_AM_PM);
        time_h        = 70;
        cap_h         = 14;
        line_gap      = 9;
        single_offset = 18;
        time_dy       = -2;
        // Top lines +4 (down, toward the time) on 2026-10-16: they sat further from the digits than
        // the bottom lines did. Box-relative offsets already matched Medium, so the difference is
        // where LECO_60's digits sit inside its text box; this is a measured-by-eye estimate.
        // If it is still off by n px, change top1_nudge and top2_nudge together by n.
        top1_nudge    = 4;
        top2_nudge    = 1;
        // Bottom lines +4 (down) after device review: the first line below the time sat closer
        // to it than the first line above did. If the gaps still differ, adjust these two by
        // the difference (keep them moving together).
        bot1_nudge    = -7;
        bot2_nudge    = -6;
      }
#endif
    }
    int stride   = cap_h + line_gap;
    int font_pad = large ? LARGE_FONT_PAD : SMALL_FONT_PAD;
    int time_y   = cy - time_h/2 + time_dy;

    int f1 = s_settings.Line1Field;
    int f2 = s_settings.Line2Field;
    int f3 = s_settings.Line3Field;
    int f4 = s_settings.Line4Field;
    int x1 = s_settings.LineExtra[0], x2 = s_settings.LineExtra[1];   // each line's extra (main plus extra)
    int x3 = s_settings.LineExtra[2], x4 = s_settings.LineExtra[3];
    // A lost phone shows only on a Bluetooth or Battery · Bluetooth line, when one is chosen (Sterling, 2026-12-10:
    // "Drop it"). History: 2026-12-06 the rune took a spare line, and a disc showed it with the overlay hidden.
#ifdef DEBUG_FIELDS
  #if DEBUG_FIELDS == 2
    f1 = FIELD_NONE;  f2 = FIELD_DEBUG;  f3 = FIELD_DEBUG;  f4 = FIELD_NONE;
  #else
    f1 = f2 = f3 = f4 = FIELD_DEBUG;
  #endif
    s_dbg_cy = cy;  s_dbg_r = overlay_r;  s_dbg_row = 0;
#endif
    int top_count = (f1 ? 1 : 0) + (f2 ? 1 : 0);
    int bot_count = (f3 ? 1 : 0) + (f4 ? 1 : 0);

    graphics_context_set_text_color(ctx, col_time);
    graphics_draw_text(ctx, s_time_buffer, time_font,
      GRect(0, time_y, w, time_h + 4),
      GTextOverflowModeFill, GTextAlignmentCenter, NULL);

    if (top_count == 1) {
      int field  = f2 ? f2 : f1, extra = f2 ? x2 : x1;
      GColor col = f2 ? col_l2 : col_l1;
      int y1 = time_y - single_offset - cap_h + 5 + top1_nudge;
      draw_info_line(ctx, field, extra, y1, w, cx, col, col_obg, large, prv_slot_budget(cy, overlay_r, y1, large));
    } else if (top_count == 2) {
      int inner_y = time_y - font_pad - line_gap + 1 + top2_nudge;
      int outer_y = inner_y - stride;
      draw_info_line(ctx, f2, x2, inner_y, w, cx, col_l2, col_obg, large, prv_slot_budget(cy, overlay_r, inner_y, large));
      draw_info_line(ctx, f1, x1, outer_y, w, cx, col_l1, col_obg, large, prv_slot_budget(cy, overlay_r, outer_y, large));
    }

    if (bot_count == 1) {
      int field  = f3 ? f3 : f4, extra = f3 ? x3 : x4;
      GColor col = f3 ? col_l3 : col_l4;
      int y1 = time_y + time_h + single_offset - cap_h + bot1_nudge;
      draw_info_line(ctx, field, extra, y1, w, cx, col, col_obg, large, prv_slot_budget(cy, overlay_r, y1, large));
    } else if (bot_count == 2) {
      int inner_y = time_y + time_h + line_gap - font_pad - 3 + bot2_nudge;
      int outer_y = inner_y + stride;
      draw_info_line(ctx, f3, x3, inner_y, w, cx, col_l3, col_obg, large, prv_slot_budget(cy, overlay_r, inner_y, large));
      draw_info_line(ctx, f4, x4, outer_y, w, cx, col_l4, col_obg, large, prv_slot_budget(cy, overlay_r, outer_y, large));
    }
#ifdef DEBUG_FIELDS
    // Outline of the overlay circle (normally invisible: it is the same color as the background).
    graphics_context_set_stroke_color(ctx, GColorWhite);
    graphics_context_set_stroke_width(ctx, 1);
    graphics_draw_circle(ctx, GPoint(cx, cy), overlay_r);
#endif
  }

  prv_iris_restore(ctx);   // a growing or shrinking circle: the face back outside its disc
  // A pop's first frame is on screen: its clock starts now (see s_pop_clock_wait).
  if (s_pop_clock_wait && s_pop_dir != 0) { s_pop_clock_wait = false;  time_ms(&s_pop_sec0, &s_pop_ms0); }
}

// ============================================================
// EVENT HANDLERS
// ============================================================
#if defined(PBL_HEALTH)
// The local midnight that ends the day starting at local midnight `start`: 24 hours on, or 23 or 25 on the days
// the clocks change. Steps 24 hours on, then to the nearest local midnight by the wall clock there.
// localtime's struct is shared, so nothing here may hold one across this call.
static time_t s_typical_day_start = 0;   // the day s_steps_typical_day was read for
static time_t prv_day_end(time_t start) {
  time_t t = start + SECONDS_PER_DAY;
  struct tm *tm = localtime(&t);
  int into = tm->tm_hour * SECONDS_PER_HOUR + tm->tm_min * 60 + tm->tm_sec;   // seconds past local midnight
  return into < 12 * SECONDS_PER_HOUR ? t - into : t + (SECONDS_PER_DAY - into);
}

// Read steps, distance, calories, typical steps and sleep from the health service.
// Called once per minute from tick_handler.
static void update_steps_health(void) {
  time_t start = time_start_of_today();
  time_t now   = time(NULL);
  HealthServiceAccessibilityMask mask;

  mask = health_service_metric_accessible(HealthMetricStepCount, start, now);
  s_steps = (mask & HealthServiceAccessibilityMaskAvailable)
    ? (int)health_service_sum_today(HealthMetricStepCount) : -1;

  mask = health_service_metric_accessible(HealthMetricWalkedDistanceMeters, start, now);
  s_distance_m = (mask & HealthServiceAccessibilityMaskAvailable)
    ? (int)health_service_sum_today(HealthMetricWalkedDistanceMeters) : -1;

  mask = health_service_metric_accessible(HealthMetricActiveKCalories, start, now);
  s_calories = (mask & HealthServiceAccessibilityMaskAvailable)
    ? (int)health_service_sum_today(HealthMetricActiveKCalories) : -1;
  mask = health_service_metric_accessible(HealthMetricRestingKCalories, start, now);
  s_calories_resting = (mask & HealthServiceAccessibilityMaskAvailable)
    ? (int)health_service_sum_today(HealthMetricRestingKCalories) : -1;

  // Typical steps by now: same-weekday average over up to 4 past weeks (SDK handles the
  // averaging). Feeds pace %, the pace color, the pace marker and the "typical" line.
  mask = health_service_metric_averaged_accessible(HealthMetricStepCount, start, now,
                                                   HealthServiceTimeScopeWeekly);
  s_steps_expected = (mask & HealthServiceAccessibilityMaskAvailable)
    ? (int)health_service_sum_averaged(HealthMetricStepCount, start, now,
                                       HealthServiceTimeScopeWeekly)
    : -1;

  // A typical full day: the same weekday average over the whole of today, midnight to midnight. It is an average
  // of past weeks, so it holds all day: read once a day (and again until Health has it) instead of every minute
  // (round 2 review, 2026-12-13: RAD-LUM2-03). prv_day_end gives the right end on the 23- and 25-hour days when
  // the clocks change (RAD-CDU-03).
  if (start != s_typical_day_start || s_steps_typical_day < 0) {
    time_t end = prv_day_end(start);
    mask = health_service_metric_averaged_accessible(HealthMetricStepCount, start, end, HealthServiceTimeScopeWeekly);
    s_steps_typical_day = (mask & HealthServiceAccessibilityMaskAvailable)
      ? (int)health_service_sum_averaged(HealthMetricStepCount, start, end, HealthServiceTimeScopeWeekly)
      : -1;
    s_typical_day_start = start;
  }

  // Sleep since 6pm yesterday (wide window catches late sleepers).
  time_t sleep_start = start - (6 * SECONDS_PER_HOUR);
  mask = health_service_metric_accessible(HealthMetricSleepSeconds, sleep_start, now);
  s_sleep_seconds = (mask & HealthServiceAccessibilityMaskAvailable)
    ? (int)health_service_sum(HealthMetricSleepSeconds, sleep_start, now)
    : -1;
}

// Read the latest buffered heart rate value.
// Called once per minute from tick_handler.
//
// SDK quirk: health_service_metric_accessible always returns false for HR.
// health_service_metric_aggregate_averaged_accessible with a point-in-time
// range is the correct availability check for instantaneous metrics.
// HR hardware exists on emery and diorite (HR model) only -- not flint, gabbro, basalt, chalk or aplite.
static void update_heart_rate(void) {
  time_t now = time(NULL);
  HealthServiceAccessibilityMask mask =
    health_service_metric_aggregate_averaged_accessible(
      HealthMetricHeartRateBPM, now, now,
      HealthAggregationAvg, HealthServiceTimeScopeOnce);

  s_heart_rate = (mask & HealthServiceAccessibilityMaskAvailable)
    ? (int)health_service_peek_current_value(HealthMetricHeartRateBPM) : 0;
  if (s_heart_rate < 0) s_heart_rate = 0;
}
#endif

// Writes the time text. 24-hour time always has two hour digits ("08:04", "20:04"). 12-hour time keeps the leading
// zero ("08:04") unless the "8:04" option is on. The time is drawn centered, so the shorter string recenters by itself.
static void prv_format_time(const struct tm *t) {
  bool is_24h   = clock_is_24h_style();
  int disp_hour = is_24h ? t->tm_hour : ((t->tm_hour % 12) ?: 12);
  const char *fmt = (!is_24h && s_info.NoLeadZero) ? "%d:%02d" : "%02d:%02d";
  snprintf(s_time_buffer, sizeof(s_time_buffer), fmt, disp_hour, t->tm_min);
}

static void tick_handler(struct tm *t, TimeUnits units_changed) {
  if (s_hold_frame) s_hold_stale = true;   // a notification is up: its held frame now shows an old time
  s_hour   = t->tm_hour;
  s_minute = t->tm_min;
  prv_format_time(t);
  s_now_tm = *t;   // the date lines read it when they draw
  update_env_fresh();
#if defined(PBL_HEALTH)
  // Poll all health data once per minute alongside the time update.
  update_steps_health();
  update_heart_rate();
#endif
  layer_mark_dirty(s_canvas_layer);
}

static void battery_handler(BatteryChargeState state) {
  s_battery     = state.charge_percent;
  s_is_charging = state.is_charging;
  layer_mark_dirty(s_canvas_layer);
}

// Bluetooth (phone connection) changes: double vibe on disconnect, unless "Buzz on Bluetooth loss" is off; the BT info
// line shows a rune while disconnected. The buzz respects Quiet Time (the watch's do-not-disturb), as the system's own
// alerts do: a phone that drops off overnight shouldn't wake anyone. The rune still shows.
static void bt_handler(bool connected) {
  s_bt_connected = connected;
  if (!connected && !s_info.NoBtBuzz && !quiet_time_is_active()) vibes_double_pulse();
  layer_mark_dirty(s_canvas_layer);
}

// One handler for both message sources: the config page (all settings keys) and the phone's environment fetch
// (weather, solar, UV, AQI). Any key may be absent; only keys present are applied. Each persist blob is written only
// when one of its own keys arrived, so the half-hourly weather update doesn't rewrite the settings in flash.
// CLOCK STYLE FOR THE SETTINGS PAGE. The phone can't see the watch's 12/24-hour setting, and the page's leading-zero
// choice ("08:04" or "8:04") only matters on a 12-hour clock, so the watch tells the phone once per launch and the
// page hides the choice on a 24-hour watch (Sterling, 2026-12-11: "Hide it"). Sent after the first message from the
// phone, when its JS is surely running (a message sent before that is refused). Changing the watch's setting closes
// the face, so the next launch reports the new value. If the send fails, the phone keeps the last value it heard,
// and with none it shows the choice, as before.
static bool s_clock_reported = false;
static void prv_report_clock_style(void) {
  if (s_clock_reported) return;
  DictionaryIterator *out;
  if (app_message_outbox_begin(&out) != APP_MSG_OK) return;
  dict_write_uint8(out, MESSAGE_KEY_Clock24h, clock_is_24h_style() ? 1 : 0);
  if (app_message_outbox_send() == APP_MSG_OK) s_clock_reported = true;
}

static void inbox_received(DictionaryIterator *iter, void *context) {
  s_incr.valid = false;   // new settings may change colors: the next frame draws the whole face (see IncrState)
  prv_report_clock_style();
  Tuple *t;
  // Set when any key of the main settings blob arrives (the config page sends them all; the weather fetch none).
  bool settings_changed = false;
  t = dict_find(iter, MESSAGE_KEY_BackgroundColor);
  if (t) { s_settings.BackgroundColor = GColorFromHEX(t->value->int32); settings_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_OverlayColor);
  if (t) { s_settings.OverlayColor    = GColorFromHEX(t->value->int32); settings_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_TimeColor);
  if (t) { s_settings.TimeColor       = GColorFromHEX(t->value->int32); settings_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_LitHourColor);
  if (t) { s_settings.LitHourColor    = GColorFromHEX(t->value->int32); settings_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_LitMinuteColor);
  if (t) { s_settings.LitMinuteColor  = GColorFromHEX(t->value->int32); settings_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_LitBatteryColor);
  if (t) { s_settings.LitBatteryColor = GColorFromHEX(t->value->int32); settings_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_LitStepsColor);
  if (t) { s_settings.LitStepsColor   = GColorFromHEX(t->value->int32); settings_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_DimHourColor);
  if (t) { s_settings.DimHourColor    = GColorFromHEX(t->value->int32); settings_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_DimMinuteColor);
  if (t) { s_settings.DimMinuteColor  = GColorFromHEX(t->value->int32); settings_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_DimBatteryColor);
  if (t) { s_settings.DimBatteryColor = GColorFromHEX(t->value->int32); settings_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_DimStepsColor);
  if (t) { s_settings.DimStepsColor   = GColorFromHEX(t->value->int32); settings_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_HourTipColor);
  if (t) { s_settings.HourTipColor    = GColorFromHEX(t->value->int32); settings_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_MinuteTipColor);
  if (t) { s_settings.MinuteTipColor  = GColorFromHEX(t->value->int32); settings_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_Line1Color);
  if (t) { s_settings.Line1Color      = GColorFromHEX(t->value->int32); settings_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_Line2Color);
  if (t) { s_settings.Line2Color      = GColorFromHEX(t->value->int32); settings_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_Line3Color);
  if (t) { s_settings.Line3Color      = GColorFromHEX(t->value->int32); settings_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_Line4Color);
  if (t) { s_settings.Line4Color      = GColorFromHEX(t->value->int32); settings_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_Line1Field);
  if (t) { s_settings.Line1Field      = (int)t->value->int32; settings_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_Line2Field);
  if (t) { s_settings.Line2Field      = (int)t->value->int32; settings_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_Line3Field);
  if (t) { s_settings.Line3Field      = (int)t->value->int32; settings_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_Line4Field);
  if (t) { s_settings.Line4Field      = (int)t->value->int32; settings_changed = true; }
  // The four extras as one byte array (main plus extra).
  t = dict_find(iter, MESSAGE_KEY_LineExtra);
  if (t && t->type == TUPLE_BYTE_ARRAY) {
    const uint8_t *d = t->value->data;
    for (int i = 0; i < 4; i++) s_settings.LineExtra[i] = (i < t->length && d[i] < FIELD_ID_COUNT) ? d[i] : FIELD_NONE;
    settings_changed = true;
  }
  t = dict_find(iter, MESSAGE_KEY_StepGoal);
  if (t) { s_settings.StepGoal        = (int)t->value->int32; settings_changed = true; }
  // The phone resends every setting at each launch (open item 7), so a mode or size is acted on only when it
  // really changed: a resent, unchanged mode must not cut the launch's info circle short.
  t = dict_find(iter, MESSAGE_KEY_OverlayMode);
  if (t && (int)t->value->int32 != s_settings.OverlayMode) {
    settings_changed = true;
    s_settings.OverlayMode = (int)t->value->int32;
    if (s_overlay_timer) { app_timer_cancel(s_overlay_timer); s_overlay_timer = NULL; }
    prv_pop_stop();   // a new mode shows or hides the circle at once
    if (s_settings.OverlayMode == OVERLAY_AUTO) {
      s_show_overlay  = true;
      s_overlay_timer = app_timer_register(OVERLAY_AUTO_HIDE_MS, prv_overlay_auto_hide, NULL);
    } else {
      s_show_overlay = (s_settings.OverlayMode != OVERLAY_OFF);
    }
  }
  // A new size mid-pop restarts nothing: the circle just shows at its new size (prv_iris_alloc also resizes its
  // buffer; round 2 review, AR2-RAD-01).
  t = dict_find(iter, MESSAGE_KEY_OverlaySize);
  if (t && (int)t->value->int32 != s_settings.OverlaySize) {
    s_settings.OverlaySize = (int)t->value->int32; settings_changed = true; prv_pop_stop();
  }
  t = dict_find(iter, MESSAGE_KEY_InvertBW);
  if (t) { s_settings.InvertBW    = (t->value->int32 == 1); settings_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_ShowRing);
  if (t) { s_settings.ShowRing    = (t->value->int32 == 1); settings_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_RingMode);
  if (t) { s_settings.RingMode    = (int)t->value->int32; settings_changed = true; }

  // Pace options live in their own persist blob
  bool pace_changed = false;
  t = dict_find(iter, MESSAGE_KEY_PaceColor);
  if (t) { s_pace.PaceColor  = (t->value->int32 == 1); pace_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_PaceMarker);
  if (t) { s_pace.PaceMarker = (t->value->int32 == 1); pace_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_PaceMarkerColor);
  if (t) { s_pace.MarkerColor = GColorFromHEX(t->value->int32); s_pace.MarkerSet = true; pace_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_BattColorOverride);
  if (t) { s_pace.BattColors = (t->value->int32 == 1); pace_changed = true; }
  if (pace_changed) prv_save_pace();

  // Info line units live in their own persist blob too
  bool info_changed = false;
  t = dict_find(iter, MESSAGE_KEY_TempUnit);
  if (t) { s_info.TempC  = (t->value->int32 == 1); info_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_DistUnit);
  if (t) { s_info.DistKm = (t->value->int32 == 1); info_changed = true; }
  // LeadingZero: 1 keeps "08:04" (the default), 0 shows "8:04". Reformat now rather than wait for the next minute.
  t = dict_find(iter, MESSAGE_KEY_LeadingZero);
  if (t) { s_info.NoLeadZero = (t->value->int32 == 0); info_changed = true; prv_format_time(&s_now_tm); }
  // BtBuzz: 1 double-buzzes when the phone disconnects (the default), 0 stays quiet.
  t = dict_find(iter, MESSAGE_KEY_BtBuzz);
  if (t) { s_info.NoBtBuzz = (t->value->int32 == 0); info_changed = true; }
  if (info_changed) prv_save_info();

  // Solar times: saved whenever any of them arrived, so the cache never lags what's in memory.
  bool solar_changed = false;
  t = dict_find(iter, MESSAGE_KEY_SunriseTime);
  if (t) { s_sunrise          = (time_t)t->value->int32; solar_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_SunsetTime);
  if (t) { s_sunset           = (time_t)t->value->int32; solar_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_SunriseTomorrow);
  if (t) { s_sunrise_tomorrow = (time_t)t->value->int32; solar_changed = true; }
  // The ring uses the three times as one set. A new pair can come without tomorrow's sunrise (the forecast left
  // it out); keeping the old one could put it before the new sunset, and the ring then fell back to its
  // low-battery look while the sun times showed (round 2 review, 2026-12-13: RAD-LUM2-06). Tomorrow's sunrise is
  // then taken as today's plus a day: it moves a minute or two a day, too little to see on the ring.
  if (solar_changed && s_sunrise_tomorrow <= s_sunset) s_sunrise_tomorrow = s_sunrise + SECONDS_PER_DAY;
  if (solar_changed) prv_save_solar();
  // Weather: a reading always carries its temperature, so its arrival stamps the time and saves the cache.
  bool weather_changed = false;
  t = dict_find(iter, MESSAGE_KEY_WeatherTempF);
  if (t) { s_weather_temp_f = (int)t->value->int32; weather_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_WeatherTempC);
  if (t) { s_weather_temp_c = (int)t->value->int32; weather_changed = true; }
  t = dict_find(iter, MESSAGE_KEY_WeatherCode);
  if (t) { s_weather_code = (int)t->value->int32; weather_changed = true; }
  if (weather_changed) { s_weather_ts = time(NULL); prv_save_weather(); }
  t = dict_find(iter, MESSAGE_KEY_UvIndex);
  if (t) { s_uv_index = (int)t->value->int32; s_uv_ts = time(NULL); }
  t = dict_find(iter, MESSAGE_KEY_AqiIndex);
  if (t) { s_aqi = (int)t->value->int32; s_aqi_ts = time(NULL); }
  update_env_fresh();
  if (settings_changed) prv_save_settings();
  layer_mark_dirty(s_canvas_layer);
}

static void prv_overlay_auto_hide(void *context) {
  s_overlay_timer = NULL;
  if (s_show_overlay) prv_pop_start(-1);   // shrinks away (see "Info circle pop")
}

// Shake (wrist flick): toggles the overlay in Shake mode, or shows it for OVERLAY_AUTO_HIDE_MS in the 1-minute mode.
static void accel_tap_handler(AccelAxisType axis, int32_t direction) {
  if (s_launch_on) return;   // raising the wrist during the launch shouldn't toggle the overlay
  if (s_pop_dir != 0) return;  // nor mid-pop: a second flick within OVERLAY_T_POP is the same gesture
  if (s_settings.OverlayMode == OVERLAY_SHAKE) {
    prv_pop_start(s_show_overlay ? -1 : +1);   // shrinks away if shown, else grows in
  } else if (s_settings.OverlayMode == OVERLAY_AUTO) {
    if (s_overlay_timer) { app_timer_cancel(s_overlay_timer); }
    if (!s_show_overlay) prv_pop_start(+1);    // grows in; if already shown, the minute just starts over
    s_overlay_timer = app_timer_register(OVERLAY_AUTO_HIDE_MS, prv_overlay_auto_hide, NULL);
  }
}

static void window_load(Window *window) {
  Layer *root = window_get_root_layer(window);
  s_canvas_layer = layer_create(layer_get_bounds(root));
  layer_set_update_proc(s_canvas_layer, draw_layer);
  layer_add_child(root, s_canvas_layer);
  s_tri_path = gpath_create(&s_tri_info);
  accel_tap_service_subscribe(accel_tap_handler);
}

static void window_unload(Window *window) {
  gpath_destroy(s_tri_path);
  s_tri_path = NULL;
  layer_destroy(s_canvas_layer);
}

#ifdef DEBUG_MEASURE
// Widths come from prv_text_w(), the same measure the info lines fit with.
// One log line per ~10 glyphs: "MEAS G18 0=11 1=7 ...". A space is logged as "_".
static void prv_measure_font(const char *tag, GFont f) {
  static const char glyphs[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz :,.%-+/!";
  char line[96];
  int n = 0;
  line[0] = 0;
  for (const char *g = glyphs; *g; g++) {
    char one[2] = { *g, 0 };
    n += snprintf(line + n, sizeof(line) - n, " %c=%d", (*g == ' ') ? '_' : *g, prv_text_w(one, f));
    if (n > 70) {
      APP_LOG(APP_LOG_LEVEL_INFO, "MEAS %s%s", tag, line);
      n = 0;
      line[0] = 0;
    }
  }
  if (n > 0) APP_LOG(APP_LOG_LEVEL_INFO, "MEAS %s%s", tag, line);

  // Worst-case strings for each info field (text only; the icon and its gap are separate).
  static const char *strs[] = {
    "WEDNESDAY", "WED SEP 30", "SEP 30", "99,999", "100F", "-10C", "100%", "99.9mi", "99.9km",
    "9999cal", "199bpm", "12:59pm", "13h59m", "UV 11", "AQI 500", "999%", "typ 99,999", "Zz 12h59m",
    "MMMMMMMMMM", "WWWWWWWWWW", "0000000000", "1111111111", "iiiiiiiiii",
    // 2026-11-08 additions: the middle dot TallBoy uses in combined lines (UTF-8, split literals so the hex escape
    // cannot swallow the next character), candidate shorter forms, and combo lines.
    "\xc2\xb7", " " "\xc2\xb7" " ", "100 F", "12,345 steps", "12,345 " "\xc2\xb7" " 4.2mi",
    "Mon, May 10", "Mon 5/10", "Wed, Sep 10", "WED", "MON 01", "MON MAR 01", "typ 12k", "typ 4,200", "10:00am", "10:00a", "6:23am",
    "100F " "\xc2\xb7" " UV 11", "100F " "\xc2\xb7" " UV 11 " "\xc2\xb7" " AQI 42", "100F UV 11 AQI 42", "UV 11 " "\xc2\xb7" " AQI 42"
  };
  for (unsigned i = 0; i < sizeof(strs) / sizeof(strs[0]); i++) {
    APP_LOG(APP_LOG_LEVEL_INFO, "MEAS %s \"%s\" w=%d", tag, strs[i], prv_text_w(strs[i], f));
  }
}

static void prv_debug_measure(void) {
  prv_measure_font("G18B", fonts_get_system_font(FONT_KEY_GOTHIC_18_BOLD));
  prv_measure_font("G24B", fonts_get_system_font(FONT_KEY_GOTHIC_24_BOLD));
}
#endif

static void init(void) {
  prv_load_settings();
  prv_load_info();     // after the settings: converts pre-v2.4 line fields
  prv_load_pace();
  prv_load_solar();
  prv_load_weather();   // the last reading, if any; prv_field_forms hides it once it is over ENV_MAX_AGE old

  if (s_settings.OverlayMode == OVERLAY_AUTO) {
    // The minute counts from when the info circle has grown in at the end of the launch.
    s_show_overlay  = true;
    s_overlay_timer = app_timer_register(OVERLAY_AUTO_HIDE_MS + LAUNCH_T_TOTAL_MAX, prv_overlay_auto_hide, NULL);
  } else {
    s_show_overlay = (s_settings.OverlayMode != OVERLAY_OFF);
  }

  s_window = window_create();
  window_set_window_handlers(s_window, (WindowHandlers){
    .load   = window_load,
    .unload = window_unload,
  });
  // Clear, so the system never wipes the face's last frame on its own; draw_layer paints the whole background itself.
  window_set_background_color(s_window, GColorClear);
  window_stack_push(s_window, true);

  // Keep the last finished frame on screen while a notification comes and goes (see "HOLD THE LAST FRAME").
  app_focus_service_subscribe_handlers((AppFocusHandlers){
    .will_focus = prv_will_focus,
    .did_focus  = prv_did_focus,
  });

  // Initial tick sets the time, the date (s_now_tm) and the health readings before the first draw
  time_t now = time(NULL);
  tick_handler(localtime(&now), MINUTE_UNIT);

  tick_timer_service_subscribe(MINUTE_UNIT, tick_handler);
  battery_state_service_subscribe(battery_handler);
  battery_handler(battery_state_service_peek());
  connection_service_subscribe((ConnectionHandlers) {
    .pebble_app_connection_handler = bt_handler
  });
  s_bt_connected = connection_service_peek_pebble_app_connection();
  app_message_register_inbox_received(inbox_received);
  app_message_open(768, 64);   // inbox fits a full settings message (44 keys at most, about 490 bytes as integers) plus margin; the outbox only carries the clock style (prv_report_clock_style)

  prv_launch_start();          // the face builds itself (see "LAUNCH ANIMATION")
#ifdef DEBUG_MEASURE
  prv_debug_measure();
#endif
}

static void deinit(void) {
  prv_launch_stop();
  prv_pop_stop();
  if (s_overlay_timer) { app_timer_cancel(s_overlay_timer); s_overlay_timer = NULL; }
  if (s_hold_safety)   { app_timer_cancel(s_hold_safety);   s_hold_safety   = NULL; }
  app_focus_service_unsubscribe();
  accel_tap_service_unsubscribe();
  tick_timer_service_unsubscribe();
  battery_state_service_unsubscribe();
  connection_service_unsubscribe();
  window_destroy(s_window);
}

int main(void) {
  init();
  app_event_loop();
  deinit();
}
