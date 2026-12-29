#pragma once

#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include <DNSServer.h>
#include <WebServer.h>
#include <WiFi.h>
#include "esp_coexist.h"
#include "esp_wifi.h"

#include "BoardLed.h"
#include "LuminaBle.h"
#include "LuminaProtocol.h"

// Reports the lamp's real Wi-Fi result on the scan characteristic.
namespace LuminaLink {

// The Arduino monitor is on the CH343 UART. With USB CDC on boot, Serial is the
// other port, so the join log is written to both.
inline void line(const char *text) {
  Serial.println(text);
#if ARDUINO_USB_CDC_ON_BOOT
  Serial0.println(text);
#endif
}

inline void linef(const char *fmt, ...) {
  char text[160];
  va_list args;
  va_start(args, fmt);
  vsnprintf(text, sizeof(text), fmt, args);
  va_end(args);
  line(text);
}

inline void copySsid(char *out, const uint8_t *ssid, uint8_t length) {
  if (length > 32) {
    length = 32;
  }
  memcpy(out, ssid, length);
  out[length] = '\0';
}

inline const char *reasonText(uint8_t reason) {
  switch (reason) {
    case 2:
      return "the router dropped the login. This board can only use 2.4 GHz";
    case 15:
    case 204:
      return "wrong password, handshake timed out";
    case 201:
      return "network not found. This board only joins 2.4 GHz";
    case 202:
      return "password rejected";
    case 203:
      return "the access point refused the connection";
    default:
      return nullptr;
  }
}

inline bool &joinBusy() {
  static bool busy = false;
  return busy;
}

inline bool &allowHomeJoin() {
  static bool allow = true;
  return allow;
}

enum class Phase : uint8_t { idle, ble, ap };

inline Phase &phase() {
  static Phase current = Phase::idle;
  return current;
}

inline uint32_t &phaseAt() {
  static uint32_t stamp = 0;
  return stamp;
}

inline uint32_t &bootAt() {
  static uint32_t stamp = 0;
  return stamp;
}

inline bool &expectSavedWifi() {
  static bool saved = false;
  return saved;
}

inline void expectSaved(bool saved) {
  expectSavedWifi() = saved;
}

inline bool &ignoringDrop() {
  static bool ignoring = false;
  return ignoring;
}

inline void startLog() {
  bootAt() = millis();
#if ARDUINO_USB_CDC_ON_BOOT
  Serial0.begin(115200);
#endif
  WiFi.onEvent([](arduino_event_id_t event, arduino_event_info_t info) {
    char name[33];
    switch (event) {
      case ARDUINO_EVENT_WIFI_STA_START:
        line("Wi-Fi radio on. Joining.");
        break;
      case ARDUINO_EVENT_WIFI_STA_CONNECTED:
        copySsid(name, info.wifi_sta_connected.ssid, info.wifi_sta_connected.ssid_len);
        linef("Joined \"%s\". Waiting for an IP address.", name);
        break;
      case ARDUINO_EVENT_WIFI_STA_GOT_IP:
        joinBusy() = false;
        if (phase() != Phase::ap) {
          LuminaBle::resumeAfterJoin();
        }
        linef("Wi-Fi connected. IP %s, RSSI %d dBm.", WiFi.localIP().toString().c_str(), WiFi.RSSI());
        break;
      case ARDUINO_EVENT_WIFI_STA_DISCONNECTED: {
        if (ignoringDrop()) {
          break;
        }
        joinBusy() = false;
        if (phase() != Phase::ap) {
          LuminaBle::resumeAfterJoin();
        }
        copySsid(name, info.wifi_sta_disconnected.ssid, info.wifi_sta_disconnected.ssid_len);
        const uint8_t reason = info.wifi_sta_disconnected.reason;
        if (reason == 201 && phase() != Phase::ap) {
          allowHomeJoin() = false;
        }
        const char *why = reasonText(reason);
        const int rssi = info.wifi_sta_disconnected.rssi;
        if (why != nullptr) {
          linef("Could not stay on \"%s\": %s (reason %u, RSSI %d). Retrying.", name, why, reason, rssi);
        } else {
          linef("Left \"%s\" (reason %u, RSSI %d). Retrying.", name, reason, rssi);
        }
        break;
      }
      default:
        break;
    }
  });
}

inline bool parseColor(const char *text, uint8_t &red, uint8_t &green, uint8_t &blue) {
  if (text == nullptr) {
    return false;
  }
  if (text[0] == '#') {
    text++;
  }
  if (strlen(text) != 6) {
    return false;
  }
  char *end = nullptr;
  const long value = strtol(text, &end, 16);
  if (end == nullptr || *end != '\0' || value < 0) {
    return false;
  }
  red = static_cast<uint8_t>((value >> 16) & 0xff);
  green = static_cast<uint8_t>((value >> 8) & 0xff);
  blue = static_cast<uint8_t>(value & 0xff);
  return true;
}

inline void (*&paintFn())(uint8_t, uint8_t, uint8_t) {
  static void (*fn)(uint8_t, uint8_t, uint8_t) = nullptr;
  return fn;
}

inline void setPaint(void (*fn)(uint8_t, uint8_t, uint8_t)) {
  paintFn() = fn;
}

struct BackControl {
  bool (*isOn)() = nullptr;
  void (*set)(bool) = nullptr;
};

inline BackControl &backControl() {
  static BackControl control;
  return control;
}

inline void (*&saveWifiFn())(const char *, const char *) {
  static void (*fn)(const char *, const char *) = nullptr;
  return fn;
}

inline void setSaveWifi(void (*fn)(const char *, const char *)) {
  saveWifiFn() = fn;
}

inline void (*&seekPaintFn())(uint8_t, uint8_t, uint8_t) {
  static void (*fn)(uint8_t, uint8_t, uint8_t) = nullptr;
  return fn;
}

inline void setSeekPaint(void (*fn)(uint8_t, uint8_t, uint8_t)) {
  seekPaintFn() = fn;
}

struct SetupJoin {
  bool active = false;
  bool failed = false;
  bool ready = false;
  uint32_t started = 0;
  uint32_t readyAt = 0;
  char ssid[33] = {};
  char password[65] = {};
};

inline SetupJoin &setupJoin() {
  static SetupJoin join;
  return join;
}

inline DNSServer &nameServer() {
  static DNSServer server;
  return server;
}

inline bool &apUp() {
  static bool up = false;
  return up;
}

inline WebServer &site() {
  static WebServer server(80);
  return server;
}

inline bool &siteUp() {
  static bool up = false;
  return up;
}

inline void handlePage() {
  uint8_t red = 255;
  uint8_t green = 176;
  uint8_t blue = 80;
  if (site().hasArg("c")) {
    uint8_t parsedRed = 0;
    uint8_t parsedGreen = 0;
    uint8_t parsedBlue = 0;
    if (parseColor(site().arg("c").c_str(), parsedRed, parsedGreen, parsedBlue)) {
      red = parsedRed;
      green = parsedGreen;
      blue = parsedBlue;
      if (paintFn() != nullptr) {
        paintFn()(red, green, blue);
      }
    }
  }

  char back[128] = "";
  if (backControl().set != nullptr) {
    if (site().hasArg("b")) {
      backControl().set(site().arg("b") == "1");
    }
    const bool on = backControl().isOn();
    snprintf(back, sizeof(back), "<form action=/><button name=b value=%d>Turn back light %s</button></form>", on ? 0 : 1, on ? "off" : "on");
  }

  char body[1024];
  snprintf(
    body,
    sizeof(body),
    "<!doctype html><meta name=viewport content=\"width=device-width,initial-scale=1\">"
    "<title>Lumina</title>"
    "<style>body{margin:0;min-height:100vh;display:grid;place-items:center;background:#14120e;color:#f6f1e7;font:18px system-ui}"
    "form{display:grid;gap:14px;width:min(280px,88vw)}input{height:64px;width:100%%;border:0;background:transparent}"
    "button{height:48px;border:0;border-radius:14px;background:#f6f1e7;color:#14120e;font:inherit}</style>"
    "<form method=GET action=/>"
    "<input type=color name=c value=\"#%02X%02X%02X\">"
    "<button>Set color</button></form>%s",
    red,
    green,
    blue,
    back
  );
  site().send(200, "text/html", body);
}

inline const char *pageStyle() {
  return
    "<meta name=viewport content=\"width=device-width,initial-scale=1\">"
    "<style>body{margin:0;min-height:100vh;display:grid;place-items:center;background:#14120e;color:#f6f1e7;font:18px system-ui}"
    "main{display:grid;gap:12px;width:min(340px,90vw);text-align:center}"
    "input,button{height:48px;border:0;border-radius:12px;padding:0 12px;font:inherit}"
    "button{background:#f6f1e7;color:#14120e}"
    ".big{font-size:32px;letter-spacing:.04em}</style>";
}

inline void sendSetupForm(bool failed) {
  site().send(
    200,
    "text/html",
    failed
      ? "<!doctype html><title>Lumina</title><meta name=viewport content=\"width=device-width,initial-scale=1\">"
        "<style>body{margin:0;min-height:100vh;display:grid;place-items:center;background:#14120e;color:#f6f1e7;font:18px system-ui}"
        "form{display:grid;gap:12px;width:min(320px,88vw)}input{height:48px;border:0;border-radius:12px;padding:0 12px;font:inherit}"
        "button{height:48px;border:0;border-radius:12px;background:#f6f1e7;color:#14120e;font:inherit}</style>"
        "<form method=POST><p>That network was not heard on 2.4 GHz.</p>"
        "<input name=s placeholder=Network required maxlength=32>"
        "<input name=p type=password placeholder=Password maxlength=64><button>Save</button></form>"
      : "<!doctype html><title>Lumina</title><meta name=viewport content=\"width=device-width,initial-scale=1\">"
        "<style>body{margin:0;min-height:100vh;display:grid;place-items:center;background:#14120e;color:#f6f1e7;font:18px system-ui}"
        "form{display:grid;gap:12px;width:min(320px,88vw)}input{height:48px;border:0;border-radius:12px;padding:0 12px;font:inherit}"
        "button{height:48px;border:0;border-radius:12px;background:#f6f1e7;color:#14120e;font:inherit}</style>"
        "<form method=POST><input name=s placeholder=Network required maxlength=32>"
        "<input name=p type=password placeholder=Password maxlength=64><button>Save</button></form>"
  );
}

inline void sendReadyPage() {
  const int left = 10 - static_cast<int>((millis() - setupJoin().readyAt) / 1000);
  const int seconds = left < 0 ? 0 : left;
  char body[1400];
  snprintf(
    body,
    sizeof(body),
    "<!doctype html><title>Lumina</title>%s"
    "<main id=copy><p>HomeKit code</p><p class=big>466-37-726</p>"
    "<p>Color page, after this phone rejoins your Wi-Fi</p><p class=big>http://%s/</p>"
    "<p id=hint>Tap anywhere to copy both</p><p>%d</p></main>"
    "<script>function copyText(){var t=document.getElementById('copy').innerText;"
    "var a=document.createElement('textarea');a.value=t;document.body.appendChild(a);a.select();"
    "document.execCommand('copy');a.remove();document.getElementById('hint').textContent='Copied';}"
    "document.body.addEventListener('click',copyText);</script>",
    pageStyle(),
    WiFi.localIP().toString().c_str(),
    seconds
  );
  site().send(200, "text/html", body);
}

inline void handleSetup() {
  SetupJoin &join = setupJoin();
  if (site().hasArg("s") && site().arg("s").length() > 0 && !join.active) {
    strncpy(join.ssid, site().arg("s").c_str(), sizeof(join.ssid) - 1);
    strncpy(join.password, site().arg("p").c_str(), sizeof(join.password) - 1);
    join.active = true;
    join.failed = false;
    join.ready = false;
    join.started = millis();
    WiFi.setSleep(false);
    WiFi.mode(WIFI_AP_STA);
    WiFi.begin(join.ssid, join.password);
    linef("Setup page is joining \"%s\".", join.ssid);
  }

  if (join.ready) {
    sendReadyPage();
    return;
  }
  if (join.active) {
    site().send(
      200,
      "text/html",
      "<!doctype html><meta http-equiv=refresh content=1><title>Lumina</title>"
      "<p style=\"font:18px system-ui;padding:24px\">Joining that network…</p>"
    );
    return;
  }
  const bool failed = join.failed;
  join.failed = false;
  sendSetupForm(failed);
}

inline void startAp() {
  if (apUp()) {
    return;
  }
  LuminaBle::pauseForJoin();
  WiFi.setSleep(false);
  WiFi.mode(WIFI_AP);
  WiFi.softAPConfig(IPAddress(192, 168, 4, 1), IPAddress(192, 168, 4, 1), IPAddress(255, 255, 255, 0));
  if (!WiFi.softAP("Lumina", "lumina123", 1)) {
    line("Could not open Wi-Fi \"Lumina\".");
    return;
  }
  nameServer().start(53, "*", IPAddress(192, 168, 4, 1));
  if (!siteUp()) {
    site().onNotFound(handleSetup);
    site().begin();
    siteUp() = true;
  }
  apUp() = true;
  BoardLed::seekMode = BoardLed::Seek::ap;
  phase() = Phase::ap;
  phaseAt() = millis();
  line("Wi-Fi \"Lumina\" is open. Password lumina123. Open http://192.168.4.1");
}

inline void stopAp() {
  if (!apUp()) {
    return;
  }
  WiFi.softAPdisconnect(true);
  apUp() = false;
}

inline void enterBle() {
  stopAp();
  LuminaBle::resumeAfterJoin();
  phase() = Phase::ble;
  phaseAt() = millis();
  BoardLed::seekMode = BoardLed::Seek::ble;
  line("Searching for the phone over Bluetooth.");
}

inline void notePhoneWifi() {
  allowHomeJoin() = true;
  phase() = Phase::idle;
  BoardLed::seekMode = BoardLed::Seek::off;
  stopAp();
}

inline bool seeking() {
  return BoardLed::seekMode != BoardLed::Seek::off;
}

inline void serviceSearch() {
  SetupJoin &join = setupJoin();
  if (join.active && !join.ready) {
    if (WiFi.status() == WL_CONNECTED && WiFi.localIP() != IPAddress(0, 0, 0, 0)) {
      join.ready = true;
      join.readyAt = millis();
      if (saveWifiFn() != nullptr) {
        saveWifiFn()(join.ssid, join.password);
      }
      BoardLed::seekMode = BoardLed::Seek::off;
      linef("Color page will be http://%s/", WiFi.localIP().toString().c_str());
    } else if (millis() - join.started > 20000) {
      join.active = false;
      join.failed = true;
      line("Setup join did not hear that network.");
    }
  }
  if (join.ready && millis() - join.readyAt > 10000) {
    line("Restarting onto the saved network.");
    ESP.restart();
  }

  if (apUp()) {
    nameServer().processNextRequest();
    site().handleClient();
  }
  if (join.active) {
    return;
  }

  if (WiFi.status() == WL_CONNECTED && !apUp()) {
    phase() = Phase::idle;
    BoardLed::seekMode = BoardLed::Seek::off;
    return;
  }

  const uint32_t now = millis();
  if (phase() == Phase::idle) {
    if (joinBusy()) {
      return;
    }
    if (expectSavedWifi() && allowHomeJoin() && now - bootAt() < 15000) {
      return;
    }
    enterBle();
    return;
  }

  if (phase() == Phase::ble) {
    if (LuminaBle::phoneConnected()) {
      phaseAt() = now;
    } else if (now - phaseAt() > 30000) {
      startAp();
    }
    return;
  }

  if (WiFi.softAPgetStationNum() > 0) {
    phaseAt() = now;
  } else if (now - phaseAt() > 60000) {
    enterBle();
  }
}

inline void paintSeek() {
  if (seekPaintFn() == nullptr || BoardLed::seekMode == BoardLed::Seek::off) {
    return;
  }
  uint8_t red = 0;
  uint8_t green = 0;
  uint8_t blue = 0;
  BoardLed::seekRgb(red, green, blue);
  seekPaintFn()(red, green, blue);
}

inline void startSite() {
  if (siteUp() || WiFi.status() != WL_CONNECTED) {
    return;
  }
  site().on("/", HTTP_GET, handlePage);
  site().begin();
  siteUp() = true;
  linef("Color page: http://lumina.local/   IP %s", WiFi.localIP().toString().c_str());
}

// HomeSpan calls this instead of WiFi.begin(). A second begin while the first
// is still logging in makes the router cancel it. Bluetooth stays quiet until
// the attempt finishes. The BSSID is pinned so a dual-band router cannot steer
// this 2.4 GHz-only radio onto a band it cannot use.
inline void beginWifi(const char *ssid, const char *password) {
  if (phase() != Phase::idle || !allowHomeJoin()) {
    return;
  }
  if (joinBusy()) {
    line("Join already running.");
    return;
  }
  if (ssid == nullptr || ssid[0] == '\0') {
    return;
  }
  if (WiFi.status() == WL_CONNECTED) {
    line("Leaving the current network first.");
    WiFi.disconnect(false, false);
    return;
  }

  joinBusy() = true;
  LuminaBle::pauseForJoin();
  delay(300);

  WiFi.setSleep(false);
  WiFi.setHostname("lumina");
  esp_coex_preference_set(ESP_COEX_PREFER_WIFI);
  const bool hasPassword = password != nullptr && password[0] != '\0';
  WiFi.setMinSecurity(hasPassword ? WIFI_AUTH_WPA2_PSK : WIFI_AUTH_OPEN);
  WiFi.setScanMethod(WIFI_ALL_CHANNEL_SCAN);
  WiFi.setSortMethod(WIFI_CONNECT_AP_BY_SIGNAL);

  uint8_t bssid[6] = {};
  const uint8_t *chosen = nullptr;
  int32_t channel = 0;
  const int found = WiFi.scanNetworks(false, true, false, 300, 0, ssid);
  int best = -1;
  for (int i = 0; i < found; i++) {
    if (WiFi.SSID(i) != ssid) {
      continue;
    }
    if (best < 0 || WiFi.RSSI(i) > WiFi.RSSI(best)) {
      best = i;
    }
  }
  if (best >= 0) {
    memcpy(bssid, WiFi.BSSID(best), 6);
    chosen = bssid;
    channel = WiFi.channel(best);
    linef(
      "Heard \"%s\" on channel %ld, RSSI %d, radio %02X:%02X:%02X:%02X:%02X:%02X.",
      ssid,
      static_cast<long>(channel),
      WiFi.RSSI(best),
      bssid[0], bssid[1], bssid[2], bssid[3], bssid[4], bssid[5]
    );
  } else {
    WiFi.scanDelete();
    linef("Can't hear \"%s\" on 2.4 GHz. Searching for the phone next.", ssid);
    joinBusy() = false;
    allowHomeJoin() = false;
    LuminaBle::resumeAfterJoin();
    return;
  }
  WiFi.scanDelete();

  const char *pass = password == nullptr ? "" : password;
  if (WiFi.begin(ssid, pass, channel, chosen, false) == WL_CONNECT_FAILED) {
    joinBusy() = false;
    LuminaBle::resumeAfterJoin();
    line("Could not start the join.");
    return;
  }

  esp_wifi_set_ps(WIFI_PS_NONE);
  esp_wifi_set_protocol(WIFI_IF_STA, WIFI_PROTOCOL_11B | WIFI_PROTOCOL_11G | WIFI_PROTOCOL_11N);
  esp_wifi_set_bandwidth(WIFI_IF_STA, WIFI_BW_HT20);

  wifi_config_t conf;
  const esp_err_t read = esp_wifi_get_config(WIFI_IF_STA, &conf);
  if (read == ESP_OK) {
    conf.sta.pmf_cfg.capable = false;
    conf.sta.pmf_cfg.required = false;
    conf.sta.threshold.rssi = -127;
    if (hasPassword) {
      conf.sta.threshold.authmode = WIFI_AUTH_WPA2_PSK;
    }
    const esp_err_t wrote = esp_wifi_set_config(WIFI_IF_STA, &conf);
    const esp_err_t started = (wrote == ESP_OK) ? esp_wifi_connect() : wrote;
    if (wrote != ESP_OK || started != ESP_OK) {
      joinBusy() = false;
      LuminaBle::resumeAfterJoin();
    }
    linef("Starting join to \"%s\". config %s, connect %s.", ssid, esp_err_to_name(wrote), esp_err_to_name(started));
    return;
  }

  const esp_err_t started = esp_wifi_connect();
  if (started != ESP_OK) {
    joinBusy() = false;
    LuminaBle::resumeAfterJoin();
  }
  linef("Starting join to \"%s\". connect %s.", ssid, esp_err_to_name(started));
}

inline void joining(const char *ssid, const char *password) {
  linef(
    "Password saved. Joining \"%s\" with password \"%s\".",
    ssid == nullptr ? "" : ssid,
    password == nullptr ? "" : password
  );
}

inline uint32_t &lastPublish() {
  static uint32_t stamp = 0;
  return stamp;
}

inline void publish() {
  uint8_t state = 0;
  uint8_t ip[4] = {};
  int8_t rssi = 0;
  String ssid;
  switch (WiFi.status()) {
    case WL_CONNECTED:
      state = 1;
      {
        const IPAddress address = WiFi.localIP();
        ip[0] = address[0];
        ip[1] = address[1];
        ip[2] = address[2];
        ip[3] = address[3];
      }
      rssi = static_cast<int8_t>(WiFi.RSSI());
      ssid = WiFi.SSID();
      break;
    case WL_CONNECT_FAILED:
    case WL_NO_SSID_AVAIL:
      state = 2;
      break;
    default:
      state = 0;
      break;
  }

  uint8_t packet[9 + LuminaProtocol::maxSsid];
  size_t length = LuminaProtocol::encodeWifiStatus(
    packet,
    sizeof(packet),
    state,
    rssi,
    ip,
    ssid.c_str()
  );
  if (length > 0 && backControl().isOn != nullptr) {
    packet[length++] = backControl().isOn();
  }
  if (length > 0) {
    LuminaBle::publishScan(packet, length);
  }
}

inline void poke() {
  lastPublish() = 0;
}

inline void onConnection(int status) {
  BoardLed::wifiUp = status != 0;
  poke();
  if (status != 0) {
    startSite();
  }
}

inline void tick() {
  serviceSearch();
  paintSeek();
  if (!apUp() && !siteUp() && WiFi.status() == WL_CONNECTED) {
    startSite();
  }
  if (siteUp() && !apUp()) {
    site().handleClient();
  }
  if (!LuminaBle::phoneConnected()) {
    return;
  }
  const uint32_t now = millis();
  if (lastPublish() != 0 && now - lastPublish() < 2000) {
    return;
  }
  lastPublish() = now;
  publish();
}

}  // namespace LuminaLink
