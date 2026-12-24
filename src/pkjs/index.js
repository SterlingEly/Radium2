// ============================================================
// Radium 2 -- PebbleKit JS (runs on the phone)
//
// Two jobs:
//   1. Environment data: every 30 minutes, look up the phone's location and fetch weather, UV, sunrise/sunset
//      (Open-Meteo forecast API) and US AQI (Open-Meteo air-quality API), then send it all to the watch in ONE
//      AppMessage. Keys must match messageKeys in package.json and MESSAGE_KEY_* in src/c/main.c.
//   2. Settings: open the config page (src/pkjs/config.js, a data: URL, so no hosting) with the saved settings and
//      the platform type, then forward what the page returns to the watch and keep a copy in localStorage
//      ('radium2_settings') so the page opens pre-filled next time.
// ============================================================
var Settings = require('./config');
var Msg = require('./message');      // settings to watch message, shared with the settings page's live preview
var K = require('./settings_kit');   // SPLIT: the combos that became a value and an extra (migrateExtras)

// ============================================================
// ENVIRONMENT FETCH -- Open-Meteo (free, no API key required)
//
// One location lookup, then two requests, then ONE AppMessage:
//   1. Forecast API:    temperature (C and F), WMO weather code, UV index,
//                       today's sunrise/sunset + tomorrow's sunrise (solar ring)
//   2. Air-quality API: US AQI (0-500)
//
// Called once on ready, then every 30 minutes. If either request fails the other's data is
// still sent. UV / AQI are simply omitted when unavailable; the watch hides them after 3h.
// Solar timestamps are Unix integers (int32-safe through 2038).
//
// Attribution: air-quality data is CAMS ENSEMBLE via Open-Meteo -- credit it in store/README copy.
// ============================================================
// How long one request may take before it counts as failed. Without a deadline a request that never answers
// (a stalled connection fires neither onload nor onerror) would hold back the whole update.
var FETCH_TIMEOUT_MS = 15000;

// GET url and parse it as JSON. Calls exactly one of onOk(data) or onFail(reason), once, whatever happens:
// a non-2xx status, a body that is not a JSON object, a network error or the timeout all count as failures.
function getJSON(url, onOk, onFail) {
  var settled = false;
  function finish(fn, arg) { if (settled) return; settled = true; fn(arg); }
  var xhr = new XMLHttpRequest();
  xhr.onload = function() {
    // An error reply (rate limit, server error) can still be JSON; treat it as a failure, not as data.
    if (this.status < 200 || this.status >= 300) { finish(onFail, 'HTTP ' + this.status); return; }
    var data;
    try { data = JSON.parse(this.responseText); } catch (e) { finish(onFail, 'parse: ' + e); return; }
    if (!data || typeof data !== 'object') { finish(onFail, 'not an object'); return; }
    finish(onOk, data);
  };
  xhr.onerror = function() { finish(onFail, 'network error'); };
  xhr.ontimeout = function() { finish(onFail, 'timeout'); };
  xhr.open('GET', url);
  xhr.timeout = FETCH_TIMEOUT_MS;   // set after open(): some engines reject it before
  xhr.send();
}

// The text of a PebbleKit send error. The error object is not always shaped the same way, so never assume
// e.error.message exists (reading it unguarded threw inside the error handler).
function sendErrorText(e) {
  return (e && e.error && e.error.message) ? e.error.message : JSON.stringify(e);
}

// A real number (not null, missing, NaN or a string). The API sends null for a value it doesn't have, and
// Math.round(null) is 0, which would show as a real 0 degrees or 0 AQI on the watch.
function isNumber(v) { return typeof v === 'number' && isFinite(v); }

// values[i] as a Unix time in seconds, or 0 when it is missing or not a time. The forecast is requested with
// timeformat=unixtime, so the API sends plain seconds. (Its default, local strings like "2026-04-07T06:23" with
// no offset, would be read by Date.parse in the PHONE's time zone, which is wrong whenever the phone's zone differs
// from the location's: travel, a VPN, a manually set zone.) A string is still accepted, as a fallback.
function timestamp(values, i) {
  var v = values && values[i];
  if (typeof v === 'number') return (isFinite(v) && v > 0) ? Math.round(v) : 0;
  if (typeof v !== 'string' || !v) return 0;
  var t = Date.parse(v);
  return isFinite(t) ? Math.round(t / 1000) : 0;
}

