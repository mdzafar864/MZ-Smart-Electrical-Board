#include "DebouncedInput.h"

void DebouncedInput::begin(uint8_t pin, uint16_t debounceMs) {
  _pin = pin;
  _debounceMs = debounceMs;
  pinMode(_pin, INPUT_PULLUP);
  _stable = _lastRaw = (digitalRead(_pin) == LOW);
}

bool DebouncedInput::update() {
  const bool raw = (digitalRead(_pin) == LOW);
  if (raw != _lastRaw) {
    _lastRaw = raw;
    _changedAt = millis();
  }
  if (raw != _stable && (millis() - _changedAt) >= _debounceMs) {
    _stable = raw;
    return true;
  }
  return false;
}
