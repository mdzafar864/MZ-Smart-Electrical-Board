#include "StatusLeds.h"

void StatusLeds::begin() {
  pinMode(cfg::PIN_LED_LOAD, OUTPUT);
  pinMode(cfg::PIN_LED_FAULT, OUTPUT);
}

void StatusLeds::selfTest() {
  digitalWrite(cfg::PIN_LED_LOAD, HIGH);
  digitalWrite(cfg::PIN_LED_FAULT, HIGH);
  delay(400);
  digitalWrite(cfg::PIN_LED_LOAD, LOW);
  digitalWrite(cfg::PIN_LED_FAULT, LOW);
}

void StatusLeds::update(const BoardState& state) {
  if (millis() - _lastBlink >= cfg::FAULT_BLINK_MS) {
    _lastBlink = millis();
    _blinkOn = !_blinkOn;
  }
  digitalWrite(cfg::PIN_LED_LOAD, state.anyOutputOn() ? HIGH : LOW);
  digitalWrite(cfg::PIN_LED_FAULT, (state.fault && _blinkOn) ? HIGH : LOW);
}
