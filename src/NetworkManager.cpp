#include "NetworkManager.h"

#include <ESP8266WiFi.h>
#include <ESP8266mDNS.h>

#include "config.h"
#include "secrets.h"

void NetworkManager::begin() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("[NET] Connecting to Wi-Fi");
  const uint32_t t0 = millis();
  while (WiFi.status() != WL_CONNECTED &&
         millis() - t0 < cfg::WIFI_CONNECT_TIMEOUT_MS) {
    delay(500);
    Serial.print('.');
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    _hotspot = false;
    Serial.printf("[NET] Connected: http://%s\n", WiFi.localIP().toString().c_str());
  } else {
    _hotspot = true;
    WiFi.mode(WIFI_AP);
    WiFi.softAP(AP_SSID, AP_PASSWORD);
    Serial.printf("[NET] Hotspot '%s' started: http://%s\n", AP_SSID,
                  WiFi.softAPIP().toString().c_str());
  }

  if (MDNS.begin(MDNS_NAME)) {
    MDNS.addService("http", "tcp", 80);
    Serial.printf("[NET] mDNS: http://%s.local\n", MDNS_NAME);
  }
}

void NetworkManager::loop() {
  MDNS.update();  // required on ESP8266
  if (_hotspot) return;
  if (WiFi.status() != WL_CONNECTED &&
      millis() - _lastRetry >= cfg::WIFI_RETRY_INTERVAL_MS) {
    _lastRetry = millis();
    WiFi.reconnect();
  }
}

String NetworkManager::ip() const {
  return _hotspot ? WiFi.softAPIP().toString() : WiFi.localIP().toString();
}
