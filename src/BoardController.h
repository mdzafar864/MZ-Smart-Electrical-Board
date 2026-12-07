#pragma once
#include "BoardState.h"
#include "RelayManager.h"
#include "Storage.h"

/**
 * Core business logic. Every source of control (front switches, web UI,
 * protection) goes through this class so behaviour stays consistent.
 */
class BoardController {
 public:
  BoardController(RelayManager& relays, Storage& storage);

  /** @param mainPos / chPos  current physical switch positions */
  void begin(bool mainPos, const bool* chPos);

  void setMain(bool on);
  void setChannel(uint8_t ch, bool on);
  void toggleChannel(uint8_t ch);
  void toggleMain();

  void tripFault(const char* reason);
  void resetFault();
  void setCurrent(float amps) { _state.currentA = amps; }

  const BoardState& state() const { return _state; }

 private:
  void commit(bool persist);

  RelayManager& _relays;
  Storage& _storage;
  BoardState _state;
};
