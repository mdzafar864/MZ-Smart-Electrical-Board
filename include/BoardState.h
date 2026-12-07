#pragma once
/**
 * @file BoardState.h
 * @brief Single source of truth for everything the board is doing.
 */
#include <Arduino.h>
#include "config.h"

struct BoardState {
  bool mainOn = false;
  bool channel[cfg::NUM_CH] = {false, false, false};  // requested state
  bool fault = false;
  const char* faultReason = "";
  float currentA = 0.0f;

  /** A relay is energised only if MAIN is on, no fault, and channel requested. */
  bool outputOn(uint8_t i) const { return mainOn && !fault && channel[i]; }

  bool anyOutputOn() const {
    for (uint8_t i = 0; i < cfg::NUM_CH; i++)
      if (outputOn(i)) return true;
    return false;
  }
};
