#include "RelayManager.h"

void RelayManager::write(uint8_t ch, bool on) {
  const bool level = cfg::RELAY_ACTIVE_LOW ? !on : on;
  digitalWrite(cfg::RELAY_PINS[ch], level ? HIGH : LOW);
}

void RelayManager::begin() {
  for (uint8_t i = 0; i < cfg::NUM_CH; i++) {
    // Write the OFF level before enabling the output to avoid a boot glitch.
    digitalWrite(cfg::RELAY_PINS[i], cfg::RELAY_ACTIVE_LOW ? HIGH : LOW);
    pinMode(cfg::RELAY_PINS[i], OUTPUT);
    write(i, false);
  }
}

void RelayManager::apply(const BoardState& state) {
  for (uint8_t i = 0; i < cfg::NUM_CH; i++) write(i, state.outputOn(i));
}
