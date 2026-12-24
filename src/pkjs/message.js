// ============================================================
// Settings to watch message (2026-12-24)
//
// Radium's settings object already holds the watch's own values under its message keys (the settings page builds
// it that way; inbox_received in src/c/main.c reads them), so settingsMessage(s) is a copy. index.js sends it; the
// settings page's live preview (preview.js) runs the same function, copied into the page as source. Both functions
// must stay self-contained (no outside variables), because the preview copies them as text.
// ============================================================

// The watch message for settings object s.
function settingsMessage(s) {
  var m = {}, k;
  for (k in s) if (Object.prototype.hasOwnProperty.call(s, k)) m[k] = s[k];
  return m;
}

// What the preview shows: the info overlay whenever it is on at all. Shake and 1 min (OverlayMode 2 and 3) show it
// only after a shake, which a preview can't do, so they show it as Always on (0); Off (1) stays off.
function previewMessage(m) {
  var out = {}, k;
  for (k in m) out[k] = m[k];
  if (m.OverlayMode === 2 || m.OverlayMode === 3) out.OverlayMode = 0;
  return out;
}

module.exports = { settingsMessage: settingsMessage, previewMessage: previewMessage };
