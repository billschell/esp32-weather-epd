/*
 * wx_config_server.h
 * -------------------
 * Wi-Fi AP + HTTP configuration server for E-Paper Weather Display
 * Target: Seeed Studio XIAO ESP32-S3 (Arduino framework)
 *
 * Behaviour
 * ---------
 *  • Called from setup() when GPIO 1 is held LOW at boot.
 *  • Creates a soft AP named "WX-Setup" (no password).
 *  • Serves the configuration web page at http://192.168.4.1/
 *  • GET  /config  → returns stored settings as JSON
 *  • POST /config  → writes new settings to NVS, then restarts
 *
 * Dependencies (install via Arduino Library Manager)
 *  • ArduinoJson  (Benoit Blanchon)  >= 7.x
 *
 * Built-in libraries used (no install needed)
 *  • WiFi.h        (bundled with esp32 Arduino core)
 *  • WebServer.h   (bundled with esp32 Arduino core)
 *  • Preferences.h (bundled with esp32 Arduino core — NVS wrapper)
 *
 * Usage in your sketch
 * --------------------
 *  #include "wx_config_server.h"
 *
 *  void setup() {
 *    Serial.begin(115200);
 *    pinMode(CONFIG_TRIGGER_PIN, INPUT_PULLUP);
 *
 *    if (digitalRead(CONFIG_TRIGGER_PIN) == LOW) {
 *      runConfigPortal();   // blocks until device is restarted by POST /config
 *    }
 *
 *    // ... normal weather station startup ...
 *    WxConfig cfg = loadConfig();
 *    Serial.println(cfg.ssid);
 *  }
 */

#pragma once

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <ArduinoJson.h>

// ── Pin & AP settings ─────────────────────────────────────────────────────────

#define CONFIG_TRIGGER_PIN  GPIO_NUM_5       // GPIO5 / D4 — pulled LOW → enter config mode
#define AP_SSID             "WX-Setup"  // Soft-AP network name (open, no password)
#define AP_IP               "192.168.4.1"

// ── Config struct ─────────────────────────────────────────────────────────────

struct WxConfig {
  String ssid;
  String password;
  float  latitude;
  float  longitude;
  String screenTitle;
  String owmApiKey;
};

// ── NVS helpers ───────────────────────────────────────────────────────────────

WxConfig loadConfig() {
  Preferences prefs;
  prefs.begin("wx_cfg", /*readOnly=*/true);
  WxConfig cfg;
  cfg.ssid        = prefs.getString("ssid",        "");
  cfg.password    = prefs.getString("password",    "");
  cfg.latitude    = prefs.getFloat ("latitude",    0.0f);
  cfg.longitude   = prefs.getFloat ("longitude",   0.0f);
  cfg.screenTitle = prefs.getString("screenTitle", "Weather Display");
  cfg.owmApiKey   = prefs.getString("owmApiKey",   "");
  prefs.end();
  return cfg;
}

void saveConfig(const WxConfig &cfg) {
  Preferences prefs;
  prefs.begin("wx_cfg", /*readOnly=*/false);
  prefs.putString("ssid",        cfg.ssid);
  prefs.putString("password",    cfg.password);
  prefs.putFloat ("latitude",    cfg.latitude);
  prefs.putFloat ("longitude",   cfg.longitude);
  prefs.putString("screenTitle", cfg.screenTitle);
  prefs.putString("owmApiKey",   cfg.owmApiKey);
  prefs.end();
}

// ── Embedded HTML page ────────────────────────────────────────────────────────
// Paste the full contents of wx-config-device.html between the R"HTML( and )HTML"
// delimiters below.  The raw-string literal handles all quotes and special chars.

