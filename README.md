# MZ Smart Electrical Board

**Smart Devices | Better Tomorrow**

ESP8266 (NodeMCU) firmware for a 3-channel smart electrical board
(230 V AC, 16 A, 50 Hz). It controls Light, Fan and Socket outputs from
front-panel switches or a mobile web app, measures load current with an
ACS712 sensor, and cuts all outputs on over-current.

![Board overview](docs/images/board-overview.jpg)

[![Build firmware](https://github.com/YOUR_USERNAME/MZ-Smart-Electrical-Board/actions/workflows/build.yml/badge.svg)](https://github.com/YOUR_USERNAME/MZ-Smart-Electrical-Board/actions)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
![Platform: ESP8266](https://img.shields.io/badge/platform-ESP8266-informational)
![Framework: Arduino](https://img.shields.io/badge/framework-Arduino-00979D)
![Build: PlatformIO](https://img.shields.io/badge/build-PlatformIO-orange)

> **Mains warning.** This project switches 230 V AC, which can kill. Read
> [docs/SAFETY.md](docs/SAFETY.md) before wiring, and have a qualified
> electrician check the build. Software protection is a convenience, not a
> substitute for a fuse/MCB or RCD.

---

## Contents

- [Features](#features)
- [Specifications](#specifications)
- [Hardware](#hardware)
- [Quick start](#quick-start)
- [Controlling the board](#controlling-the-board)
- [Install as an app (PWA)](#install-as-an-app-pwa)
- [HTTP API](#http-api)
- [Current sensing and protection](#current-sensing-and-protection)
- [Configuration](#configuration)
- [Project structure](#project-structure)
- [Troubleshooting](#troubleshooting)
- [Known limitations](#known-limitations)
- [Roadmap](#roadmap)
- [License](#license)

---

## Features

| Area | Implementation |
|---|---|
| Local control | MAIN / LIGHT / FAN / SOCKET toggle switches, debounced (30 ms); any change updates the relays |
| Outputs | 3 relay channels (Light, Fan, Socket) gated by the MAIN master switch |
| Status LEDs | POWER (green, hard-wired to 3V3), LOAD (yellow, any output on), FAULT (red, blinks on fault) |
| Protection | Over-current trip at 16 A for 2 s, latched fault, relays forced OFF at boot |
| Remote control | Mobile web page and JSON API, protected by HTTP Basic login |
| Connectivity | Home Wi-Fi with mDNS (`http://mzboard.local`), automatic hotspot fallback when no router is found |
| Monitoring | Live RMS current readout on the web page |
| Persistence | MAIN and channel requests saved to flash (EEPROM emulation) and restored after power loss |
| Installable | PWA with manifest, icons and service worker; "Board not reachable" notice when the link drops |

## Specifications

| Parameter | Value |
|---|---|
| Controller | NodeMCU ESP8266 (ESP-12E/F, v1.0 or v3) |
| Mains rating | 230 V AC, 50 Hz, 16 A total |
| Channels | 3 relays, active LOW (Light, Fan, Socket) |
| Current sensor | ACS712-20A on A0 through a 10 k / 20 k divider |
| ADC | 10-bit, 0 to 3.3 V, about 0.05 A per step |
| Current sample window | 100 ms (5 mains cycles), RMS |
| Sensor update interval | 500 ms |
| Noise floor | 0.15 A (readings below this show as 0) |
| Trip threshold | 16 A for 2 s, latched until reset |
| Web server | Port 80, HTTP Basic auth |
| Fallback hotspot | `MZ-Smart-Board` at `192.168.4.1` (configurable) |

## Hardware

Bill of materials is in [docs/HARDWARE.md](docs/HARDWARE.md). Key parts:

- NodeMCU ESP8266 board
- 3-channel relay module, active LOW, opto-isolated, 10 A or more per channel (16 A preferred)
- ACS712-20A current sensor module
- 10 k and 20 k resistors for the sensor divider
- Isolated 5 V AC-DC supply (e.g. HLK-PM01)
- Fuse or MCB, and an RCD, rated for the load

### Pin map

| Function | NodeMCU pin | GPIO | Notes |
|---|---|---|---|
| Relay 1, LIGHT | D3 | 0 | Active LOW |
| Relay 2, FAN | D4 | 2 | Active LOW |
| Relay 3, SOCKET | D0 | 16 | Active LOW |
| Switch MAIN | D1 | 5 | Other side to GND |
| Switch LIGHT | D2 | 4 | Other side to GND |
| Switch FAN | D5 | 14 | Other side to GND |
| Switch SOCKET | D6 | 12 | Other side to GND |
| LED LOAD (yellow) | D7 | 13 | 330 Ω to GND |
| LED FAULT (red) | D8 | 15 | 330 Ω to GND |
| LED POWER (green) | 3V3 | n/a | 3V3, 330 Ω, LED, GND (always on, no GPIO) |
| ACS712 OUT | A0 | ADC | **Through the 10 k / 20 k divider** |

Why these pins: D3, D4 and D0 are HIGH at boot, so an **active-LOW** relay
module stays OFF while the chip starts. Do not use an active-HIGH relay module
with this pin map, and do not connect switches or LED-to-GND circuits to D3 or D4.

> **Flashing:** D3 is pulled LOW by the USB auto-reset circuit during upload, so
> relays can click. Keep mains disconnected whenever you upload firmware.

Full wiring, power path and divider details: [docs/WIRING.md](docs/WIRING.md).

## Quick start

Requires [PlatformIO](https://platformio.org/) (VS Code extension or CLI).

```bash
git clone https://github.com/YOUR_USERNAME/MZ-Smart-Electrical-Board.git
cd MZ-Smart-Electrical-Board

cp include/secrets.h.example include/secrets.h   # then edit Wi-Fi and passwords
pio run -e nodemcuv2 -t upload
pio device monitor
```

`include/secrets.h` is git-ignored so credentials are never committed. Change
the default web password before first use.

## Controlling the board

1. **Home Wi-Fi:** connect your phone to the same network and open
   `http://mzboard.local`, or the IP address printed in the serial monitor.
2. **No router:** connect to the hotspot named in `secrets.h`
   (default `MZ-Smart-Board`) and open `http://192.168.4.1`.
3. Log in with `WEB_USER` / `WEB_PASS` from `secrets.h`.

If `mzboard.local` does not resolve (common on older Android versions), use
the IP address instead.

## Install as an app (PWA)

The control page is a Progressive Web App with a manifest, icons and a service
worker, so it can be installed and opens in its own window.

| Device | How to install |
|---|---|
| **iPhone / iPad** (Safari) | Tap Share, then **Add to Home Screen**. Works as-is. |
| **Android** (Chrome) | One-time flag below, then tap **Install App** on the page (or browser menu, Install app). |
| **Windows / Mac / Linux** (Chrome, Edge) | One-time flag below, then click **Install App** (or the install icon in the address bar). |

**One-time flag for Android and desktop.** Browsers only allow PWA install over
HTTPS or `localhost`, and the board serves plain HTTP on your local network.
Tell the browser to trust the board's address:

1. Open `chrome://flags/#unsafely-treat-insecure-origin-as-secure`
   (Edge: `edge://flags/#unsafely-treat-insecure-origin-as-secure`).
2. Add the address you use, e.g. `http://mzboard.local` or `http://192.168.1.50`.
   If you use the IP, reserve it for the board in your router so it does not change.
3. Set the flag to **Enabled** and relaunch the browser.

The installed app still needs the board to be reachable (same Wi-Fi or the
board's hotspot). When offline it shows the last page with "Board not
reachable". Controls never run from cache, and `/api/*` is never cached.

## HTTP API

All `/api/*` endpoints and the control page require HTTP Basic auth. The PWA
files (`/manifest.webmanifest`, `/sw.js`, `/icon-192.png`, `/icon-512.png`) are
public because browsers fetch them without credentials.

| Endpoint | Description |
|---|---|
| `GET /` | Mobile control page |
| `GET /api/status` | JSON: `main`, `light`, `fan`, `socket`, `load`, `fault`, `reason`, `current` |
| `GET /api/toggle?ch=main` | Toggle MAIN |
| `GET /api/toggle?ch=0\|1\|2` | Toggle Light / Fan / Socket |
| `GET /api/toggle?ch=reset` | Reset the latched fault |

```bash
curl -u admin:change-me http://mzboard.local/api/status
curl -u admin:change-me "http://mzboard.local/api/toggle?ch=0"
```

## Current sensing and protection

The ACS712 live wire passes through the sensor terminals, in series with the
common load feed (after the MAIN switch, before the relays).

- **Divider:** the ACS712 runs from 5 V and can output up to 5 V, but the
  NodeMCU A0 input tolerates 3.3 V maximum. The 10 k / 20 k divider scales the
  output by 2/3, giving an effective 66.7 mV/A.
- **Zero point:** the zero-current midpoint is measured by `calibrate()` with
  all relays OFF, so start the board with no load connected.
- **RMS measurement:** samples are taken over a fixed 100 ms window (exactly 5
  cycles at 50 Hz) so the result does not depend on loop timing.
- **Resolution:** the 10-bit ADC gives about 0.05 A per step. That is suitable
  for overload protection and a rough display, **not for billing or energy metering**.
- **Trip logic:** current above the limit for the delay time latches a fault,
  turns all relays OFF and blinks the red LED until you reset it.

> **Sensor range check.** At 16 A RMS the peak current is about 22.6 A, which
> is above the ±20 A range of the ACS712-20A, so waveform peaks near the limit
> may clip. For a true 16 A continuous design, consider the ACS712-30A (66 mV/A;
> adjust `SENSOR_MV_PER_A` in `config.h` for the divider) and verify against
> a calibrated clamp meter.

## Configuration

Everything tunable is in [`include/config.h`](include/config.h):

| Setting | Purpose |
|---|---|
| `RELAY_PINS`, `SWITCH_PINS`, `PIN_LED_*` | Pin assignments |
| `RELAY_ACTIVE_LOW` | Relay polarity (keep `true` with this pin map) |
| `DEBOUNCE_MS` | Switch debounce time |
| `FAULT_BLINK_MS` | Fault LED blink period |
| `SENSOR_MV_PER_A`, `ADC_REF_V`, `ADC_MAX` | Sensor scaling |
| `NOISE_FLOOR_A` | Readings below this are reported as 0 A |
| `SENSE_INTERVAL_MS` | How often current is measured |
| Current limit, trip delay, boot behaviour | Protection settings |

Wi-Fi, hotspot and login credentials live in `include/secrets.h`.

## Project structure

```
MZ-Smart-Electrical-Board/
├── platformio.ini
├── include/
│   ├── config.h              # pins + tuning
│   ├── BoardState.h          # shared state
│   └── secrets.h.example     # copy to secrets.h (git-ignored)
├── src/
│   ├── main.cpp              # wiring of modules
│   ├── BoardController.*     # core logic
│   ├── RelayManager.*        # relay outputs
│   ├── PanelInputs.*         # front switches
│   ├── DebouncedInput.*
│   ├── StatusLeds.*
│   ├── CurrentSensor.*       # ACS712 RMS
│   ├── Protection.*          # over-current trip
│   ├── NetworkManager.*      # Wi-Fi, hotspot, mDNS
│   ├── WebUI.*  web_page.h   # HTTP interface
│   ├── pwa_assets.h          # manifest, service worker, icons
│   └── Storage.*             # flash persistence
├── docs/                     # ARCHITECTURE, WIRING, HARDWARE, SAFETY
└── .github/workflows/        # CI build
```

See [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) for the module design.

## Troubleshooting

| Symptom | Likely cause and fix |
|---|---|
| Relays click or flicker while uploading | Expected: D3 is pulled LOW by auto-reset. Disconnect mains before flashing. |
| Relays turn ON at boot | Relay module is active HIGH. Use an active-LOW module with this pin map. |
| `mzboard.local` not found | Use the IP from the serial monitor, or connect to the hotspot and use `192.168.4.1`. |
| Current reads non-zero with nothing connected | Sensor zero drift. Power-cycle with all loads off so `calibrate()` re-measures the midpoint. |
| Current reads 0 under a small load | Below the 0.15 A noise floor; this is by design. |
| No **Install App** button | The browser flag is not set, or the address does not match the one in the flag. |
| Immediate FAULT at power-up | Check the sensor divider wiring and that the ACS712 is not seeing a load before calibration. |

## Known limitations

- The web interface uses **HTTP Basic auth over plain HTTP**. Credentials are
  sent unencrypted, so use only on a trusted LAN and never expose port 80 to
  the internet.
- Toggle actions use `GET` requests, which is convenient but not CSRF-safe on
  an untrusted network.
- ADC resolution (10-bit) limits current accuracy; see
  [Current sensing](#current-sensing-and-protection).
- No voltage measurement, so power (W) and energy (kWh) are not reported.

## Roadmap

- [ ] Blynk / MQTT remote control from anywhere
- [ ] OLED display
- [ ] Voltage monitoring (ZMPT101B) and energy (kWh) metering
- [ ] Higher-resolution ADC (e.g. ADS1115) for better current accuracy
- [ ] Timers and schedules
- [ ] OTA firmware updates
- [ ] HTTPS or token-based auth

## License

[MIT](LICENSE) © 2026 MZ Tech Solutions

## Disclaimer

This project switches mains voltage and is provided as-is, without warranty.
You are responsible for safe construction and compliance with local electrical
regulations. See [docs/SAFETY.md](docs/SAFETY.md).