// Copies what the forecast reply has into msg; a missing value leaves its key out rather than sending 0.
// Temperature and weather code go together (the watch's weather line needs both); UV and the solar times
// stand alone.
function addForecast(msg, data) {
  var current = data.current || {}, daily = data.daily || {};
  if (isNumber(current.temperature_2m) && isNumber(current.weather_code)) {
    // Both units come from the unrounded reading (rounding to C first could put F one degree off).
    msg.WeatherTempC = Math.round(current.temperature_2m);
    msg.WeatherTempF = Math.round(current.temperature_2m * 9 / 5 + 32);
    msg.WeatherCode  = current.weather_code;
  }
  // UV 0 is a real reading (night); leave it out only when the API gave nothing.
  if (isNumber(current.uv_index) && current.uv_index >= 0) msg.UvIndex = Math.round(current.uv_index);
  // Solar ring: today's sunrise and sunset as a pair, plus tomorrow's sunrise when present.
  // The watch uses these only as a set, so send them only when they make sense together: sunset after sunrise,
  // and tomorrow's sunrise after today's sunset. Tomorrow's sunrise alone (no usable pair for today) is not sent:
  // the watch would treat it as a full set and show a false night on a zero-length day.
  var rise = timestamp(daily.sunrise, 0), set = timestamp(daily.sunset, 0), riseTom = timestamp(daily.sunrise, 1);
  if (rise > 0 && set > rise) {
    msg.SunriseTime = rise; msg.SunsetTime = set;
    if (riseTom > set) msg.SunriseTomorrow = riseTom;
  }
}

// Copies the US AQI (0-500) into msg when the reply has one.
function addAqi(msg, data) {
  var aqi = data.current && data.current.us_aqi;
  if (isNumber(aqi) && aqi >= 0) msg.AqiIndex = Math.round(aqi);
}

// The last place the phone reported, kept so a failed location request (no fix indoors, location briefly off)
// still brings weather and sun times for where the watch most likely is, instead of nothing. Only latitude and
// longitude are kept, on the phone, rounded to about 1 km, which is all the forecast needs, with the time of the
// fix. A fix older than LAST_POS_MAX_AGE_MS is not used: after a trip, the old place's weather would arrive as if
// current, so it is better to send nothing and let the watch's readings age out (round 2 review, 2026-12-13: same
// as TallBoy's TB-LUM2-02). A position saved before then has no time and is not used.
var LAST_POS_KEY = 'radium2_last_position';
var LAST_POS_MAX_AGE_MS = 3 * 60 * 60 * 1000;   // the watch's own limit for a weather reading (ENV_MAX_AGE)

function saveLastPosition(lat, lon) {
  try {
    localStorage.setItem(LAST_POS_KEY, JSON.stringify({ lat: Math.round(lat * 100) / 100, lon: Math.round(lon * 100) / 100,
                                                        at: Date.now() }));
  } catch (e) { /* storage full or unavailable: the next fix tries again */ }
}

function loadLastPosition() {
  var p = null;
  try { p = JSON.parse(localStorage.getItem(LAST_POS_KEY) || 'null'); } catch (e) { return null; }
  if (!p || !isNumber(p.lat) || !isNumber(p.lon) || !isNumber(p.at)) return null;
  var age = Date.now() - p.at;
  return (age >= 0 && age < LAST_POS_MAX_AGE_MS) ? p : null;
}

function fetchEnvironment() {
  navigator.geolocation.getCurrentPosition(
    function(pos) {
      saveLastPosition(pos.coords.latitude, pos.coords.longitude);
      fetchEnvironmentAt(pos.coords.latitude, pos.coords.longitude);
    },
    function(err) {
      var last = loadLastPosition();
      console.log('Geolocation error: ' + (err && err.message) + (last ? '; using the last known position' : ''));
      if (last) fetchEnvironmentAt(last.lat, last.lon);
    },
    { timeout: 15000, maximumAge: 300000 }
  );
}

// Fetch the forecast (temperature, weather, UV, sun times) and air quality for one place and send what came back.
function fetchEnvironmentAt(lat, lon) {
  // Send Open-Meteo only a rounded position: two decimals is about a kilometre, plenty for the weather, UV,
  // air quality and sun times, and it keeps the exact spot on the phone (it was the exact fix before 2026-12-22).
  lat = Math.round(lat * 100) / 100;
  lon = Math.round(lon * 100) / 100;
  var msg = {};

  var forecastUrl = 'https://api.open-meteo.com/v1/forecast'
    + '?latitude='  + lat
    + '&longitude=' + lon
    + '&current=temperature_2m,weather_code,uv_index'
    + '&daily=sunrise,sunset'
    + '&temperature_unit=celsius'
    + '&timezone=auto'
    + '&timeformat=unixtime'   // sunrise/sunset as plain seconds; see timestamp()
    + '&forecast_days=2';

  var aqiUrl = 'https://air-quality-api.open-meteo.com/v1/air-quality'
    + '?latitude='  + lat
    + '&longitude=' + lon
    + '&current=us_aqi'
    + '&timezone=auto';

  // The one AppMessage, sent after both requests have settled (answered, failed or timed out), and only if
  // either brought something. The two run side by side, so a slow forecast never holds back the AQI.
  var pending = 2;
  function settle() {
    if (--pending > 0) return;
    if (!Object.keys(msg).length) return;
    Pebble.sendAppMessage(msg, function() {
      console.log('Environment sent: ' + JSON.stringify(msg));
      saveLastSent(msg);
    }, function(e) {
      console.log('Environment send error: ' + sendErrorText(e));
    });
  }

  getJSON(forecastUrl, function(data) {
    addForecast(msg, data);
    settle();
  }, function(err) {
    console.log('Forecast fetch error: ' + err);
    settle();
  });

  getJSON(aqiUrl, function(d) {
    addAqi(msg, d);
    settle();
  }, function(err) {
    console.log('AQI fetch error: ' + err);
    settle();
  });
}

