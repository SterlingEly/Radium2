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
//   * the saved settings are sent again on every 'ready' (a missed save or a reset heals by itself);
//   * settings saved by a pre-v2.4 page get the v2.4 info line IDs and a TempUnit.
//   * the weather/AQI fetch, with canned API replies: missing values are left out
//     rather than sent as 0, real zeroes go through, and failed replies send nothing.
//   * a request that times out counts as failed, so the other reply is still sent;
//   * sunrise/sunset come as Unix seconds (timeformat=unixtime) and are sent only as a coherent set;
//   * a send error with an odd shape is logged without throwing;
//   * a start soon after a refresh resends it instead of fetching, and an old last position is not used.
// ============================================================
var assert = require('assert');
var fs = require('fs');
var path = require('path');
var vm = require('vm');

// stored: the saved settings ('radium2_settings'). extra: any other keys to start with.
// h.ack decides whether the fake watch accepts each message (true by default).
function load(stored, extra) {
  var h = { handlers: {}, sent: [], saved: [], opened: [], ack: true, store: Object.assign({}, extra || {}) };
  if (stored !== undefined) h.store.radium2_settings = stored;
  var sandbox = {
    console: { log: function () {} },
    setInterval: function () {},
    navigator: { geolocation: { getCurrentPosition: function () {} } },
    // config.js only builds the page URL; a stub that echoes its inputs is enough.
    require: function (m) {
      if (/settings_kit/.test(m)) return require(path.join(__dirname, '../src/pkjs/settings_kit.js')); if (/message/.test(m)) return require(path.join(__dirname, '../src/pkjs/message.js')); 
      return { buildUrl: function (p, s, w, c) { return JSON.stringify({ platform: p, settings: s, clock24h: c }); } };
    },
    localStorage: {
      getItem: function (k) { return (k in h.store) ? h.store[k] : null; },
      setItem: function (k, v) { h.store[k] = v; if (k === 'radium2_settings') h.saved.push(v); },
      removeItem: function (k) { delete h.store[k]; }
    },
    Pebble: {
      addEventListener: function (name, fn) { h.handlers[name] = fn; },
      getActiveWatchInfo: function () { return { platform: 'basalt' }; },
      openURL: function (u) { h.opened.push(JSON.parse(u)); },
      // JSON round trip: objects made inside the sandbox have a different
      // Object prototype, which deepStrictEqual would treat as a difference.
      sendAppMessage: function (m, ok, fail) {
        h.sent.push(JSON.parse(JSON.stringify(m)));
        if (h.ack) { if (ok) ok(); } else if (fail) fail({ error: 'NACK' });
      }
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

// 3b. Every start with the phone connected resends the saved settings (open item 7, 2026-12-13), so a Save the
//     watch didn't take (away or busy) lands at the next start, and so does a reset after an update. The watch
//     writes only what changed. With nothing saved, the start sends only the clock-style ask.
var away = load(null);
away.ack = false;
away.handlers.webviewclosed({ response: encodeURIComponent(JSON.stringify(settings)) });
assert.strictEqual(away.store.radium2_settings_pending, undefined, 'no pending flag any more');
var back = load(away.store.radium2_settings);
back.handlers.ready();
assert.deepStrictEqual(back.sent[0], settings, 'resent on ready');
var later = load(back.store.radium2_settings);
later.handlers.ready();
assert.deepStrictEqual(later.sent[0], settings, 'resent on every ready');
var fresh = load(null);
fresh.handlers.ready();
assert.deepStrictEqual(fresh.sent, [{ Clock24h: 0 }], 'nothing saved: only the clock-style ask');

// 3c. The watch's clock style (2026-12-11): it reaches the page as null until the watch reports it, then as the
//     reported value, so the page can hide the 12-hour leading-zero choice on a 24-hour watch.
var clk = load(null);
clk.handlers.showConfiguration();
assert.strictEqual(clk.opened[0].clock24h, null, 'unknown until the watch reports');
clk.handlers.appmessage({ payload: { Clock24h: 1 } });
clk.handlers.showConfiguration();
assert.strictEqual(clk.opened[1].clock24h, true, '24-hour after the watch says so');
clk.handlers.appmessage({ payload: { Clock24h: 0 } });
clk.handlers.appmessage({ payload: { WeatherTempF: 70 } });   // other keys leave it alone
clk.handlers.showConfiguration();
assert.strictEqual(clk.opened[2].clock24h, false, '12-hour after the watch says so');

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

// 5. The environment fetch, with a fake location and canned API replies (no network). fetchEnvironment makes
//    two requests side by side (forecast and AQI) and sends ONE message once both have settled. The fake
//    XHR picks its reply by URL, so the cases don't depend on which request starts first. A reply of
//    { timeout: true } fires ontimeout instead of onload, as a stalled request would after FETCH_TIMEOUT_MS.
function env(forecast, aqi, urls) {
  var sent = [];
  function XHR() {}
  XHR.prototype.open = function (method, url) { this.url = url; if (urls) urls.push(url); };
  XHR.prototype.send = function () {
    var r = this.url.indexOf('air-quality') >= 0 ? aqi : forecast;
    if (r.timeout) { this.ontimeout(); return; }
    this.status = r.status || 200;
    this.responseText = typeof r.body === 'string' ? r.body : JSON.stringify(r.body);
    this.onload();
  };
  var sandbox = {
    console: { log: function () {} }, setInterval: function () {},
    navigator: { geolocation: { getCurrentPosition: function (ok) { ok({ coords: { latitude: 0, longitude: 0 } }); } } },
    XMLHttpRequest: XHR, require: function (m) { if (/settings_kit/.test(m)) return require(path.join(__dirname, '../src/pkjs/settings_kit.js')); if (/message/.test(m)) return require(path.join(__dirname, '../src/pkjs/message.js')); return {}; },
    localStorage: { getItem: function () { return null; }, setItem: function () {} },
    Pebble: { addEventListener: function () {}, sendAppMessage: function (m) { sent.push(JSON.parse(JSON.stringify(m))); } }
  };
  vm.runInNewContext(fs.readFileSync(path.join(__dirname, '../src/pkjs/index.js'), 'utf8') + '\nfetchEnvironment();', sandbox);
  return sent;
}
// Nothing usable in either reply: no message at all (before, a null temperature was sent as 0 degrees).
assert.deepStrictEqual(env({ body: { current: { temperature_2m: null, weather_code: 0, uv_index: null } } },
                           { body: { current: { us_aqi: null } } }), []);
// Real zeroes go through.
assert.deepStrictEqual(env({ body: { current: { temperature_2m: 0, weather_code: 0, uv_index: 0 } } },
                           { body: { current: { us_aqi: 0 } } }),
  [{ WeatherTempC: 0, WeatherTempF: 32, WeatherCode: 0, UvIndex: 0, AqiIndex: 0 }]);
// A failed reply is skipped even when its body is JSON; the other reply still goes.
assert.deepStrictEqual(env({ status: 500, body: { current: { uv_index: 5 } } }, { body: { current: { us_aqi: 42 } } }),
  [{ AqiIndex: 42 }]);
assert.deepStrictEqual(env({ body: '{bad' }, { status: 429, body: { current: { us_aqi: 42 } } }), []);
// A request that times out counts as failed: the other reply is still sent, whichever one stalled.
assert.deepStrictEqual(env({ timeout: true }, { body: { current: { us_aqi: 42 } } }), [{ AqiIndex: 42 }]);
assert.deepStrictEqual(env({ body: { current: { uv_index: 3 } } }, { timeout: true }), [{ UvIndex: 3 }]);
assert.deepStrictEqual(env({ timeout: true }, { timeout: true }), []);
// The forecast asks for Unix seconds, so the phone's own time zone never shifts sunrise and sunset.
var urls = [];
env({ body: {} }, { body: {} }, urls);
assert.ok(urls.some(function (u) { return u.indexOf('api.open-meteo.com') >= 0 && u.indexOf('timeformat=unixtime') >= 0; }),
  'forecast URL asks for timeformat=unixtime');
// Solar times: a bad pair is left out, a good pair and tomorrow's sunrise go through.
assert.deepStrictEqual(env({ body: { current: { temperature_2m: 1.49, weather_code: 3 }, daily: { sunrise: ['bad'], sunset: [null] } } },
                           { body: {} }),
  [{ WeatherTempC: 1, WeatherTempF: 35, WeatherCode: 3 }]);
// Unix seconds, as the API now sends them.
assert.deepStrictEqual(env({ body: { current: { uv_index: 5.4 },
                                     daily: { sunrise: [946710000, 946796400], sunset: [946746000] } } }, { body: {} }),
  [{ UvIndex: 5, SunriseTime: 946710000, SunsetTime: 946746000, SunriseTomorrow: 946796400 }]);
// Strings with an explicit zone are still accepted (fallback).
assert.deepStrictEqual(env({ body: { current: { uv_index: 5.4 },
                                     daily: { sunrise: ['2000-01-01T07:00:00Z', '2000-01-02T07:00:00Z'],
                                              sunset: ['2000-01-01T17:00:00Z'] } } }, { body: {} }),
  [{ UvIndex: 5, SunriseTime: 946710000, SunsetTime: 946746000, SunriseTomorrow: 946796400 }]);
// An incoherent pair (sunset before sunrise) is left out, and so is tomorrow's sunrise on its own.
assert.deepStrictEqual(env({ body: { daily: { sunrise: [946746000, 946796400], sunset: [946710000] } } },
                           { body: { current: { us_aqi: 7 } } }), [{ AqiIndex: 7 }]);
assert.deepStrictEqual(env({ body: { daily: { sunrise: [0, 946796400], sunset: [0] } } }, { body: {} }), []);
// Tomorrow's sunrise that isn't after today's sunset is dropped; today's pair still goes.
assert.deepStrictEqual(env({ body: { daily: { sunrise: [946710000, 946700000], sunset: [946746000] } } }, { body: {} }),
  [{ SunriseTime: 946710000, SunsetTime: 946746000 }]);

// 6. A send error of any shape is logged without throwing (reading err.error.message unguarded threw).
var sandboxErr = { handlers: {} };
(function () {
  var sendFails = [];
  var sb = {
    console: { log: function () {} }, setInterval: function () {},
    navigator: { geolocation: { getCurrentPosition: function () {} } },
    require: function (m) { if (/settings_kit/.test(m)) return require(path.join(__dirname, '../src/pkjs/settings_kit.js')); if (/message/.test(m)) return require(path.join(__dirname, '../src/pkjs/message.js')); return { buildUrl: function () { return ''; } }; },
    localStorage: { getItem: function () { return null; }, setItem: function () {} },
    Pebble: {
      addEventListener: function (name, fn) { sandboxErr.handlers[name] = fn; },
      getActiveWatchInfo: function () { return { platform: 'basalt' }; },
      openURL: function () {},
      sendAppMessage: function (m, ok, fail) { [undefined, {}, { error: null }, 'nack'].forEach(function (e) { sendFails.push(e); fail(e); }); }
    }
  };
  vm.runInNewContext(fs.readFileSync(path.join(__dirname, '../src/pkjs/index.js'), 'utf8'), sb);
  sandboxErr.handlers.webviewclosed({ response: encodeURIComponent(JSON.stringify({ TempUnit: 0 })) });
  assert.strictEqual(sendFails.length, 4);
})();

// 7. A start soon after a refresh resends it instead of fetching, and an old last position is not used
//    (round 2 review, 2026-12-13: RAD-LUM2-03, RAD-CDU-02, and TallBoy's TB-LUM2-02).
(function () {
  // One start ('ready') with the given phone storage and location behavior. Timers are recorded, never run.
  function start(store, geo) {
    var r = { sent: [], urls: [], timers: [], handlers: {} };
    function XHR() {}
    XHR.prototype.open = function (m, url) { this.url = url; r.urls.push(url); };
    XHR.prototype.send = function () {
      this.status = 200;
      this.responseText = JSON.stringify(this.url.indexOf('air-quality') >= 0 ? { current: { us_aqi: 9 } } : { current: { uv_index: 4 } });
      this.onload();
    };
    var sb = {
      console: { log: function () {} },
      setTimeout: function (fn, ms) { r.timers.push(ms); }, setInterval: function (fn, ms) { r.timers.push(ms); },
      navigator: { geolocation: { getCurrentPosition: geo || function (ok) { ok({ coords: { latitude: 1, longitude: 2 } }); } } },
      XMLHttpRequest: XHR, require: function (m) { if (/settings_kit/.test(m)) return require(path.join(__dirname, '../src/pkjs/settings_kit.js')); if (/message/.test(m)) return require(path.join(__dirname, '../src/pkjs/message.js')); return {}; },
      localStorage: { getItem: function (k) { return (k in store) ? store[k] : null; }, setItem: function (k, v) { store[k] = String(v); } },
      Pebble: {
        addEventListener: function (name, fn) { r.handlers[name] = fn; },
        sendAppMessage: function (m, ok) { r.sent.push(JSON.parse(JSON.stringify(m))); if (ok) ok(); }
      }
    };
    vm.runInNewContext(fs.readFileSync(path.join(__dirname, '../src/pkjs/index.js'), 'utf8'), sb);
    r.handlers.ready();
    return r;
  }
  var store = {};
  var r = start(store);                       // nothing remembered: fetch, send, remember
  assert.strictEqual(r.urls.length, 2);
  assert.deepStrictEqual(r.sent[r.sent.length - 1], { UvIndex: 4, AqiIndex: 9 });
  var last = JSON.parse(store.radium2_last_environment);
  last.at -= 10 * 60 * 1000; store.radium2_last_environment = JSON.stringify(last);
  r = start(store);                           // ten minutes on: resent, no fetch, next refresh in about 20 minutes
  assert.strictEqual(r.urls.length, 0);
  assert.deepStrictEqual(r.sent[r.sent.length - 1], { UvIndex: 4, AqiIndex: 9 });
  assert.ok(r.timers.length === 1 && r.timers[0] > 19 * 60 * 1000 && r.timers[0] <= 20 * 60 * 1000);
  last.at -= 30 * 60 * 1000; store.radium2_last_environment = JSON.stringify(last);
  r = start(store);                           // forty minutes on: a fresh fetch
  assert.strictEqual(r.urls.length, 2);
  // A failed fix with a four-hour-old position, or one saved before positions carried a time: nothing fetched.
  [{ lat: 40.71, lon: -74.01, at: Date.now() - 4 * 3600 * 1000 }, { lat: 40.71, lon: -74.01 }].forEach(function (pos) {
    var r2 = start({ radium2_last_position: JSON.stringify(pos) }, function (ok, fail) { fail({ message: 'no fix' }); });
    assert.strictEqual(r2.urls.length, 0);
  });
  // A recent one is used.
  var r3 = start({ radium2_last_position: JSON.stringify({ lat: 40.71, lon: -74.01, at: Date.now() - 60000 }) },
                 function (ok, fail) { fail({ message: 'no fix' }); });
  assert.ok(r3.urls.length === 2 && r3.urls[0].indexOf('latitude=40.71') >= 0);
})();

// Main plus extra (2026-12-24): a saved combo that splits opens as its value and an extra, and goes to the watch
// that way on the next Save; one that stays whole (sunrise · sunset) is left alone.
var mx = load(JSON.stringify({ TempUnit: 0, Line1Field: 3, Line2Field: 35, Line3Field: 17, Line4Field: 19 }));
mx.handlers.showConfiguration();
var ms = JSON.parse(JSON.stringify(mx.opened[0].settings));
assert.deepStrictEqual([ms.Line1Field, ms.Line2Field, ms.Line3Field, ms.Line4Field], [3, 6, 17, 9]);
assert.deepStrictEqual(ms.LineExtra, [0, 9, 0, 8]);

console.log('Radium 2 pkjs tests passed');
