// ============================================================
// Radium 2 -- settings page (built on the phone, shown as a data: URL)
//
// buildUrl(platform, currentSettings, watchPlatform) returns the whole page (HTML, CSS and script) as one string.
//   platform: 'aplite' (B&W, no health), 'bw' (diorite, flint), 'emery', 'gabbro', or 'color' (basalt, chalk);
//             decides which sections appear (color pickers vs invert, overlay size choice, pace and battery options).
//   currentSettings: the last saved settings object (or null), used to pre-fill the form.
//   watchPlatform: the SDK platform name ('basalt', 'diorite', ...), or '' when unknown; decides which info line
//             options are offered (heart rate needs a sensor, which 'bw' alone can't tell).
// The layout, controls, color picker and info line options come from settings_kit.js, which the other faces share,
// so their settings pages look and work alike. This file holds what is Radium's own: its presets, its color tree,
// its outer ring options and its theme.
// On Save the page returns a JSON object whose keys are the AppMessage keys in package.json; index.js forwards it to
// the watch unchanged. Field values in the info-line dropdowns must match the FIELD_* IDs in src/c/main.c, and the
// overlay mode and size values must match OVERLAY_* there. Never reuse a retired ID.
// ============================================================
var K = require('./settings_kit');

module.exports = {
  buildUrl: function(platform, currentSettings, watchPlatform) {

    // ----------------------------------------------------------------
    // PRESETS  (4 rows x 8 = 32, narrowed from 40 on 2026-12-04)
    //
    // Key:
    //   bg   = background        obg  = overlay background
    //   tt   = time text
    //   lH/lM/lB/lS = lit hour / minute / battery / steps
    //   dH/dM/dB/dS = dim (unlit) hour / minute / battery / steps
    //   tH/tM       = leading-tick tip for hours / minutes
    //   l1/l2/l3/l4 = info line colors (outer-top / inner-top / inner-bot / outer-bot)
    //
    // The rules the set was chosen by (Sterling, 2026-12-04; see docs/design-history.md):
    //   - Each row runs in spectrum order: red, orange, yellow, green, blue, purple, then a neutral.
    //   - The time is white on dark faces and black on light ones; everything else is quieter than it.
    //   - Unlit is a shade of the lit color, at least 3:1 contrast from lit wherever the 64-color palette allows,
    //     because lit against unlit is what makes the time readable on e-paper.
    //   - Tips (the current hour and minute) take the time color: the most contrast, and they balance the time.
    //   - Info lines are a tint of the theme color, at most two colors (inner pair, outer pair), never the time color.
    //   - Hours and minutes may sit one step apart in hue where it fits, like Radium's green to cyan.
    // Radium (green hours, cyan minutes) is the default and matches prv_default_settings() in main.c.
    // ----------------------------------------------------------------
    var presets = [
      // ---- DARK (8) -- light on black ----
      { label:'Scarlet',       bg:'#000000',obg:'#000000',tt:'#ffffff',
        lH:'#ff0000',lM:'#aa0000',lB:'#aaaaaa',lS:'#aaaaaa',
        dH:'#550000',dM:'#550000',dB:'#550000',dS:'#550000',
        tH:'#ffffff',tM:'#ffffff',
        l1:'#ff5555',l2:'#ffaaaa',l3:'#ffaaaa',l4:'#ff5555' },
      { label:'Ember',         bg:'#000000',obg:'#000000',tt:'#ffffff',
        lH:'#ff5500',lM:'#ffaa00',lB:'#ff5500',lS:'#ffaa00',
        dH:'#550000',dM:'#555500',dB:'#550000',dS:'#555500',
        tH:'#ffffff',tM:'#ffffff',
        l1:'#ffaa00',l2:'#ffaa55',l3:'#ffaa55',l4:'#ffaa00' },
      { label:'Volt',          bg:'#000000',obg:'#000000',tt:'#ffffff',
        lH:'#aaff00',lM:'#ffff00',lB:'#aaff00',lS:'#ffff00',
        dH:'#555500',dM:'#555500',dB:'#555500',dS:'#555500',
        tH:'#ffffff',tM:'#ffffff',
        l1:'#aaaa55',l2:'#ffffaa',l3:'#ffffaa',l4:'#aaaa55' },
      // Radium Classic: the original all-green Radium, with its mint tips. Labelled 'Classic' so it fits its button.
      { label:'Classic',       bg:'#000000',obg:'#000000',tt:'#ffffff',
        lH:'#00ff00',lM:'#00ff00',lB:'#00ff00',lS:'#00ff00',
        dH:'#005500',dM:'#005500',dB:'#005500',dS:'#005500',
        tH:'#aaffaa',tM:'#aaffaa',
        l1:'#00ff00',l2:'#aaffaa',l3:'#aaffaa',l4:'#00ff00' },
      { label:'Radium',        bg:'#000000',obg:'#000000',tt:'#ffffff',
        lH:'#00ff00',lM:'#00ffff',lB:'#00ff00',lS:'#00ffff',
        dH:'#005500',dM:'#005555',dB:'#005500',dS:'#005555',
        tH:'#ffffff',tM:'#ffffff',
        l1:'#aaffff',l2:'#aaffaa',l3:'#aaffaa',l4:'#aaffff' },
      { label:'Cobalt',        bg:'#000000',obg:'#000000',tt:'#ffffff',
        lH:'#0055ff',lM:'#00aaff',lB:'#0055ff',lS:'#00aaff',
        dH:'#000055',dM:'#000055',dB:'#000055',dS:'#000055',
        tH:'#ffffff',tM:'#ffffff',
        l1:'#00aaff',l2:'#aaaaff',l3:'#aaaaff',l4:'#00aaff' },
      { label:'Violet',        bg:'#000000',obg:'#000000',tt:'#ffffff',
        lH:'#aa55ff',lM:'#aa55ff',lB:'#aa55ff',lS:'#aa55ff',
        dH:'#550055',dM:'#550055',dB:'#550055',dS:'#550055',
        tH:'#ffffff',tM:'#ffffff',
        l1:'#aa55aa',l2:'#ffaaff',l3:'#ffaaff',l4:'#aa55aa' },
      { label:'Slate',         bg:'#000000',obg:'#000000',tt:'#ffffff',
        lH:'#aaaaaa',lM:'#aaaaaa',lB:'#aaaaaa',lS:'#aaaaaa',
        dH:'#555555',dM:'#555555',dB:'#555555',dS:'#555555',
        tH:'#ffffff',tM:'#ffffff',
        l1:'#aaaaaa',l2:'#aaaaaa',l3:'#aaaaaa',l4:'#aaaaaa' },

      // ---- LIGHT (8) -- dark on white or cream ----
      { label:'Ruby',          bg:'#ffffff',obg:'#ffffff',tt:'#000000',
        lH:'#aa0000',lM:'#aa0000',lB:'#aa0000',lS:'#aa0000',
        dH:'#ffaaaa',dM:'#ffaaaa',dB:'#ffaaaa',dS:'#ffaaaa',
        tH:'#000000',tM:'#000000',
        l1:'#ff5555',l2:'#aa0000',l3:'#aa0000',l4:'#ff5555' },
      { label:'Amber',         bg:'#ffffff',obg:'#ffffff',tt:'#000000',
        lH:'#ff5500',lM:'#ff5500',lB:'#ff5500',lS:'#ff5500',
        dH:'#ffffaa',dM:'#ffffaa',dB:'#ffffaa',dS:'#ffffaa',
        tH:'#000000',tM:'#000000',
        l1:'#aa5500',l2:'#aa5500',l3:'#aa5500',l4:'#aa5500' },
      { label:'Sepia',         bg:'#ffffaa',obg:'#ffffaa',tt:'#000000',
        lH:'#550000',lM:'#550000',lB:'#550000',lS:'#550000',
        dH:'#ffaa55',dM:'#ffaa55',dB:'#ffaa55',dS:'#ffaa55',
        tH:'#000000',tM:'#000000',
        l1:'#aa5500',l2:'#aa5500',l3:'#aa5500',l4:'#aa5500' },
      { label:'Jade',          bg:'#ffffff',obg:'#ffffff',tt:'#000000',
        lH:'#005500',lM:'#005500',lB:'#005500',lS:'#005500',
        dH:'#aaffaa',dM:'#aaffaa',dB:'#aaffaa',dS:'#aaffaa',
        tH:'#000000',tM:'#000000',
        l1:'#00aa55',l2:'#005500',l3:'#005500',l4:'#00aa55' },
      { label:'Sapphire',      bg:'#ffffff',obg:'#ffffff',tt:'#000000',
        lH:'#0000aa',lM:'#5555ff',lB:'#555555',lS:'#555555',
        dH:'#aaaaff',dM:'#aaffff',dB:'#aaaaff',dS:'#aaffff',
        tH:'#000000',tM:'#000000',
        l1:'#5555ff',l2:'#0000aa',l3:'#0000aa',l4:'#5555ff' },
      { label:'Lavender',      bg:'#ffffff',obg:'#ffffff',tt:'#000000',
        lH:'#aa00ff',lM:'#aa00ff',lB:'#aa00ff',lS:'#aa00ff',
        dH:'#ffaaff',dM:'#ffaaff',dB:'#ffaaff',dS:'#ffaaff',
        tH:'#000000',tM:'#000000',
        l1:'#aa55aa',l2:'#aa00ff',l3:'#aa00ff',l4:'#aa55aa' },
      { label:'Rose',          bg:'#ffffff',obg:'#ffffff',tt:'#000000',
        lH:'#aa0055',lM:'#aa0055',lB:'#aa0055',lS:'#aa0055',
        dH:'#ffaaff',dM:'#ffaaff',dB:'#ffaaff',dS:'#ffaaff',
        tH:'#000000',tM:'#000000',
        l1:'#ff0055',l2:'#aa0055',l3:'#aa0055',l4:'#ff0055' },
      { label:'Paper',         bg:'#ffffff',obg:'#ffffff',tt:'#000000',
        lH:'#555555',lM:'#555555',lB:'#555555',lS:'#555555',
        dH:'#aaaaaa',dM:'#aaaaaa',dB:'#aaaaaa',dS:'#aaaaaa',
        tH:'#000000',tM:'#000000',
        l1:'#555555',l2:'#555555',l3:'#555555',l4:'#555555' },

      // ---- COLORS (8) -- on a colored background; the unlit track is engraved (darker or lighter than the background) ----
      { label:'Crimson',       bg:'#aa0000',obg:'#aa0000',tt:'#ffffff',
        lH:'#ffaaaa',lM:'#ffaaaa',lB:'#ffaaaa',lS:'#ffaaaa',
        dH:'#550000',dM:'#550000',dB:'#550000',dS:'#550000',
        tH:'#ffffff',tM:'#ffffff',
        l1:'#ffaaaa',l2:'#ffaaaa',l3:'#ffaaaa',l4:'#ffaaaa' },
      { label:'Flame',         bg:'#ff5500',obg:'#ff5500',tt:'#000000',
        lH:'#550000',lM:'#550000',lB:'#550000',lS:'#550000',
        dH:'#ffaa55',dM:'#ffaa55',dB:'#ffaa55',dS:'#ffaa55',
        tH:'#000000',tM:'#000000',
        l1:'#550000',l2:'#550000',l3:'#550000',l4:'#550000' },
      { label:'Solar',         bg:'#ffff55',obg:'#ffff55',tt:'#000000',
        lH:'#aa5500',lM:'#aa5500',lB:'#aa5500',lS:'#aa5500',
        dH:'#ffffaa',dM:'#ffffaa',dB:'#ffffaa',dS:'#ffffaa',
        tH:'#000000',tM:'#000000',
        l1:'#aa5500',l2:'#550000',l3:'#550000',l4:'#aa5500' },
      { label:'Forest',        bg:'#005500',obg:'#005500',tt:'#ffffff',
        lH:'#aaffaa',lM:'#aaffaa',lB:'#aaffaa',lS:'#aaffaa',
        dH:'#000000',dM:'#000000',dB:'#000000',dS:'#000000',
        tH:'#ffffff',tM:'#ffffff',
        l1:'#aaffaa',l2:'#aaffaa',l3:'#aaffaa',l4:'#aaffaa' },
      { label:'Teal',          bg:'#005555',obg:'#005555',tt:'#ffffff',
        lH:'#aaffff',lM:'#aaffff',lB:'#aaffff',lS:'#aaffff',
        dH:'#000000',dM:'#000000',dB:'#000000',dS:'#000000',
        tH:'#ffffff',tM:'#ffffff',
        l1:'#aaffff',l2:'#aaffff',l3:'#aaffff',l4:'#aaffff' },
      { label:'Sky',           bg:'#55aaff',obg:'#55aaff',tt:'#000000',
        lH:'#000055',lM:'#000055',lB:'#000055',lS:'#000055',
        dH:'#aaffff',dM:'#aaffff',dB:'#aaffff',dS:'#aaffff',
        tH:'#000000',tM:'#000000',
        l1:'#000055',l2:'#000055',l3:'#000055',l4:'#000055' },
      { label:'Midnight',      bg:'#0000aa',obg:'#0000aa',tt:'#ffffff',
        lH:'#00ffff',lM:'#aaaaff',lB:'#00ffff',lS:'#aaaaff',
        dH:'#000055',dM:'#000055',dB:'#000055',dS:'#000055',
        tH:'#ffffff',tM:'#ffffff',
        l1:'#00ffff',l2:'#aaffff',l3:'#aaffff',l4:'#00ffff' },
      { label:'Plum',          bg:'#550055',obg:'#550055',tt:'#ffffff',
        lH:'#ff55ff',lM:'#ff55ff',lB:'#ff55ff',lS:'#ff55ff',
        dH:'#000000',dM:'#000000',dB:'#000000',dS:'#000000',
        tH:'#ffffff',tM:'#ffffff',
        l1:'#ff55ff',l2:'#ffaaff',l3:'#ffaaff',l4:'#ff55ff' },

      // ---- SPECIAL (8) -- many colors, on purpose ----
      { label:'Inferno',       bg:'#000000',obg:'#000000',tt:'#ffffff',
        lH:'#ff0000',lM:'#ff5500',lB:'#ffaa00',lS:'#aaff00',
        dH:'#550000',dM:'#550000',dB:'#550000',dS:'#550000',
        tH:'#ffffff',tM:'#ffffff',
        l1:'#aaaaaa',l2:'#ffaa00',l3:'#ffaa00',l4:'#aaaaaa' },
      { label:'Rainbow',       bg:'#000000',obg:'#000000',tt:'#ffffff',
        lH:'#ff0000',lM:'#ffaa00',lB:'#00ff00',lS:'#00ffff',
        dH:'#550000',dM:'#555500',dB:'#550000',dS:'#555500',
        tH:'#ffffff',tM:'#ffffff',
        l1:'#aaaaaa',l2:'#ffaa55',l3:'#aaaaaa',l4:'#aaaaaa' },
      { label:'GoldEye',       bg:'#000000',obg:'#005500',tt:'#ffffff',
        lH:'#ff5500',lM:'#00aaff',lB:'#aaff00',lS:'#aaff00',
        dH:'#550000',dM:'#0000aa',dB:'#550000',dS:'#0000aa',
        tH:'#ffffff',tM:'#ffffff',
        l1:'#aaff00',l2:'#aaff00',l3:'#aaff00',l4:'#aaff00' },
      { label:'Poison',        bg:'#550055',obg:'#550055',tt:'#ffffff',
        lH:'#aaff00',lM:'#00ff55',lB:'#aaff00',lS:'#00ff55',
        dH:'#000000',dM:'#000000',dB:'#000000',dS:'#000000',
        tH:'#ffffff',tM:'#ffffff',
        l1:'#55aa55',l2:'#aaffaa',l3:'#aaffaa',l4:'#55aa55' },
      { label:'Aurora',        bg:'#000000',obg:'#000000',tt:'#ffffff',
        lH:'#00ff55',lM:'#00ffff',lB:'#00aaff',lS:'#aaffaa',
        dH:'#005500',dM:'#005555',dB:'#005500',dS:'#005555',
        tH:'#ffffff',tM:'#ffffff',
        l1:'#aaffff',l2:'#aaffaa',l3:'#aaffaa',l4:'#aaffff' },
      { label:'Ocean',         bg:'#000000',obg:'#000000',tt:'#ffffff',
        lH:'#00aaff',lM:'#00ffff',lB:'#00aaff',lS:'#00aaff',
        dH:'#000055',dM:'#005555',dB:'#000055',dS:'#005555',
        tH:'#ffffff',tM:'#ffffff',
        l1:'#00aaff',l2:'#aaffff',l3:'#aaffff',l4:'#00aaff' },
      { label:'Neon',          bg:'#000000',obg:'#000000',tt:'#ffffff',
        lH:'#00ff00',lM:'#ff00ff',lB:'#00ffff',lS:'#ff55ff',
        dH:'#005500',dM:'#550055',dB:'#005500',dS:'#550055',
        tH:'#ffffff',tM:'#ffffff',
        l1:'#ffaaff',l2:'#aaffaa',l3:'#aaffaa',l4:'#ffaaff' },
      { label:'Prism',         bg:'#000000',obg:'#000000',tt:'#ffffff',
        lH:'#ff0000',lM:'#00ffff',lB:'#aaff00',lS:'#aa00ff',
        dH:'#550000',dM:'#005555',dB:'#550000',dS:'#005555',
        tH:'#ffffff',tM:'#ffffff',
        l1:'#aaffff',l2:'#ffaaaa',l3:'#ffaaaa',l4:'#aaffff' },
    ];

    // ----------------------------------------------------------------
    // What this watch has. platform is the coarse kind from index.js; watchPlatform the SDK name ('' if unknown).
    // ----------------------------------------------------------------
    var isAplite = (platform === 'aplite');
    var isColorWatch = (platform !== 'aplite' && platform !== 'bw');
    var hasSizeChoice = (platform === 'emery' || platform === 'gabbro');
    var isChalk = (watchPlatform === 'chalk');   // the round 180 px watch: Small or Medium (no Large font there)
    var cur = currentSettings || {};
    // A saved value if there is one, else the default (the defaults mirror the watch's own, in main.c).
    function saved(key, dflt) { return cur[key] !== undefined ? cur[key] : dflt; }
    // The info line picker needs the SDK name; when it is unknown, fall back on what the coarse kind tells us.
    var infoPlatform = watchPlatform || (isAplite ? 'aplite' : '');

    // ----------------------------------------------------------------
    // INFO DISPLAY: when the overlay shows, and its size.
    // Overlay mode values match OVERLAY_* in main.c: 0 always on, 1 always off, 2 shake toggles, 3 shake shows it for
    // a minute ("1 min", the default from v2.4). Names and order match TallBoy's page.
    // Overlay size values match OVERLAY_* there: 0 Small, 1 Medium (was "Large" through v2.3.1, same look),
    // 2 Large (regular LECO_60 time). Emery and gabbro offer all three; gabbro defaults to Large, emery to Medium.
    // Chalk offers Small (its default) and Medium, the sizes the watch can draw there. The 144x168 rects draw Small only.
    // ----------------------------------------------------------------
    var infoDisplay = K.caption('Show')
      + K.radios('overlay', [{ label: 'On', value: 0 }, { label: 'Off', value: 1 },
                             { label: 'Shake', value: 2 }, { label: '1 min', value: 3 }], saved('OverlayMode', 3))
      + K.note('1 min shows the time alone at rest and the info for a minute after a shake. Shake toggles it.')
      + (hasSizeChoice
          ? K.caption('Overlay size')
            + K.radios('osize', [{ label: 'Small', value: 0 }, { label: 'Medium', value: 1 }, { label: 'Large', value: 2 }],
                       saved('OverlaySize', platform === 'gabbro' ? 2 : 1))
          : isChalk
            ? K.caption('Overlay size')
              + K.radios('osize', [{ label: 'Small', value: 0 }, { label: 'Medium', value: 1 }],
                         Math.min(saved('OverlaySize', 0), 1))
            : '');

    // ----------------------------------------------------------------
    // INFO LINES: four lines, outer top, inner top, inner bottom, outer bottom. Combos only fit the inner two.
    // Units: temperature defaults to °F (as before v2.4); distance follows the phone's language (miles for US English,
    // km otherwise), which matches the watch's own default from its locale. Distance is hidden without Health.
    // ----------------------------------------------------------------
    var lang = '';
    try { lang = (navigator.language || '').toLowerCase(); } catch (e) {}
    var lineDefaults = [0, 1, 2, 0];
    var infoLines = '';
    for (var n = 1; n <= 4; n++) {
      infoLines += K.field('Line ' + n, K.infoSelect('Line' + n + 'Field', saved('Line' + n + 'Field', lineDefaults[n - 1]),
                                                     { platform: infoPlatform, combos: (n === 2 || n === 3) }));
    }
    infoLines += K.caption('Temperature')
      + K.radios('tunit', [{ label: '°F', value: 0 }, { label: '°C', value: 1 }], saved('TempUnit', 0))
      + (isAplite ? ''
          : K.caption('Distance')
            + K.radios('dunit', [{ label: 'Miles', value: 0 }, { label: 'Kilometers', value: 1 }],
                       saved('DistUnit', (lang && lang !== 'en-us') ? 1 : 0)));

    // ----------------------------------------------------------------
    // PRESETS and COLORS (color watches). Colors live in the page's COLORS map as '#rrggbb' and are sent as
    // 0xRRGGBB integers. The tree mirrors how the face is lit: Text, Lit (ticks and ring), Unlit, Base.
    // A row with a swatch and children sets all its children at once (CASCADE below).
    // ----------------------------------------------------------------
    var presetRows = [
      { label: 'Dark',    presets: presets.slice(0, 8) },
      { label: 'Light',   presets: presets.slice(8, 16) },
      { label: 'Color',   presets: presets.slice(16, 24) },
      { label: 'Special', presets: presets.slice(24, 32) }
    ].map(function(row) {
      return { label: row.label, presets: row.presets.map(function(p) {
        return { label: p.label, bg: p.bg, edge: p.lM, text: p.tt,
                 pip: (p.lH === p.lM) ? p.lH : 'linear-gradient(90deg,' + p.lH + ' 50%,' + p.lM + ' 50%)' };
      }) };
    });
    var colorTree = K.tree([
      { id: 'text', label: 'Text', key: 'TextAll', kids: [
        { label: 'Time', key: 'TimeColor' },
        { id: 'infolines', label: 'Info Lines', key: 'InfoLinesAll', kids: [
          { label: 'Line 1', key: 'Line1Color' }, { label: 'Line 2', key: 'Line2Color' },
          { label: 'Line 3', key: 'Line3Color' }, { label: 'Line 4', key: 'Line4Color' }] }] },
      { id: 'lit', label: 'Lit', key: 'LitAll', kids: [
        { id: 'litticks', label: 'Time Ticks', key: 'LitTicks', kids: [
          { id: 'lithours', label: 'Hours', key: 'LitHourColor', kids: [{ label: 'Leading tick', key: 'HourTipColor' }] },
          { id: 'litminutes', label: 'Minutes', key: 'LitMinuteColor', kids: [{ label: 'Leading tick', key: 'MinuteTipColor' }] }] },
        { id: 'litring', label: 'Outer Ring', key: 'LitRing', kids: [
          { label: 'Battery / Day', key: 'LitBatteryColor' }, { label: 'Steps / Night', key: 'LitStepsColor' }]
          .concat(isColorWatch ? [{ label: 'Pace marker', key: 'PaceMarkerColor' }] : []) }] },
      { id: 'dim', label: 'Unlit', key: 'DimAll', kids: [
        { id: 'dimticks', label: 'Time Ticks', key: 'DimTicks', kids: [
          { label: 'Hours', key: 'DimHourColor' }, { label: 'Minutes', key: 'DimMinuteColor' }] },
        { id: 'dimring', label: 'Outer Ring', key: 'DimRing', kids: [
          { label: 'Battery / Day', key: 'DimBatteryColor' }, { label: 'Steps / Night', key: 'DimStepsColor' }] }] },
      { id: 'base', label: 'Base', key: 'BaseAll', kids: [
        { label: 'Overlay', key: 'OverlayColor' }, { label: 'Background', key: 'BackgroundColor' }] }
    ]);

    // Starting colors: the Radium preset, then any saved colors. Older saves have no pace marker color: it starts
    // from the time color, which is what presets set it to.
    var COLOR_KEYS = {
      BackgroundColor: '#000000', OverlayColor: '#000000', TimeColor: '#ffffff',
      LitHourColor: '#00ff00', LitMinuteColor: '#00ffff', LitBatteryColor: '#00ff00', LitStepsColor: '#00ffff',
      DimHourColor: '#005500', DimMinuteColor: '#005555', DimBatteryColor: '#005500', DimStepsColor: '#005555',
      HourTipColor: '#ffffff', MinuteTipColor: '#ffffff',
      Line1Color: '#aaffff', Line2Color: '#aaffaa', Line3Color: '#aaffaa', Line4Color: '#aaffff', PaceMarkerColor: '#ffffff'
    };
    var colors = {};
    Object.keys(COLOR_KEYS).forEach(function(k) { colors[k] = cur[k] !== undefined ? K.intToHex(cur[k]) : COLOR_KEYS[k]; });
    if (cur.PaceMarkerColor === undefined && cur.TimeColor !== undefined) colors.PaceMarkerColor = K.intToHex(cur.TimeColor);

    // ----------------------------------------------------------------
    // OUTER RING: on or off, what it shows, and the pace and battery options.
    // Ring mode values match main.c: 0 steps & battery, 1 sunrise & sunset. Pace needs Health (not aplite); pace
    // color and battery colors need a color screen. Pace options default on, battery colors off, as on the watch.
    // ----------------------------------------------------------------
    var outerRing = K.toggle('ShowRing', 'Show outer ring', saved('ShowRing', isAplite ? 0 : 1))
      + K.note('When hidden, the tick art reaches the screen edge.')
      + K.radios('ringmode', [{ label: 'Steps & Battery', value: 0 }, { label: 'Sunrise & Sunset', value: 1 }], saved('RingMode', 0))
      + (isAplite ? ''
          : (isColorWatch ? K.toggle('PaceColor', 'Color steps by pace', saved('PaceColor', 1)) : '')
            + K.toggle('PaceMarker', 'Pace marker on ring', saved('PaceMarker', 1))
            + K.note('Pace compares your steps so far today with a typical day (same weekday, last 4 weeks). '
              + 'Steps &amp; Battery ring only. The marker shows where a typical day would put you; its color is under '
              + 'Colors &rarr; Lit &rarr; Outer Ring.'))
      + (isColorWatch
          ? K.toggle('BattColorOverride', 'Battery level colors', saved('BattColorOverride', 0))
            + K.note('Red up to 20%, yellow up to 50%, green above. Battery ring only. On light themes it uses darker '
              + 'colors and a pale unfilled track.')
          : '');

    // ----------------------------------------------------------------
    // The page.
    // ----------------------------------------------------------------
    var body = K.header('Radium', '2')
      + K.section('Info Display', infoDisplay)
      + K.section('Info Lines', infoLines)
      + (isColorWatch
          ? K.section('Presets', K.presetGrid(presetRows)) + K.section('Colors', colorTree)
          : K.section('Display', K.toggle('InvertBW', 'Invert (white background, black ticks)', saved('InvertBW', 0))))
      + K.section('Outer Ring', outerRing)
      + (isAplite ? '' : K.section('Health', K.slider('StepGoal', 'Daily step goal', 1000, 30000, 500, saved('StepGoal', 10000))));

    // Page script: color data, the mixed swatches, presets, and save. Keys sent on save are the AppMessage keys in
    // package.json; index.js forwards the object to the watch unchanged.
    var script = 'var IS_COLOR=' + isColorWatch + ',SAVED_INVERT=' + (saved('InvertBW', 0) ? 1 : 0) + ';'
      + 'var PRESETS=' + JSON.stringify(presets) + ';'
      + 'COLORS=' + JSON.stringify(colors) + ';'
      + 'CASCADE={LitAll:["LitHourColor","LitMinuteColor","LitBatteryColor","LitStepsColor","HourTipColor","MinuteTipColor"],'
      +   'LitTicks:["LitHourColor","LitMinuteColor","HourTipColor","MinuteTipColor"],'
      +   'LitRing:["LitBatteryColor","LitStepsColor"],'
      +   'LitHourColor:["LitHourColor","HourTipColor"],LitMinuteColor:["LitMinuteColor","MinuteTipColor"],'
      +   'DimAll:["DimHourColor","DimMinuteColor","DimBatteryColor","DimStepsColor"],'
      +   'DimTicks:["DimHourColor","DimMinuteColor"],DimRing:["DimBatteryColor","DimStepsColor"],'
      +   'TextAll:["TimeColor","Line1Color","Line2Color","Line3Color","Line4Color"],'
      +   'BaseAll:["BackgroundColor","OverlayColor"],'
      +   'InfoLinesAll:["Line1Color","Line2Color","Line3Color","Line4Color"]};'
      + 'LABELS={LitAll:"Lit",LitTicks:"Time Ticks",LitRing:"Outer Ring",LitHourColor:"Hours",LitMinuteColor:"Minutes",'
      +   'DimAll:"Unlit",DimTicks:"Time Ticks",DimRing:"Outer Ring",TextAll:"Text",BaseAll:"Base",InfoLinesAll:"Info Lines"};'
      // The "set all" swatches show the colors they hold: split in two, or in quarters.
      + 'function onColors(){var c=COLORS;'
      +   'K.split("LitTicks",c.LitHourColor,c.LitMinuteColor);K.split("LitRing",c.LitBatteryColor,c.LitStepsColor);'
      +   'K.quad("LitAll",c.LitHourColor,c.LitMinuteColor,c.LitBatteryColor,c.LitStepsColor);'
      +   'K.split("DimTicks",c.DimHourColor,c.DimMinuteColor);K.split("DimRing",c.DimBatteryColor,c.DimStepsColor);'
      +   'K.quad("DimAll",c.DimHourColor,c.DimMinuteColor,c.DimBatteryColor,c.DimStepsColor);'
      +   'K.split("TextAll",c.TimeColor,c.Line2Color);K.split("BaseAll",c.BackgroundColor,c.OverlayColor);'
      +   'K.quad("InfoLinesAll",c.Line1Color,c.Line2Color,c.Line3Color,c.Line4Color);}'
      // A preset sets every color; the pace marker follows the time text.
      + 'function applyPreset(i){var p=PRESETS[i],m={BackgroundColor:p.bg,OverlayColor:p.obg,TimeColor:p.tt,PaceMarkerColor:p.tt,'
      +   'Line1Color:p.l1,Line2Color:p.l2,Line3Color:p.l3,Line4Color:p.l4,'
      +   'LitHourColor:p.lH,LitMinuteColor:p.lM,LitBatteryColor:p.lB,LitStepsColor:p.lS,'
      +   'DimHourColor:p.dH,DimMinuteColor:p.dM,DimBatteryColor:p.dB,DimStepsColor:p.dS,HourTipColor:p.tH,MinuteTipColor:p.tM};'
      +   'for(var k in m)COLORS[k]=m[k];K.paintAll();}'
      // Invert only shows on black & white watches; elsewhere the saved value is sent back as it was.
      + 'function save(){var c=COLORS,s={OverlayMode:rad("overlay"),RingMode:rad("ringmode"),'
      +   'InvertBW:document.getElementById("InvertBW")?tog("InvertBW"):SAVED_INVERT,ShowRing:tog("ShowRing"),OverlaySize:rad("osize"),'
      +   'PaceColor:tog("PaceColor"),PaceMarker:tog("PaceMarker"),BattColorOverride:tog("BattColorOverride"),'
      +   'StepGoal:sel("StepGoal")||10000,'
      +   'Line1Field:sel("Line1Field"),Line2Field:sel("Line2Field"),Line3Field:sel("Line3Field"),Line4Field:sel("Line4Field"),'
      +   'TempUnit:rad("tunit"),DistUnit:rad("dunit")};'
      // Colors go too on black & white watches (the watch ignores them there), except the two that only exist in color.
      +   'for(var k in c)s[k]=K.int(c[k]);'
      +   'if(!document.querySelector(\'input[name="dunit"]\'))delete s.DistUnit;'
      +   'if(!IS_COLOR){delete s.PaceMarkerColor;delete s.BattColorOverride;}'
      +   'K.close(s);}'
      + 'K.paintAll();';

    return K.dataUrl(K.page({
      title: 'Radium 2',
      // Radium's theme echoes the old radium-dial watches it is named after: a near-black dial, mint lume green,
      // a soft glow on the name, and aged-lume section titles.
      theme: { accent: '#aaffaa', ink: '#000000',
               css: 'body{background:#0b0d0b}'
                  + 'h1{text-transform:uppercase;letter-spacing:3px;font-weight:800}'
                  + 'h1 span{text-shadow:0 0 6px rgba(170,255,170,.75),0 0 14px rgba(0,255,0,.35)}'
                  + 'h2{color:#7f9a7f}'
                  + '.card{background:#151915;box-shadow:inset 0 0 0 1px #1f2a1f}'
                  + '.row,.field,.tr{border-bottom-color:#1d241d}' },
      body: body,
      script: script,
      colors: isColorWatch
    }));
  }
};
