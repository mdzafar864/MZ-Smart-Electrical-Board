#pragma once
#include <Arduino.h>

/** Non-blocking debounced switch. "Active" means closed to GND. */
class DebouncedInput {
 public:
  void begin(uint8_t pin, uint16_t debounceMs);
  /** @return true if the stable state changed since the last call. */
  bool update();
  bool isActive() const { return _stable; }

 private:
  uint8_t _pin = 0;
  uint16_t _debounceMs = 30;
  bool _stable = false;
  bool _lastRaw = false;
  uint32_t _changedAt = 0;
};
