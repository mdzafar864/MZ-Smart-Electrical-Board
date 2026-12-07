#pragma once
#include "BoardState.h"

/** Drives the 3 relay outputs from a BoardState. */
class RelayManager {
 public:
  /** Configure pins and force every relay OFF. Call first in setup(). */
  void begin();
  /** Apply the state: relay is ON only if state.outputOn(i). */
  void apply(const BoardState& state);

 private:
  void write(uint8_t ch, bool on);
};
