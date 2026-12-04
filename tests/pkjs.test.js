// ============================================================
// Radium 2 — phone-side (PebbleKit JS) settings tests.
//
// Run from the repo root with:  node tests/pkjs.test.js
//
// Loads src/pkjs/index.js in a sandbox with a fake Pebble object, a fake
// localStorage and no network, then checks the settings path:
//   * damaged saved settings never stop the settings page from opening
//     (before the fix, a saved value that was not valid JSON threw and the
//     page never opened);
//   * odd replies from the page never throw, save or send;
//   * a normal save is stored and sent unchanged;
//   * settings saved by a pre-v2.4 page get the v2.4 info line IDs and a TempUnit.
// The weather fetch is not tested here (it needs a location and the network).
// ============================================================
var assert = require('assert');
var fs = require('fs');
var path = require('path');
var vm = require('vm');

function load(stored) {
  var h = { handlers: {}, sent: [], saved: [], opened: [] };
  var sandbox = {
    console: { log: function () {} },
    setInterval: function () {},
    navigator: { geolocation: { getCurrentPosition: function () {} } },
    // config.js only builds the page URL; a stub that echoes its inputs is enough.
    require: function () {
      return { buildUrl: function (p, s) { return JSON.stringify({ platform: p, settings: s }); } };
    },
    localStorage: {
      getItem: function () { return stored; },
      setItem: function (k, v) { stored = v; h.saved.push(v); }
    },
    Pebble: {
      addEventListener: function (name, fn) { h.handlers[name] = fn; },
      getActiveWatchInfo: function () { return { platform: 'basalt' }; },
      openURL: function (u) { h.opened.push(JSON.parse(u)); },
      // JSON round trip: objects made inside the sandbox have a different
      // Object prototype, which deepStrictEqual would treat as a difference.
      sendAppMessage: function (m) { h.sent.push(JSON.parse(JSON.stringify(m))); }
    }
  };
  vm.runInNewContext(fs.readFileSync(path.join(__dirname, '../src/pkjs/index.js'), 'utf8'), sandbox);
  return h;
}

// 1. Damaged or odd saved settings: the page still opens, with null
//    (= defaults).
[null, '', 'null', '42', '"text"', '[1,2]', '{not json'].forEach(function (stored) {
  var h = load(stored);
  h.handlers.showConfiguration();
  assert.strictEqual(h.opened.length, 1, 'page opens for stored ' + stored);
  assert.strictEqual(h.opened[0].settings, null, 'defaults for stored ' + stored);
});

// 2. Odd replies from the page: none may throw, save or send.
var h = load(null);
[undefined, {}, { response: '' }, { response: 'CANCELLED' }, { response: 'null' },
 { response: '[]' }, { response: '7' }, { response: '%' }, { response: '{bad' }].forEach(function (e) {
  h.handlers.webviewclosed(e);
});
assert.strictEqual(h.saved.length, 0);
assert.strictEqual(h.sent.length, 0);

// 3. A normal save is stored and sent unchanged, and pre-fills the page next
//    time.
var settings = { BackgroundColor: 0, ShowOverlay: 1, TempUnit: 0 };
h.handlers.webviewclosed({ response: encodeURIComponent(JSON.stringify(settings)) });
assert.strictEqual(h.saved.length, 1);
assert.deepStrictEqual(h.sent.pop(), settings);
var again = load(h.saved[0]);
again.handlers.showConfiguration();
assert.deepStrictEqual(JSON.parse(JSON.stringify(again.opened[0].settings)), settings);

// 4. Settings saved before v2.4 (no TempUnit): the info line IDs are converted the same way the watch
//    converts its copy, and "Temp (C)" (old 6) turns on Celsius. Other keys are untouched.
var old = load(JSON.stringify({ Line1Field: 4, Line2Field: 1, Line3Field: 6, Line4Field: 20, StepGoal: 8000 }));
old.handlers.showConfiguration();
assert.deepStrictEqual(JSON.parse(JSON.stringify(old.opened[0].settings)),
  { Line1Field: 6, Line2Field: 1, Line3Field: 4, Line4Field: 28, StepGoal: 8000, TempUnit: 1 });
var oldF = load(JSON.stringify({ Line1Field: 5, Line2Field: 99, Line3Field: 18, Line4Field: 10 }));
oldF.handlers.showConfiguration();
assert.deepStrictEqual(JSON.parse(JSON.stringify(oldF.opened[0].settings)),
  { Line1Field: 4, Line2Field: 0, Line3Field: 8, Line4Field: 16, TempUnit: 0 });

console.log('Radium 2 pkjs tests passed');
