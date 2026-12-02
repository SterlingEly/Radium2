// Host-side PebbleKit event regression checks (node tests/pkjs.js).
var assert = require('node:assert/strict');
var fs = require('node:fs');
var vm = require('node:vm');
var handlers = {}, sent = [], opened = [], replies = [], cache = '{', writes = 0;
var context = {
  require: function () { return {buildUrl: function (p, s) { return {platform: p, settings: s}; }}; },
  console: { log: function () {} },
  localStorage: {getItem: function () {return cache;}, setItem: function (k, v) {cache = v; writes++;}},
  navigator: {geolocation: {getCurrentPosition: function (success) { success({coords: {latitude: 0, longitude: 0}}); }}},
  setInterval: function () {},
  XMLHttpRequest: function () {
    this.open = function (method, url) { this.url = url; };
    this.send = function () {
      var reply = replies.shift();
      assert.equal(this.timeout, 15000);
      if (reply === 'timeout') return this.ontimeout();
      this.status = reply.status;
      this.responseText = JSON.stringify(reply.body);
      this.onload();
    };
  },
  Pebble: {
    addEventListener: function (k, fn) { handlers[k] = fn; },
    getActiveWatchInfo: function () { return { platform: 'gabbro' }; },
    openURL: function (url) { opened.push(url); },
    sendAppMessage: function (m) { sent.push(JSON.parse(JSON.stringify(m))); }
  }
};
vm.runInNewContext(fs.readFileSync(require('node:path').join(__dirname, '../src/pkjs/index.js'), 'utf8'), context);
handlers.showConfiguration();
assert.deepEqual(opened[0], {platform: 'gabbro', settings: null});
[undefined, { response: 'CANCELLED' }, { response: '%' }, { response: 'null' }, { response: '[]' }].forEach(handlers.webviewclosed);
assert.equal(writes, 0);
assert.equal(sent.length, 0);
handlers.webviewclosed({response: encodeURIComponent('{"OverlaySize":2}')});
assert.deepEqual(sent.pop(), {OverlaySize: 2});
assert.equal(writes, 1);
replies.push('timeout', {status: 200, body: {current: {us_aqi: 42}}});
handlers.ready();
assert.deepEqual(sent.pop(), {AqiIndex: 42});
replies.push({status: 200, body: {current: {temperature_2m: 10.4, weather_code: 0, uv_index: 0}}},
             {status: 503, body: {current: {us_aqi: 123}}});
handlers.ready();
assert.deepEqual(sent.pop(), {WeatherTempC: 10, WeatherTempF: 51, WeatherCode: 0, UvIndex: 0});
replies.push({status: 200, body: {current: {temperature_2m: null, weather_code: null, uv_index: 0}, daily: {
  sunrise: ['2026-11-17T06:30', 'bad'], sunset: ['2026-11-17T18:30']}}},
  {status: 200, body: null});
handlers.ready();
assert.deepEqual(sent.pop(), {UvIndex: 0});
replies.push({status: 200, body: {daily: {sunrise: ['2026-11-17T06:30','2026-11-18T06:30'], sunset: ['2026-11-17T18:30']}}}, 'timeout');
handlers.ready();
var solar = sent.pop();
assert.ok(solar.SunriseTime < solar.SunsetTime && solar.SunsetTime < solar.SunriseTomorrow);
assert.equal(replies.length, 0);
console.log('Radium 2 PKJS settings and partial environment fixtures passed');