static const char CONFIG_HTML[] PROGMEM = R"HTML(
<!DOCTYPE html><html lang="en"><head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0">
  <title>Weather Station Setup</title>
  <style>
    *, *::before, *::after { box-sizing: border-box; margin: 0; padding: 0; }
    :root {
      --bg: #f0f4f8; --card: #ffffff; --accent: #2563eb; --accent-dark: #1d4ed8;
      --text: #1e293b; --sub: #64748b; --border: #e2e8f0; --input-bg: #f8fafc;
      --success: #16a34a; --warn-bg: #fffbeb; --warn-border: #fcd34d;
      --warn-text: #92400e; --error: #dc2626;
    }
    html, body { min-height: 100%; background: var(--bg);
      font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', Helvetica, Arial, sans-serif;
      color: var(--text); font-size: 16px; -webkit-font-smoothing: antialiased; }
    .shell { max-width: 480px; margin: 0 auto; min-height: 100dvh; display: flex; flex-direction: column; }
    header { background: var(--card); border-bottom: 1px solid var(--border);
      padding: 16px 20px; position: sticky; top: 0; z-index: 10; }
    header .eyebrow { font-size: 11px; font-weight: 700; letter-spacing: 0.07em;
      color: var(--sub); text-transform: uppercase; }
    header h1 { font-size: 18px; font-weight: 700; color: var(--text); margin-top: 2px; }
    .progress-bar { background: var(--card); padding: 14px 20px 0; border-bottom: 1px solid var(--border); }
    .progress-track { display: flex; gap: 5px; margin-bottom: 12px; }
    .progress-seg { flex: 1; height: 4px; border-radius: 2px; background: var(--border); transition: background 0.3s; }
    .progress-seg.active { background: var(--accent); }
    .progress-labels { display: flex; justify-content: space-between; padding-bottom: 12px; }
    .progress-labels span { font-size: 11px; color: var(--sub); transition: color 0.2s; }
    .progress-labels span.active { color: var(--accent); font-weight: 700; }
    .step-wrap { flex: 1; padding: 20px; display: none; }
    .step-wrap.visible { display: block; }
    .card { background: var(--card); border-radius: 16px; padding: 24px; box-shadow: 0 1px 3px rgba(0,0,0,0.06); }
    .step-title { font-size: 22px; font-weight: 700; color: var(--text); margin-bottom: 4px; }
    .step-sub { font-size: 14px; color: var(--sub); margin-bottom: 26px; line-height: 1.5; }
    .field { margin-bottom: 18px; }
    .field:last-child { margin-bottom: 0; }
    label { display: block; font-size: 13px; font-weight: 600; color: var(--sub); margin-bottom: 6px; }
    input[type="text"], input[type="password"], input[type="number"] {
      width: 100%; padding: 13px 14px; background: var(--input-bg);
      border: 1.5px solid var(--border); border-radius: 10px; font-size: 15px;
      color: var(--text); font-family: inherit; outline: none;
      transition: border-color 0.15s; -webkit-appearance: none; }
    input:focus { border-color: var(--accent); }
    input.error { border-color: var(--error); }
    .pw-wrap { position: relative; }
    .pw-wrap input { padding-right: 60px; }
    .pw-toggle { position: absolute; right: 14px; top: 50%; transform: translateY(-50%);
      background: none; border: none; color: var(--accent); font-size: 13px;
      font-weight: 600; cursor: pointer; font-family: inherit; padding: 4px; }
    #apiKey { width: calc(100% + 4ch); margin-left: -2ch; }
    .field-hint { font-size: 12px; color: var(--sub); margin-top: 5px; }
    .field-error { font-size: 12px; color: var(--error); margin-top: 5px; display: none; }
    .field-error.visible { display: block; }
    .coord-row { display: grid; grid-template-columns: 1fr 1fr; gap: 12px; }
    .alert { padding: 12px 14px; border-radius: 10px; font-size: 13px; line-height: 1.5; margin-top: 18px; }
    .alert-warn { background: var(--warn-bg); border: 1px solid var(--warn-border); color: var(--warn-text); }
    .alert-info { background: #eff6ff; border: 1px solid #bfdbfe; color: #1e40af; }
    .review-list { background: var(--input-bg); border-radius: 10px; overflow: hidden; margin-top: 20px; }
    .review-row { display: flex; justify-content: space-between; align-items: center;
      padding: 11px 14px; border-bottom: 1px solid var(--border); font-size: 14px; gap: 12px; }
    .review-row:last-child { border-bottom: none; }
    .review-key { color: var(--sub); white-space: nowrap; }
    .review-val { color: var(--text); font-weight: 600; text-align: right; word-break: break-all; max-width: 200px; }
    .success-wrap { text-align: center; padding: 30px 0 10px; }
    .success-icon { width: 72px; height: 72px; border-radius: 50%; background: #dcfce7;
      display: flex; align-items: center; justify-content: center;
      margin: 0 auto 20px; font-size: 36px; }
    .success-title { font-size: 22px; font-weight: 700; color: var(--success); margin-bottom: 10px; }
    .success-sub { font-size: 14px; color: var(--sub); line-height: 1.6; }
    .loading-wrap { flex: 1; display: flex; flex-direction: column; align-items: center;
      justify-content: center; gap: 14px; padding: 40px 20px; }
    .spinner { width: 36px; height: 36px; border: 3px solid var(--border);
      border-top-color: var(--accent); border-radius: 50%; animation: spin 0.8s linear infinite; }
    @keyframes spin { to { transform: rotate(360deg); } }
    .loading-label { font-size: 14px; color: var(--sub); }
    footer { padding: 16px 20px; background: var(--card); border-top: 1px solid var(--border);
      position: sticky; bottom: 0; display: flex; gap: 12px; }
    .btn { flex: 1; padding: 15px; border-radius: 12px; font-size: 15px; font-weight: 600;
      cursor: pointer; font-family: inherit; border: none; transition: opacity 0.15s, transform 0.1s; }
    .btn:active { transform: scale(0.98); opacity: 0.85; }
    .btn-primary { background: var(--accent); color: #fff; }
    .btn-primary:disabled { background: #93c5fd; cursor: not-allowed; }
    .btn-ghost { background: transparent; color: var(--accent); border: 1.5px solid var(--accent); flex: 0.6; }
    .btn-success { background: var(--success); color: #fff; }
    .btn-saving { display: flex; align-items: center; justify-content: center;
      gap: 10px; background: var(--accent); color: #fff; }
    .btn-saving .mini-spin { width: 16px; height: 16px; border: 2px solid rgba(255,255,255,0.4);
      border-top-color: #fff; border-radius: 50%; animation: spin 0.7s linear infinite; }
  </style>
</head>
<body>
<div class="shell">
  <header>
    <div class="eyebrow">E-Paper Weather Display</div>
    <h1>Setup Wizard</h1>
  </header>
  <div class="progress-bar" id="progressBar">
    <div class="progress-track">
      <div class="progress-seg active" id="seg0"></div>
      <div class="progress-seg" id="seg1"></div>
      <div class="progress-seg" id="seg2"></div>
      <div class="progress-seg" id="seg3"></div>
    </div>
    <div class="progress-labels">
      <span id="lbl0" class="active">Wi-Fi</span>
      <span id="lbl1">Location</span>
      <span id="lbl2">Display</span>
      <span id="lbl3">Done</span>
    </div>
  </div>
  <div class="loading-wrap" id="loadingWrap" style="display: none;">
    <div class="spinner"></div>
    <div class="loading-label">Fetching saved settings&hellip;</div>
  </div>
  <div class="step-wrap visible" id="step0">
    <div class="card">
      <div class="step-title">Wi-Fi Network</div>
      <div class="step-sub">Connect your weather station to your home network.</div>
      <div class="field">
        <label for="ssid">Network name (SSID)</label>
        <input type="text" id="ssid" placeholder="Your Wi-Fi name" autocomplete="off">
        <div class="field-error" id="ssidErr">Please enter a network name.</div>
      </div>
      <div class="field">
        <label for="password">Password</label>
        <div class="pw-wrap">
          <input type="password" id="password" placeholder="Leave blank to keep saved password" autocomplete="new-password">
          <button class="pw-toggle" id="pwToggle" type="button">Show</button>
        </div>
        <div class="field-hint" id="pwHint" style="display:none">A password is already saved. Leave blank to keep it.</div>
      </div>
      <div class="alert alert-warn">Changing Wi-Fi credentials will restart the device.</div>
    </div>
  </div>
  <div class="step-wrap" id="step1">
    <div class="card">
      <div class="step-title">Location</div>
      <div class="step-sub">Used for accurate weather data retrieval from OpenWeatherMap.</div>
      <div class="coord-row">
        <div class="field">
          <label for="latitude">Latitude</label>
          <input type="text" id="latitude" placeholder="e.g. 40.7128" inputmode="decimal">
          <div class="field-error" id="latErr">Enter a valid latitude (&minus;90 to 90).</div>
        </div>
        <div class="field">
          <label for="longitude">Longitude</label>
          <input type="text" id="longitude" placeholder="e.g. &minus;74.0060" inputmode="decimal">
          <div class="field-error" id="lonErr">Enter a valid longitude (&minus;180 to 180).</div>
        </div>
      </div>
      <div class="alert alert-info" id="coordPreview" style="margin-top:16px; display:none">
        <span id="coordText"></span>
      </div>
    </div>
  </div>
  <div class="step-wrap" id="step2">
    <div class="card">
      <div class="step-title">Display &amp; API</div>
      <div class="step-sub">Customize what appears on your e-paper screen.</div>
      <div class="field">
        <label for="screenTitle">Screen title</label>
        <input type="text" id="screenTitle" placeholder="E-Paper Weather Display" maxlength="32">
        <div class="field-hint">Shown at the top of the display. Max 32 characters.</div>
        <div class="field-error" id="titleErr">Please enter a screen title.</div>
      </div>
      <div class="field">
        <label for="apiKey">OpenWeatherMap API key</label>
        <input type="text" id="apiKey" placeholder="Paste your 32-character API key" autocomplete="off">
        <div class="field-hint">Free at <strong>openweathermap.org</strong> &rarr; My API Keys</div>
        <div class="field-error" id="apiErr">Please enter an API key.</div>
      </div>
    </div>
  </div>
  <div class="step-wrap" id="step3">
    <div class="card">
      <div id="reviewPane">
        <div class="step-title">Ready to save</div>
        <div class="step-sub">Review your settings, then tap <strong>Save to Device</strong>.</div>
        <div class="review-list" id="reviewList"></div>
      </div>
      <div class="success-wrap" id="successPane" style="display:none">
        <div class="success-icon">&#10003;</div>
        <div class="success-title">All set!</div>
        <div class="success-sub">
          Configuration saved. Your weather station will restart and connect to <strong id="successSsid"></strong>.
        </div>
      </div>
    </div>
  </div>
  <footer id="footer">
    <button class="btn btn-ghost" id="btnBack" style="display:none" type="button">Back</button>
    <button class="btn btn-primary" id="btnNext" type="button">Continue &rarr;</button>
  </footer>
</div>
<script>
(function () {
  var currentStep = 0;
  var totalSteps = 4;
  var hasSavedPassword = false;
  var isSaving = false;
  var loadingWrap = document.getElementById('loadingWrap');
  var footer = document.getElementById('footer');
  var btnBack = document.getElementById('btnBack');
  var btnNext = document.getElementById('btnNext');
  var pwToggle = document.getElementById('pwToggle');
  var pwInput = document.getElementById('password');
  var pwHint = document.getElementById('pwHint');

  function showStep(n) {
    for (var i = 0; i < totalSteps; i++) {
      var el = document.getElementById('step' + i);
      if (el) el.classList.toggle('visible', i === n);
      document.getElementById('seg' + i).classList.toggle('active', i <= n);
      document.getElementById('lbl' + i).classList.toggle('active', i === n);
    }
    btnBack.style.display = n > 0 ? '' : 'none';
    if (n === totalSteps - 1) {
      buildReview();
      btnNext.textContent = 'Save to Device';
      btnNext.className = 'btn btn-success';
    } else {
      btnNext.textContent = 'Continue →';
      btnNext.className = 'btn btn-primary';
    }
    currentStep = n;
  }

  function val(id) { return document.getElementById(id).value.trim(); }
  function err(id, show) { var el = document.getElementById(id); if (el) el.classList.toggle('visible', show); }
  function setInputError(id, hasError) { var el = document.getElementById(id); if (el) el.classList.toggle('error', hasError); }

  function validateStep(n) {
    if (n === 0) {
      var ok = val('ssid').length > 0;
      err('ssidErr', !ok); setInputError('ssid', !ok);
      return ok;
    }
    if (n === 1) {
      var lat = parseFloat(val('latitude'));
      var lon = parseFloat(val('longitude'));
      var latOk = val('latitude') !== '' && !isNaN(lat) && lat >= -90 && lat <= 90;
      var lonOk = val('longitude') !== '' && !isNaN(lon) && lon >= -180 && lon <= 180;
      err('latErr', !latOk); setInputError('latitude', !latOk);
      err('lonErr', !lonOk); setInputError('longitude', !lonOk);
      return latOk && lonOk;
    }
    if (n === 2) {
      var titleOk = val('screenTitle').length > 0;
      var apiOk = val('apiKey').length > 0;
      err('titleErr', !titleOk); setInputError('screenTitle', !titleOk);
      err('apiErr', !apiOk); setInputError('apiKey', !apiOk);
      return titleOk && apiOk;
    }
    return true;
  }

  function updateCoordPreview() {
    var lat = document.getElementById('latitude').value.trim();
    var lon = document.getElementById('longitude').value.trim();
    var preview = document.getElementById('coordPreview');
    var text = document.getElementById('coordText');
    if (lat && lon) { preview.style.display = ''; text.textContent = lat + '°, ' + lon + '°'; }
    else { preview.style.display = 'none'; }
  }
  document.getElementById('latitude').addEventListener('input', updateCoordPreview);
  document.getElementById('longitude').addEventListener('input', updateCoordPreview);

  function buildReview() {
    var rows = [
      ['Network', val('ssid')],
      ['Password', val('password') ? '••••••••' : '(keeping saved)'],
      ['Latitude', val('latitude') + '°'],
      ['Longitude', val('longitude') + '°'],
      ['Screen title', val('screenTitle')],
      ['API key', val('apiKey') ? val('apiKey').slice(0, 8) + '••••••••' : '(none)'],
    ];
    var html = rows.map(function(r) {
      return '<div class="review-row"><span class="review-key">' + r[0] + '</span><span class="review-val">' + r[1] + '</span></div>';
    }).join('');
    document.getElementById('reviewList').innerHTML = html;
  }

  pwToggle.addEventListener('click', function () {
    var showing = pwInput.type === 'text';
    pwInput.type = showing ? 'password' : 'text';
    pwToggle.textContent = showing ? 'Show' : 'Hide';
  });

  btnBack.addEventListener('click', function () { if (currentStep > 0) showStep(currentStep - 1); });

  btnNext.addEventListener('click', function () {
    if (isSaving) return;
    if (currentStep === totalSteps - 1) { doSave(); return; }
    if (validateStep(currentStep)) showStep(currentStep + 1);
  });

  function doSave() {
    isSaving = true;
    btnNext.innerHTML = '<span class="mini-spin"></span> Saving…';
    btnNext.className = 'btn btn-saving';
    var body = JSON.stringify({
      ssid: val('ssid'),
      password: val('password'),
      latitude: parseFloat(val('latitude')),
      longitude: parseFloat(val('longitude')),
      screen_title: val('screenTitle'),
      owm_api_key: val('apiKey'),
    });
    fetch('/config', { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: body })
      .then(function (res) { if (!res.ok) throw new Error('HTTP ' + res.status); showSuccess(); })
      .catch(function (e) {
        isSaving = false;
        btnNext.textContent = 'Retry Save';
        btnNext.className = 'btn btn-success';
        alert('Save failed: ' + e.message + '\n\nMake sure you are still connected to the device.');
      });
  }

  function showSuccess() {
    document.getElementById('reviewPane').style.display = 'none';
    document.getElementById('successPane').style.display = '';
    document.getElementById('successSsid').textContent = val('ssid');
    footer.style.display = 'none';
  }

  function init() {
    fetch('/config')
      .then(function (res) { return res.json(); })
      .then(function (cfg) {
        if (cfg.ssid)         document.getElementById('ssid').value = cfg.ssid;
        if (cfg.latitude)     document.getElementById('latitude').value = cfg.latitude;
        if (cfg.longitude)    document.getElementById('longitude').value = cfg.longitude;
        if (cfg.screen_title) document.getElementById('screenTitle').value = cfg.screen_title;
        if (cfg.owm_api_key)  document.getElementById('apiKey').value = cfg.owm_api_key;
        if (cfg.has_password) { hasSavedPassword = true; pwHint.style.display = ''; }
        startWizard();
      })
      .catch(function () { startWizard(); });
  }

  function startWizard() {
    loadingWrap.style.display = 'none';
    footer.style.display = '';
    showStep(0);
  }

  init();
})();
</script>
</body></html>
)HTML";

// ── Config portal (blocking) ──────────────────────────────────────────────────

void runConfigPortal() {
  Serial.println("[WX] Entering configuration portal");

  // ── Start soft AP ──────────────────────────────────────────
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID);
  Serial.print("[WX] AP started. Connect to: ");
  Serial.println(AP_SSID);
  Serial.print("[WX] Open browser: http://");
  Serial.println(AP_IP);

  WebServer server(80);

  // ── GET / → serve HTML page ────────────────────────────────
  server.on("/", HTTP_GET, [&server]() {
    server.sendHeader("Cache-Control", "no-cache");
    server.send_P(200, "text/html", CONFIG_HTML);
  });

  // ── GET /config → return stored settings as JSON ───────────
  server.on("/config", HTTP_GET, [&server]() {
    WxConfig cfg = loadConfig();

    JsonDocument doc;
    doc["ssid"]         = cfg.ssid;
    doc["has_password"] = (cfg.password.length() > 0); // never send plaintext pw
    doc["latitude"]     = cfg.latitude;
    doc["longitude"]    = cfg.longitude;
    doc["screen_title"] = cfg.screenTitle;
    doc["owm_api_key"]  = cfg.owmApiKey;

    String json;
    serializeJson(doc, json);

    server.sendHeader("Access-Control-Allow-Origin", "*");
    server.send(200, "application/json", json);
  });

  // ── OPTIONS /config → CORS preflight ──────────────────────
  server.on("/config", HTTP_OPTIONS, [&server]() {
    server.sendHeader("Access-Control-Allow-Origin",  "*");
    server.sendHeader("Access-Control-Allow-Methods", "POST, GET, OPTIONS");
    server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
    server.send(204);
  });

  // ── POST /config → save settings & restart ────────────────
  server.on("/config", HTTP_POST, [&server]() {
    if (!server.hasArg("plain")) {
      server.send(400, "application/json", "{\"error\":\"no body\"}");
      return;
    }

    JsonDocument doc;
    DeserializationError jsonErr = deserializeJson(doc, server.arg("plain"));
    if (jsonErr) {
      server.send(400, "application/json", "{\"error\":\"invalid JSON\"}");
      return;
    }

    // Load existing config so we can preserve the password if not supplied
    WxConfig existing = loadConfig();
    WxConfig next;

    next.ssid        = doc["ssid"]         | existing.ssid;
    next.latitude    = doc["latitude"]     | existing.latitude;
    next.longitude   = doc["longitude"]    | existing.longitude;
    next.screenTitle = doc["screen_title"] | existing.screenTitle;
    next.owmApiKey   = doc["owm_api_key"]  | existing.owmApiKey;

    // Keep old password if the client sent an empty string
    String newPw = doc["password"] | "";
    next.password = (newPw.length() > 0) ? newPw : existing.password;

    saveConfig(next);
    Serial.println("[WX] Config saved. Restarting…");

    server.sendHeader("Access-Control-Allow-Origin", "*");
    server.send(200, "application/json", "{\"status\":\"saved\"}");

    delay(800);   // give response time to reach the browser
    ESP.restart();
  });

  // ── 404 fallback → redirect to config page ─────────────────
  server.onNotFound([&server]() {
    server.sendHeader("Location", "/");
    server.send(302);
  });

  server.begin();
  Serial.println("[WX] HTTP server running");

  // ── Block here, serving requests ───────────────────────────
  while (true) {
    server.handleClient();
    yield();   // feed WDT
  }
}
