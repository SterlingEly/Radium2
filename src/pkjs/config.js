// ============================================================
// Radium 2 -- settings page (built on the phone, shown as a data: URL)
//
// buildUrl(platform, currentSettings, watchPlatform, clock24h) returns the whole page (HTML, CSS and script) as one
// string.
//   platform: 'aplite' (B&W, no health), 'bw' (diorite, flint), 'emery', 'gabbro', or 'color' (basalt, chalk);
//             decides which sections appear (color pickers vs invert, overlay size choice, pace and battery options).
//   currentSettings: the last saved settings object (or null), used to pre-fill the form.
//   watchPlatform: the SDK platform name ('basalt', 'diorite', ...), or '' when unknown; decides which info line
//             options are offered (heart rate needs a sensor, which 'bw' alone can't tell).
//   clock24h: true if the watch last reported a 24-hour clock, false for 12-hour, null if it never has. On a 24-hour
//             watch the Time section (the 12-hour leading-zero choice) is left out, since it does nothing there.
// The layout, controls, color picker and info line options come from settings_kit.js, which the other faces share,
// so their settings pages look and work alike. This file holds what is Radium's own: its presets, its color tree,
// its outer ring options and its theme.
// On Save the page returns a JSON object whose keys are the AppMessage keys in package.json; index.js forwards it to
// the watch unchanged. Field values in the info-line dropdowns must match the FIELD_* IDs in src/c/main.c, and the
// overlay mode and size values must match OVERLAY_* there. Never reuse a retired ID.
// ============================================================
var K = require('./settings_kit');
var Preview = require('./preview');   // the live preview at the top of the page

