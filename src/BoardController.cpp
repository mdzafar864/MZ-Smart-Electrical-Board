#include "BoardController.h"

BoardController::BoardController(RelayManager& relays, Storage& storage)
    : _relays(relays), _storage(storage) {}

void BoardController::begin(bool mainPos, const bool* chPos) {
  if (cfg::RESTORE_LAST_STATE_ON_BOOT) {
    _storage.load(_state);
  } else {
    _state.mainOn = mainPos;
    for (uint8_t i = 0; i < cfg::NUM_CH; i++) _state.channel[i] = chPos[i];
  }
  commit(false);
}

void BoardController::commit(bool persist) {
  _relays.apply(_state);
  if (persist) _storage.save(_state);
}

void BoardController::setMain(bool on) {
  _state.mainOn = on;
  if (!on) {  // switching MAIN off acknowledges any latched fault
    _state.fault = false;
    _state.faultReason = "";
  }
  Serial.printf("[CTRL] MAIN -> %s\n", on ? "ON" : "OFF");
  commit(true);
}

void BoardController::toggleMain() { setMain(!_state.mainOn); }

void BoardController::setChannel(uint8_t ch, bool on) {
  if (ch >= cfg::NUM_CH) return;
  _state.channel[ch] = on;
  Serial.printf("[CTRL] %s -> %s\n", cfg::CH_NAMES[ch], on ? "ON" : "OFF");
  commit(true);
}

void BoardController::toggleChannel(uint8_t ch) {
  if (ch >= cfg::NUM_CH) return;
  setChannel(ch, !_state.channel[ch]);
}

void BoardController::tripFault(const char* reason) {
  _state.fault = true;
  _state.faultReason = reason;
  Serial.printf("[CTRL] FAULT: %s -> outputs cut off\n", reason);
  commit(false);
}

void BoardController::resetFault() {
  _state.fault = false;
  _state.faultReason = "";
  Serial.println("[CTRL] Fault reset");
  commit(false);
}
