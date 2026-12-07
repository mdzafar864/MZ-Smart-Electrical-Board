#include "WebUI.h"

#include "secrets.h"
#include "pwa_assets.h"
#include "web_page.h"

WebUI::WebUI(BoardController& controller) : _controller(controller) {}

void WebUI::begin() {
  _server.on("/", HTTP_GET, [this]() { onRoot(); });
  _server.on("/api/status", HTTP_GET, [this]() { onStatus(); });
  _server.on("/api/toggle", HTTP_GET, [this]() { onToggle(); });
  // PWA files are public: browsers fetch them without the login credentials.
  _server.on("/manifest.webmanifest", HTTP_GET, [this]() {
    sendAsset("application/manifest+json", PWA_MANIFEST, strlen_P(PWA_MANIFEST), "no-cache");
  });
  _server.on("/sw.js", HTTP_GET, [this]() {
    sendAsset("application/javascript", PWA_SW, strlen_P(PWA_SW), "no-cache");
  });
  _server.on("/icon-192.png", HTTP_GET, [this]() {
    sendAsset("image/png", reinterpret_cast<PGM_P>(ICON_192), ICON_192_LEN, "max-age=86400");
  });
  _server.on("/icon-512.png", HTTP_GET, [this]() {
    sendAsset("image/png", reinterpret_cast<PGM_P>(ICON_512), ICON_512_LEN, "max-age=86400");
  });
  _server.onNotFound([this]() { onNotFound(); });
  _server.begin();
  Serial.println("[WEB] Server started on port 80");
}

bool WebUI::authorised() {
  if (_server.authenticate(WEB_USER, WEB_PASS)) return true;
  _server.requestAuthentication();
  return false;
}

void WebUI::onRoot() {
  if (!authorised()) return;
  _server.send_P(200, "text/html", WEB_PAGE);
}

void WebUI::onStatus() {
  if (!authorised()) return;
  const BoardState& s = _controller.state();
  char json[256];
  snprintf(json, sizeof(json),
           "{\"main\":%s,\"light\":%s,\"fan\":%s,\"socket\":%s,"
           "\"load\":%s,\"fault\":%s,\"reason\":\"%s\",\"current\":%.2f}",
           s.mainOn ? "true" : "false", s.channel[0] ? "true" : "false",
           s.channel[1] ? "true" : "false", s.channel[2] ? "true" : "false",
           s.anyOutputOn() ? "true" : "false", s.fault ? "true" : "false",
           s.faultReason, s.currentA);
  _server.send(200, "application/json", json);
}

void WebUI::onToggle() {
  if (!authorised()) return;
  const String ch = _server.arg("ch");
  if (ch == "main") {
    _controller.toggleMain();
  } else if (ch == "reset") {
    _controller.resetFault();
  } else if (ch.length() == 1 && ch[0] >= '0' && ch[0] < '0' + cfg::NUM_CH) {
    _controller.toggleChannel(ch[0] - '0');
  } else {
    _server.send(400, "text/plain", "Bad channel");
    return;
  }
  _server.send(200, "text/plain", "OK");
}

void WebUI::sendAsset(const char* type, PGM_P data, size_t len, const char* cache) {
  _server.sendHeader("Cache-Control", cache);
  _server.send_P(200, type, data, len);
}

void WebUI::onNotFound() { _server.send(404, "text/plain", "Not found"); }
