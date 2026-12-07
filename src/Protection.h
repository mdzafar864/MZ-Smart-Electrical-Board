#pragma once
#include "BoardController.h"

/** Over-current protection: trips and latches if load exceeds the rating. */
class Protection {
 public:
  void update(BoardController& controller, float amps);

 private:
  uint32_t _overSince = 0;  // 0 = not currently over the limit
};
