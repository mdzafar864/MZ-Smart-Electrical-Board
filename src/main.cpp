/**
 * MZ TECH SOLUTION - Smart Electrical Board
 * "Smart Devices | Better Tomorrow"
 *
 * ESP8266 (NodeMCU) firmware: 3 relay channels (Light, Fan, Socket) + MAIN master switch,
 * status LEDs, over-current protection and a mobile web interface.
 *
 * See docs/ARCHITECTURE.md for how the modules fit together.
 */
#include <Arduino.h>

#include "BoardController.h"
#include "CurrentSensor.h"
#include "NetworkManager.h"
#include "PanelInputs.h"
#include "Protection.h"
#include "RelayManager.h"
#include "StatusLeds.h"
#include "Storage.h"
#include "WebUI.h"
#include "config.h"

static RelayManager relays;
static Storage storage;
static BoardController controller(relays, storage);
static PanelInputs inputs;
static StatusLeds leds;
static CurrentSensor sensor;
static Protection protection;
static NetworkManager network;
static WebUI web(controller);

static uint32_t lastSense = 0;

void setup() {
  Serial.begin(115200);
  Serial.println("\n=== MZ Tech Solution - Smart Electrical Board ===");

  relays.begin();  // all relays OFF before anything else
  inputs.begin();
  leds.begin();
  storage.begin();

  sensor.begin();
  sensor.calibrate();  // relays are OFF -> true zero-current reading

  bool chPos[cfg::NUM_CH];
  for (uint8_t i = 0; i < cfg::NUM_CH; i++) chPos[i] = inputs.channelPosition(i);
  controller.begin(inputs.mainPosition(), chPos);

  leds.selfTest();
  network.begin();
  web.begin();
}

void loop() {
  web.handle();
  inputs.poll(controller);

  if (millis() - lastSense >= cfg::SENSE_INTERVAL_MS) {
    lastSense = millis();
    const float amps = sensor.readRmsAmps();
    controller.setCurrent(amps);
    protection.update(controller, amps);
  }

  leds.update(controller.state());
  network.loop();
}