module.exports = {
  buildUrl: function(platform, currentSettings, watchPlatform, clock24h) {

    // ----------------------------------------------------------------
    // ----------------------------------------------------------------
    // PRESETS: the 32 shared themes in settings_kit.js (THEMES), in four rows of eight. Their fields are named
    // for Radium's color slots, so Radium uses them as they are. The kit's header gives the rules they follow.
    // Radium (green hours, cyan minutes, index 4) is the default and matches prv_default_settings() in main.c;
    // Classic (index 3) is the original all-green Radium.
    // ----------------------------------------------------------------
    var presets = K.THEMES;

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
    // ----------------------------------------------------------------
    // TIME: the hour on a 12-hour clock. LeadingZero 1 keeps "08:04" (the default), 0 drops the zero and the
    // time recenters. One switch (2026-12-22; Sterling found the two "08:04" / "8:04" buttons unclear), the same
    // control as TallBoy's page.
    // ----------------------------------------------------------------
    var time = K.toggle('lzero', 'Leading zero', saved('LeadingZero', 1))
      + K.note('On shows 08:04, off shows 8:04. Only for 12-hour time: 24-hour time always shows two digits, '
             + 'and the clock follows your Pebble\'s 12/24-hour setting.');

    var infoDisplay = K.caption('Show')
      + K.radios('overlay', [{ label: 'On', value: 0 }, { label: 'Off', value: 1 },
                             { label: 'Shake', value: 2 }, { label: '1 min', value: 3 }], saved('OverlayMode', 2))   // Shake by default (2026-12-10), as in main.c
      + K.note('Shake: a shake shows or hides the info. 1 min: the info shows for a minute when the face opens and after each shake.')
      + '<div id="osize-wrap">'
      + (hasSizeChoice
          ? K.caption('Overlay size')
            + K.radios('osize', [{ label: 'Small', value: 0 }, { label: 'Medium', value: 1 }, { label: 'Large', value: 2 }],
                       saved('OverlaySize', platform === 'gabbro' ? 2 : 1))
          : isChalk
            ? K.caption('Overlay size')
              + K.radios('osize', [{ label: 'Small', value: 0 }, { label: 'Medium', value: 1 }],
                         Math.min(saved('OverlaySize', 0), 1))
            : '')
      + '</div>';

    // ----------------------------------------------------------------
    // ALERTS: the double buzz when the phone disconnects (on by default; skipped in Quiet Time). Same switch, same
    // place, on TallBoy and Bar Graph.
    // ----------------------------------------------------------------
    var alerts = K.toggle('BtBuzz', 'Buzz on Bluetooth loss', saved('BtBuzz', 1))
      + K.note('Two short buzzes when your phone disconnects. Never during Quiet Time.');

    // ----------------------------------------------------------------
    // INFO LINES: four lines, outer top, inner top, inner bottom, outer bottom. Combos only fit the inner two.
    // UNITS: temperature defaults to °F (as before v2.4); distance, until it is saved, follows the phone's language
    // (miles for US English, km otherwise). That is only a guess at the watch's own default, which comes from the
    // watch's locale, and the two can differ (a phone in en-GB, a watch in en_US). So an unsaved, untouched distance
    // choice is left out of the save and the watch keeps its own (round 2 review, 2026-12-13: AR2-RAD-06).
    // Distance is hidden without Health.
    // ----------------------------------------------------------------
    var lang = '';
    try { lang = (navigator.language || '').toLowerCase(); } catch (e) {}
    var distGuess = (lang && lang !== 'en-us') ? 1 : 0;
    var distUnsaved = saved('DistUnit', undefined) === undefined;
    // Four lines by default (2026-12-09, Sterling's everyday layout): temperature, day and date, typical steps
    // by now, today's steps. Aplite has no step counter, so it takes battery and the Bluetooth rune instead.
    // IDs as in main.c FIELD_*; keep in step with prv_default_settings().
    var lineDefaults = isAplite ? [4, 3, 15, 16] : [4, 3, 8, 6];
    // Main plus extra (kit 10, 2026-12-24): the two inner lines (2 and 3, the widest, where the combos fit) also get
    // "+ if there's room", an extra that joins the line's value when the pair fits. The nine combos that split into
    // a main and an extra leave those two pickers; index.js moves a saved one over (loadSaved).
    var lineX = saved('LineExtra', [0, 0, 0, 0]);
    var infoLines = K.note('"+ if there\'s room" adds a second reading to a line, when both fit. When they don\'t, the line shows its main value alone.');
    for (var n = 1; n <= 4; n++) {
      var inner = (n === 2 || n === 3), main = saved('Line' + n + 'Field', lineDefaults[n - 1]);
      infoLines += K.field('Line ' + n, K.infoSelect('Line' + n + 'Field', main,
                                                     { platform: infoPlatform, combos: inner, split: inner }))
        + (inner ? '<div id="xrow' + n + '">' + K.field('+ if there\'s room', K.extraSelect('x' + n, main, lineX[n - 1] || 0, infoPlatform)) + '</div>' : '');
    }
    // Units get their own section after the lines, as on TallBoy's page (2027-01-01 self review: both pages list
    // them the same way).
    var units = K.caption('Temperature')
      + K.radios('tunit', [{ label: '°F', value: 0 }, { label: '°C', value: 1 }], saved('TempUnit', 0))
      + (isAplite ? ''
          : K.caption('Distance')
            + K.radios('dunit', [{ label: 'Miles', value: 0 }, { label: 'Kilometers', value: 1 }],
                       saved('DistUnit', distGuess)));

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
    // Ring mode values match main.c: 0 steps & battery, 1 sunrise & sunset. Aplite has no step counter, so its first
    // choice is called just "Battery" there (the steps half stays empty); there the ring is hidden by default and, when shown,
    // opens on sunrise & sunset, as on the watch (Sterling, 2026-12-12). Pace needs Health (not aplite); pace color
    // and battery colors need a color screen. Pace options and battery colors default on, as on the watch (battery
    // colors since 2026-12-09, Sterling; off before).
    // ----------------------------------------------------------------
    var outerRing = K.toggle('ShowRing', 'Show outer ring', saved('ShowRing', isAplite ? 0 : 1))
      + K.note('When hidden, the tick art reaches the screen edge.')
      // Everything below the switch only matters with the ring on, and the pace and battery options only on the steps
      // & battery ring; the page script (relevance()) hides what doesn't apply as the choices change.
      + '<div id="ring-opts">'
      + K.radios('ringmode', [{ label: isAplite ? 'Battery' : 'Steps & Battery', value: 0 }, { label: 'Sunrise & Sunset', value: 1 }], saved('RingMode', isAplite ? 1 : 0))
      + '<div id="steps-ring-opts">'
      + (isAplite ? ''
          : (isColorWatch ? K.toggle('PaceColor', 'Color steps by pace', saved('PaceColor', 1)) : '')
            + K.toggle('PaceMarker', 'Pace marker on ring', saved('PaceMarker', 1))
            + K.note('Pace compares your steps so far today with a typical day (same weekday, last 4 weeks). '
              + 'Steps &amp; Battery ring only. The marker shows where a typical day would put you; its color is under '
              + 'Colors &rarr; Lit &rarr; Outer Ring.'))
      + (isColorWatch
          ? K.toggle('BattColorOverride', 'Battery level colors', saved('BattColorOverride', 1))
            + K.note('Red up to 20%, yellow up to 50%, green above. Battery ring only, and only the lit part: the '
              + 'unfilled track keeps your theme\'s color. On light themes it uses darker shades.')
          : '')
      + '</div></div>';

    // ----------------------------------------------------------------
    // The page.
    // ----------------------------------------------------------------
    // The live preview (preview.js): the face drawn by its own code, pinned at the top of the page. Only watches
    // with a preview build get one; the rest of the page is the same either way.
    var pv = Preview.previewParts(watchPlatform);
    var body = K.header('Radium', '2')
      + (pv ? pv.html : '')
      + K.section('Info Display', infoDisplay)
      + K.section('Info Lines', infoLines, 'info-lines')
      + K.section('Units', units, 'units-sect')
      + (isColorWatch
          ? K.section('Presets', K.presetGrid(presetRows)) + K.section('Colors', colorTree)
          : K.section('Display', K.caption('Theme') + K.radios('inv', [{ label: 'White on black', value: 0 }, { label: 'Black on white', value: 1 }], saved('InvertBW', 0) ? 1 : 0)))
      + K.section('Outer Ring', outerRing)
      + (isAplite ? '' : K.section('Health', K.slider('StepGoal', 'Daily step goal', 1000, 30000, 500, saved('StepGoal', 10000)), 'health'))
      // Time sits low in the menu (Sterling, 2026-12-22: "let's move it lower in the menu"): it holds
      // only the leading zero switch, which most people set once. 12-hour watches only
      // (Sterling, 2026-12-11: "Hide it" on 24-hour watches).
      + (clock24h === true ? '' : K.section('Time', time))
      + K.section('Alerts', alerts);

    // Page script: color data, the mixed swatches, presets, and save. Keys sent on save are the AppMessage keys in
    // package.json; index.js forwards the object to the watch unchanged.
    var script = 'var SAVED_X=' + JSON.stringify(lineX) + ';'
      + 'var IS_COLOR=' + isColorWatch + ',SAVED_INVERT=' + (saved('InvertBW', 0) ? 1 : 0)
      + ',SAVED_LZERO=' + (saved('LeadingZero', 1) ? 1 : 0)
      // The distance radio's starting value when it shows only the phone-language guess, else -1 (see INFO LINES).
      + ',DIST_GUESS=' + (distUnsaved ? distGuess : -1) + ',DIST_TOUCHED=0;'
      + 'document.addEventListener("change",function(e){if(e.target&&e.target.name==="dunit")DIST_TOUCHED=1;});'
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
      // The theme radios (white on black / black on white, the same two as every sibling face since 2026-12-07) only
      // show on black & white watches; elsewhere the saved value is sent back as it was.
      // collect() reads the page into the settings object; Save sends it, and the live preview draws it.
      + 'function collect(){var c=COLORS,s={OverlayMode:rad("overlay"),RingMode:rad("ringmode"),'
      +   'InvertBW:document.querySelector(\'input[name="inv"]\')?rad("inv"):SAVED_INVERT,ShowRing:tog("ShowRing"),OverlaySize:rad("osize"),'
      +   'PaceColor:tog("PaceColor"),PaceMarker:tog("PaceMarker"),BattColorOverride:tog("BattColorOverride"),'
      +   'StepGoal:sel("StepGoal")||10000,'
      +   'Line1Field:sel("Line1Field"),Line2Field:sel("Line2Field"),Line3Field:sel("Line3Field"),Line4Field:sel("Line4Field"),'
      +   'LineExtra:[SAVED_X[0],sel("x2"),sel("x3"),SAVED_X[3]],'
      +   'TempUnit:rad("tunit"),DistUnit:rad("dunit"),LeadingZero:document.getElementById("lzero")?tog("lzero"):SAVED_LZERO,BtBuzz:tog("BtBuzz")};'
      // Colors go too on black & white watches (the watch ignores them there), except the two that only exist in color.
      +   'for(var k in c)s[k]=K.int(c[k]);'
      +   'if(!document.querySelector(\'input[name="dunit"]\')||(!DIST_TOUCHED&&s.DistUnit===DIST_GUESS))delete s.DistUnit;'
      // A switch the page didn't draw (pace options on aplite, pace color on black & white) would read as 0 and turn
      // the watch's own value off; leave it out instead so the watch keeps what it has.
      +   'if(!document.getElementById("PaceColor"))delete s.PaceColor;'
      +   'if(!document.getElementById("PaceMarker"))delete s.PaceMarker;'
      +   'if(!IS_COLOR){delete s.PaceMarkerColor;delete s.BattColorOverride;}'
      +   'return s;}'
      + 'function save(){K.close(collect());}'
      // Hide what the current choices make irrelevant (Sterling, 2026-12-09: "options that are not relevant ... should
      // be hidden"): with the info Off, its size and lines; with the ring off, its options; on the sunrise & sunset
      // ring, the pace and battery options and the step goal, which only the steps ring uses. Hidden controls keep
      // their values and are still saved, so switching back restores them.
      + 'function vis(id,on){var e=document.getElementById(id);if(e)e.style.display=on?"":"none";}'
      // Main plus extra: the extras each value offers on this watch (kit's extrasFor), as [value, name] pairs. Picking
      // a new value for line 2 or 3 refills its extra picker, keeping the extra if the new value offers it too.
      + 'var EXTRAS=' + JSON.stringify((function () {
          var map = {};
          K.INFO_OPTIONS.forEach(function (o) {
            var x = K.extrasFor(o.v, infoPlatform).map(function (e) { return [e.v, e.n]; });
            if (x.length) map[o.v] = x;
          });
          return map;
        })()) + ';'
      + 'function fillExtra(n){var x=document.getElementById("x"+n);if(!x)return;var cur=x.value,list=EXTRAS[sel("Line"+n+"Field")]||[];'
      +   'x.options.length=0;x.add(new Option("Nothing","0"));'
      +   'for(var k=0;k<list.length;k++)x.add(new Option(list[k][1],String(list[k][0])));'
      +   'x.value=cur;if(x.value!==cur)x.value="0";}'
      + 'function relevance(){var info=rad("overlay")!==1,ring=tog("ShowRing")===1,steps=ring&&rad("ringmode")===0;'
      +   'vis("osize-wrap",info);vis("info-lines",info);vis("units-sect",info);vis("ring-opts",ring);vis("steps-ring-opts",steps);vis("health",steps);'
      +   'vis("xrow2",!!EXTRAS[sel("Line2Field")]);vis("xrow3",!!EXTRAS[sel("Line3Field")]);}'
      + '[2,3].forEach(function(n){var e=document.getElementById("Line"+n+"Field");if(e)e.addEventListener("change",function(){fillExtra(n);relevance();});});'
      + 'Array.prototype.forEach.call(document.querySelectorAll(\'input[name="overlay"],input[name="ringmode"],#ShowRing\'),'
      +   'function(e){e.addEventListener("change",relevance);});'
      + 'relevance();K.paintAll();'
      + (pv ? pv.script : '');

    return K.dataUrl(K.page({
      title: 'Radium 2',
      // Radium's theme echoes the old radium-dial watches it is named after: a near-black dial, mint lume green,
      // a soft glow on the 2 and on the line under the name, like lume, and aged-lume section titles.
      theme: { accent: '#aaffaa', ink: '#000000',
               css: 'body{background:#0b0d0b}'
                  + 'h1{text-transform:uppercase;letter-spacing:3px;font-weight:800}'
                  + 'h1 span{text-shadow:0 0 6px rgba(170,255,170,.75),0 0 14px rgba(0,255,0,.35)}'
                  + '.rule{box-shadow:0 0 6px rgba(170,255,170,.75),0 0 14px rgba(0,255,0,.35)}'
                  + 'h2{color:#7f9a7f}'
                  + '.card{background:#151915;box-shadow:inset 0 0 0 1px #1f2a1f}'
                  + '.row,.field,.tr{border-bottom-color:#1d241d}' + (pv ? pv.css : '') },
      body: body,
      script: script,
      colors: isColorWatch
    }));
  }
};
