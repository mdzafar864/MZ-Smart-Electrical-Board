#include "CurrentSensor.h"
#include "config.h"

void CurrentSensor::begin() { pinMode(cfg::PIN_CURRENT, INPUT); }

void CurrentSensor::calibrate() {
  double sum = 0;
  const int n = 1000;
  for (int i = 0; i < n; i++) {
    sum += analogRead(cfg::PIN_CURRENT);
    delayMicroseconds(200);
  }
  _zero = static_cast<float>(sum / n);
  Serial.printf("[SENSOR] zero point = %.1f\n", _zero);
}

float CurrentSensor::readRmsAmps() {
  // Sample for a fixed time window: 100 ms = exactly 5 cycles @ 50 Hz.
  const uint32_t windowUs = 100000;
  const uint32_t start = micros();
  double sumSq = 0;
  uint32_t n = 0;
  while (micros() - start < windowUs) {
    const float v = analogRead(cfg::PIN_CURRENT) - _zero;
    sumSq += static_cast<double>(v) * v;
    n++;
    delayMicroseconds(100);
  }
  if (n == 0) return 0.0f;
  const float rmsAdc = sqrtf(static_cast<float>(sumSq / n));
  const float rmsMilliVolt = rmsAdc * (cfg::ADC_REF_V / cfg::ADC_MAX) * 1000.0f;
  const float amps = rmsMilliVolt / cfg::SENSOR_MV_PER_A;
  return (amps < cfg::NOISE_FLOOR_A) ? 0.0f : amps;
}
