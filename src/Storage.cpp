#include "Storage.h"

#include <EEPROM.h>

// Layout: byte 0 = MAIN, bytes 1..NUM_CH = channels (1 = ON, anything else = OFF)
static constexpr size_t kBytes = 1 + cfg::NUM_CH;

void Storage::begin() { EEPROM.begin(kBytes); }

void Storage::load(BoardState& state) {
  state.mainOn = (EEPROM.read(0) == 1);
  for (uint8_t i = 0; i < cfg::NUM_CH; i++)
    state.channel[i] = (EEPROM.read(1 + i) == 1);
}

void Storage::save(const BoardState& state) {
  EEPROM.write(0, state.mainOn ? 1 : 0);
  for (uint8_t i = 0; i < cfg::NUM_CH; i++)
    EEPROM.write(1 + i, state.channel[i] ? 1 : 0);
  EEPROM.commit();  // only touches flash if a byte actually changed
}
