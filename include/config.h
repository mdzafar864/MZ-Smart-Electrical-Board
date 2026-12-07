#pragma once
/**
 * @file config.h
 * @brief Hardware pin map and tuning constants for the MZ Smart Electrical Board.
 *
 * Wi-Fi credentials and passwords live in secrets.h (not committed to git).
 */
#include <Arduino.h>

namespace cfg {

// ---- Channels --------------------------------------------------------------
constexpr uint8_t NUM_CH = 3;
constexpr const char* CH_NAMES[NUM_CH] = {"Light", "Fan", "Socket"};

// NodeMCU ESP8266 pin map (D-labels are the silkscreen names on the board).
// Relay pins D3/D4/D0 are chosen because they are HIGH at boot, which keeps
// ACTIVE-LOW relay modules OFF while the chip starts. Do not use an
// active-HIGH relay module with this pin map.

// ---- Relay outputs (3-channel relay module, active LOW) --------------------
constexpr uint8_t RELAY_PINS[NUM_CH] = {0, 2, 16};  // D3, D4, D0 -> Light, Fan, Socket
constexpr bool RELAY_ACTIVE_LOW = true;

// ---- Front panel toggle switches (switch between GPIO and GND) -------------
constexpr uint8_t PIN_SW_MAIN = 5;                     // D1
constexpr uint8_t SWITCH_PINS[NUM_CH] = {4, 14, 12};   // D2, D5, D6 -> Light, Fan, Socket
constexpr uint16_t DEBOUNCE_MS = 30;

// ---- Status LEDs (each through a 330 ohm resistor to GND) ------------------
// POWER (green) has no GPIO: wire it 3V3 -> 330 ohm -> LED -> GND (always on).
constexpr uint8_t PIN_LED_LOAD = 13;   // D7, yellow
constexpr uint8_t PIN_LED_FAULT = 15;  // D8, red
constexpr uint16_t FAULT_BLINK_MS = 400;

// ---- Current sensor (ACS712-20A via 10k/20k divider) -----------------------
constexpr uint8_t PIN_CURRENT = A0;  // only ADC pin, 10-bit, 0-3.3 V on NodeMCU
constexpr float ADC_REF_V = 3.3f;
constexpr float ADC_MAX = 1023.0f;
constexpr float SENSOR_MV_PER_A = 66.7f;  // 100 mV/A * (20k/(10k+20k))
constexpr float NOISE_FLOOR_A = 0.15f;  // 10-bit ADC: ~0.05 A per step
constexpr uint32_t SENSE_INTERVAL_MS = 500;

// ---- Protection ------------------------------------------------------------
constexpr float MAX_LOAD_A = 16.0f;          // board rating
constexpr uint32_t OVERLOAD_TRIP_MS = 2000;  // time above limit before trip

// ---- Behaviour -------------------------------------------------------------
// false: physical switch positions decide the state at boot (recommended)
// true : restore last saved state from flash at boot
constexpr bool RESTORE_LAST_STATE_ON_BOOT = false;

// ---- Network ---------------------------------------------------------------
constexpr uint32_t WIFI_CONNECT_TIMEOUT_MS = 15000;
constexpr uint32_t WIFI_RETRY_INTERVAL_MS = 30000;

}  // namespace cfg
