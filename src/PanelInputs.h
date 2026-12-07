#pragma once
#include "BoardController.h"
#include "DebouncedInput.h"

/** The four physical toggle switches on the front panel. */
class PanelInputs {
 public:
  void begin();
  /** Forward any switch changes to the controller. */
  void poll(BoardController& controller);

  bool mainPosition() const { return _main.isActive(); }
  bool channelPosition(uint8_t ch) const { return _ch[ch].isActive(); }

 private:
  DebouncedInput _main;
  DebouncedInput _ch[cfg::NUM_CH];
};