// ============================================================
// SETTINGS DELIVERY
// ============================================================
// The saved settings go to the watch after every Save and again each time the face starts with the phone connected
// ('ready'), as TallBoy and Bar Graph do. The watch writes only what changed (prv_persist_if_changed in main.c), so
// an unchanged resend costs no flash write, and a watch whose settings an update reset gets them back by itself
// (open item 7, round 2 review, 2026-12-13). Until then a 'pending' flag resent only a Save the watch had missed;
// an older send's success could clear the flag for a newer Save that failed (RAD-LUM2-01).
function sendSettings(settings) {
  Pebble.sendAppMessage(Msg.settingsMessage(settings), function() {   // message.js, shared with the live preview
    console.log('Settings sent successfully');
  }, function(err) {
    console.log('Error sending settings (sent again at the next start): ' + sendErrorText(err));
  });
}

// The last environment message the watch took, and when. The face starts often (back from the timeline, the menu
// or an app, after a settings save), and each start used to run a location fix and both requests even when the
// last refresh was minutes old (round 2 review, 2026-12-13: RAD-LUM2-03). Now a start within REFRESH_MS of the
// last refresh sends that same message again instead, from the phone's memory: UV and AQI, which the watch keeps
// only in memory, come back at once (RAD-CDU-02), and the next real refresh comes REFRESH_MS after the last one.
// The watch stamps a reading when it arrives, so a resent one can look up to REFRESH_MS newer than it is; that
// stays well inside its three-hour limit, and the watch doesn't write an unchanged reading to flash.
var REFRESH_MS = 30 * 60 * 1000;
var LAST_SENT_KEY = 'radium2_last_environment';

function saveLastSent(msg) {
  try { localStorage.setItem(LAST_SENT_KEY, JSON.stringify({ at: Date.now(), msg: msg })); } catch (e) {}
}

// The last sent message and its time, or null when there is none, it can't be read, or it is REFRESH_MS old.
function loadRecentSent() {
  var last = null;
  try { last = JSON.parse(localStorage.getItem(LAST_SENT_KEY) || 'null'); } catch (e) { return null; }
  if (!last || !isNumber(last.at) || !last.msg || typeof last.msg !== 'object') return null;
  var age = Date.now() - last.at;
  return (age >= 0 && age < REFRESH_MS) ? last : null;
}

// At a start: refresh now if the last refresh is due, else resend it and refresh when it falls due; then every
// REFRESH_MS from there.
function startEnvironment() {
  var recent = loadRecentSent();
  function every() { fetchEnvironment(); setInterval(fetchEnvironment, REFRESH_MS); }
  if (!recent) { every(); return; }
  Pebble.sendAppMessage(recent.msg, function() {}, function(e) { console.log('Environment resend error: ' + sendErrorText(e)); });
  setTimeout(every, REFRESH_MS - (Date.now() - recent.at));
}

// ============================================================
// PEBBLEKIT JS LIFECYCLE
// ============================================================
Pebble.addEventListener('ready', function() {
  console.log('PebbleKit JS ready');
  // First, before the weather (see SETTINGS DELIVERY). Any message makes the watch report its clock style once
  // (prv_report_clock_style in main.c); with no saved settings, a bare Clock24h asks for it, since the weather that
  // follows may never come (no location, no network). The watch reads nothing from that key.
  var saved = loadSaved();
  if (saved) sendSettings(saved);
  else Pebble.sendAppMessage({ Clock24h: 0 }, function() {}, function() {});
  startEnvironment();   // weather, solar, UV and AQI now or from the last refresh, then every 30 minutes
});

// True for a plain settings object. JSON.parse also returns null, numbers,
// strings and arrays, none of which the page or the watch can use.
function isSettingsObject(v) {
  return !!v && typeof v === 'object' && !Array.isArray(v);
}

// The settings saved by the last Save, or null when there are none or they
// cannot be read. The page treats null as "use the defaults". Before this
// guard, a damaged saved value threw here and the settings page never opened.
function loadSaved() {
  var saved;
  try { saved = JSON.parse(localStorage.getItem('radium2_settings') || 'null'); } catch (e) { return null; }
  if (!isSettingsObject(saved)) return null;
  migrateInfoLines(saved);
  migrateExtras(saved);
  return saved;
}

