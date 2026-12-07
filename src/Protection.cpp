#include "Protection.h"

void Protection::update(BoardController& controller, float amps) {
  if (controller.state().fault) {
    _overSince = 0;
    return;
  }
  if (amps > cfg::MAX_LOAD_A) {
    if (_overSince == 0) _overSince = millis();
    if (millis() - _overSince >= cfg::OVERLOAD_TRIP_MS)
      controller.tripFault("Over-current (>16A)");
  } else {
    _overSince = 0;
  }
}
