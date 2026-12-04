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
function getJSON(url, onOk, onFail) {
  var xhr = new XMLHttpRequest();
  xhr.onload = function() {
    var data;
    try { data = JSON.parse(this.responseText); } catch (e) { onFail('parse: ' + e); return; }
    onOk(data);
  };
  xhr.onerror = function() { onFail('network error'); };
  xhr.open('GET', url);
  xhr.send();
}

function fetchEnvironment() {
  navigator.geolocation.getCurrentPosition(
    function(pos) {
      var lat = pos.coords.latitude;
      var lon = pos.coords.longitude;
      var msg = {};
      var haveData = false;

      var forecastUrl = 'https://api.open-meteo.com/v1/forecast'
        + '?latitude='  + lat
        + '&longitude=' + lon
        + '&current=temperature_2m,weather_code,uv_index'
        + '&daily=sunrise,sunset'
        + '&temperature_unit=celsius'
        + '&timezone=auto'
        + '&forecast_days=2';

      var aqiUrl = 'https://air-quality-api.open-meteo.com/v1/air-quality'
        + '?latitude='  + lat
        + '&longitude=' + lon
        + '&current=us_aqi'
        + '&timezone=auto';

      function send() {
        if (!haveData) return;
        Pebble.sendAppMessage(msg, function() {
          console.log('Environment sent: ' + JSON.stringify(msg));
        }, function(e) {
          console.log('Environment send error: ' + e.error.message);
        });
      }

      function fetchAqi() {
        getJSON(aqiUrl, function(d) {
          if (d.current && d.current.us_aqi !== undefined && d.current.us_aqi !== null) {
            msg.AqiIndex = Math.round(d.current.us_aqi);
            haveData = true;
          }
          send();
        }, function(err) {
          console.log('AQI fetch error: ' + err);
          send();
        });
      }

      getJSON(forecastUrl, function(data) {
        try {
          // Current weather
          var tempC = Math.round(data.current.temperature_2m);
          msg.WeatherTempC = tempC;
          msg.WeatherTempF = Math.round(tempC * 9 / 5 + 32);
          msg.WeatherCode  = data.current.weather_code;
          haveData = true;

          // UV index (0 is a real reading; omit only when the API gave nothing)
          var uv = data.current.uv_index;
          if (uv !== undefined && uv !== null) msg.UvIndex = Math.round(uv);

          // Solar times -- Open-Meteo returns ISO strings like "2026-04-07T06:23".
          // JS Date parses these as local time, which matches timezone=auto.
          var daily = data.daily;
          if (daily && daily.sunrise && daily.sunset && daily.sunrise.length > 1) {
            var sunriseTime     = Math.round(new Date(daily.sunrise[0]).getTime() / 1000);
            var sunsetTime      = Math.round(new Date(daily.sunset[0]).getTime()  / 1000);
            var sunriseTomorrow = Math.round(new Date(daily.sunrise[1]).getTime() / 1000);
            if (sunriseTime > 0) {
              msg.SunriseTime     = sunriseTime;
              msg.SunsetTime      = sunsetTime;
              msg.SunriseTomorrow = sunriseTomorrow;
            }
          }
        } catch (err) {
          console.log('Forecast parse error: ' + err);
        }
        fetchAqi();
      }, function(err) {
        console.log('Forecast fetch error: ' + err);
        fetchAqi();
      });
    },
    function(err) {
      console.log('Geolocation error: ' + err.message);
    },
    { timeout: 15000, maximumAge: 300000 }
  );
}

// ============================================================
// PEBBLEKIT JS LIFECYCLE
// ============================================================
Pebble.addEventListener('ready', function() {
  console.log('PebbleKit JS ready');
  fetchEnvironment();
  // Refresh weather + solar + UV + AQI every 30 minutes
  setInterval(fetchEnvironment, 30 * 60 * 1000);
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
  return saved;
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
  Pebble.openURL(Settings.buildUrl(platform, loadSaved(), watchPlatform));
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
    Pebble.sendAppMessage(settings, function() {
      console.log('Settings sent successfully');
    }, function(err) {
      console.log('Error sending settings: ' + err.error.message);
    });
  }
});