// Main plus extra (2026-12-24, settings kit 10): a line saved with a combo that now splits becomes its value and an
// extra (kit SPLIT), once; settings saved since carry LineExtra. The watch still draws the old combo IDs, so a watch
// whose settings page hasn't been opened since looks the same as before.
function migrateExtras(saved) {
  if (saved.LineExtra !== undefined) return;
  var x = [0, 0, 0, 0], moved = false;
  ['Line1Field', 'Line2Field', 'Line3Field', 'Line4Field'].forEach(function(k, i) {
    var pair = K.SPLIT[saved[k]];
    if (pair) { saved[k] = pair[0]; x[i] = pair[1]; moved = true; }
  });
  if (moved) saved.LineExtra = x;   // nothing to move: leave the save as it was (the page starts with no extras)
}

// v2.4 renumbered the info line options to the list Radium now shares with TallBoy (see FIELD_* in main.c) and
// moved the temperature unit out of the option ("Temp (C)") into its own TempUnit setting. Settings saved by an
// older page have no TempUnit; this converts their line fields the same way the watch converts its own copy
// (s_old_field_ids in main.c), so the page opens showing what the watch shows.
var OLD_FIELD_IDS = [0, 1, 2, 3, 6, 4, 4, 15, 7, 10, 16, 11, 12, 13, 14, 22, 29, 9, 8, 23, 28];
function migrateInfoLines(saved) {
  if (saved.TempUnit !== undefined) return;   // saved by a v2.4 page: already the new IDs
  var celsius = 0;
  ['Line1Field', 'Line2Field', 'Line3Field', 'Line4Field'].forEach(function(k) {
    var old = saved[k];
    if (typeof old !== 'number') return;
    if (old === 6) celsius = 1;   // the old "Temp (C)"
    saved[k] = (old >= 0 && old < OLD_FIELD_IDS.length) ? OLD_FIELD_IDS[old] : 0;
  });
  saved.TempUnit = celsius;
}

// The watch's clock style, as the watch last reported it (prv_report_clock_style in main.c): true for 24-hour,
// false for 12-hour, null if it never has. The settings page hides the 12-hour leading-zero choice on a 24-hour watch.
var CLOCK_KEY = 'radium2_clock24h';
function watchClock24h() {
  var v = null;
  try { v = localStorage.getItem(CLOCK_KEY); } catch (e) {}
  return v === '1' ? true : v === '0' ? false : null;
}
Pebble.addEventListener('appmessage', function(e) {
  var p = (e && e.payload) || {};
  if (p.Clock24h !== undefined) {
    try { localStorage.setItem(CLOCK_KEY, p.Clock24h ? '1' : '0'); } catch (err) {}
  }
});

Pebble.addEventListener('showConfiguration', function() {
  // Detect platform to show the appropriate config UI.
  // 'aplite' -- B&W, no health
  // 'bw'     -- B&W with health (diorite, flint)
  // 'emery'  -- large overlay toggle (Pebble Time 2)
  // 'gabbro' -- large overlay toggle (Pebble Round 2)
  // 'color'  -- default (basalt, chalk -- chalk is the small original Time Round)
  var platform = 'color';
  var watchPlatform = '';   // the SDK name, for options that depend on the exact watch (heart rate)
  try {
    if (Pebble.getActiveWatchInfo) {
      var info = Pebble.getActiveWatchInfo();
      watchPlatform = info.platform || '';
      var bwPlatforms = ['aplite', 'diorite', 'flint'];
      if (bwPlatforms.indexOf(info.platform) >= 0) {
        platform = (info.platform === 'aplite') ? 'aplite' : 'bw';
      } else if (info.platform === 'emery' || info.platform === 'gabbro') {
        platform = info.platform;  // large-overlay platforms
      }
    }
  } catch(e) {}
  Pebble.openURL(Settings.buildUrl(platform, loadSaved(), watchPlatform, watchClock24h()));
});

// The page closes with pebblejs://close#<URI-encoded JSON>. 'CANCELLED', an
// empty reply, a reply that cannot be decoded or parsed, or JSON that is not a
// settings object changes nothing (before, a bad reply threw inside the
// handler, and a non-object would have been saved and sent).
Pebble.addEventListener('webviewclosed', function(e) {
  if (e && e.response && e.response !== 'CANCELLED') {
    var settings;
    try { settings = JSON.parse(decodeURIComponent(e.response)); } catch (err) { return; }
    if (!isSettingsObject(settings)) return;
    localStorage.setItem('radium2_settings', JSON.stringify(settings));
    sendSettings(settings);
  }
});
