#pragma once
#include <Arduino.h>

/** ACS712 hall-effect current sensor, RMS measurement over 5 mains cycles. */
class CurrentSensor {
 public:
  void begin();
  /** Measure the zero-current midpoint. Call with all relays OFF. */
  void calibrate();
  /** @return RMS current in amps (takes ~100 ms). */
  float readRmsAmps();

 private:
  float _zero = 512.0f;
};
