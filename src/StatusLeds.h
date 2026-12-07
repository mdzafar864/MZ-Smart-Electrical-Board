#pragma once
#include "BoardState.h"

/** LOAD (yellow) and FAULT (red) indicators. POWER (green) is hard-wired to 3V3. */
class StatusLeds {
 public:
  void begin();
  void selfTest();  // blink all LEDs once at boot
  void update(const BoardState& state);

 private:
  uint32_t _lastBlink = 0;
  bool _blinkOn = false;
};
