#pragma once
#include "BoardState.h"

/** Persists MAIN and channel requests in ESP8266 flash (EEPROM emulation). */
class Storage {
 public:
  void begin();
  void load(BoardState& state);
  void save(const BoardState& state);
};
