#pragma once
#include <Arduino.h>

/** Wi-Fi station with hotspot fallback, plus mDNS (http://mzboard.local). */
class NetworkManager {
 public:
  void begin();
  void loop();  // background reconnect
  bool isHotspot() const { return _hotspot; }
  String ip() const;

 private:
  bool _hotspot = false;
  uint32_t _lastRetry = 0;
};
