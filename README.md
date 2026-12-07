# MZ Smart Electrical Board

**Smart Devices | Better Tomorrow** - ESP8266 (NodeMCU) firmware for a 3-channel smart
electrical board (230 V AC, 16 A, 50 Hz) with Light, Fan and Socket control,
MAIN master switch, status LEDs, over-current protection and a mobile web app.

![Board overview](docs/images/board-overview.jpg)

[![Build firmware](https://github.com/YOUR_USERNAME/MZ-Smart-Electrical-Board/actions/workflows/build.yml/badge.svg)](https://github.com/YOUR_USERNAME/MZ-Smart-Electrical-Board/actions)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)

## Features

| Board feature | Implementation |
|---|---|
| MAIN / LIGHT / FAN / SOCKET toggle switches | Debounced inputs, any change updates the relay |
| 3 relay channels | Light (D3), Fan (D4), Socket (D0) |
| POWER / LOAD / FAULT LEDs | Green always on (hard-wired), yellow when load active, red blinks on fault |
| Universal socket + AC output | Driven by the Socket relay |
| Safe and reliable | Over-current trip at 16 A (2 s), latched fault, relays OFF at boot |
| Smart control | Mobile web page + JSON API, login protected |
| Easy access | `http://mzboard.local`, or own hotspot if no router |
| Energy efficient | Live current display; optional state restore |

## Quick start

Requires [PlatformIO](https://platformio.org/) (VS Code extension or CLI).

```bash
git clone https://github.com/YOUR_USERNAME/MZ-Smart-Electrical-Board.git
cd MZ-Smart-Electrical-Board

cp include/secrets.h.example include/secrets.h   # then edit your Wi-Fi + passwords
pio run -t upload
pio device monitor
```

Wiring is described in [docs/WIRING.md](docs/WIRING.md). Read
[docs/SAFETY.md](docs/SAFETY.md) before connecting mains.

## Control from your phone

1. **Home Wi-Fi:** connect your phone to the same Wi-Fi and open
   `http://mzboard.local` (or the IP shown in the serial monitor).
2. **No router:** connect to the hotspot named in `secrets.h`
   (default `MZ-Smart-Board`) and open `http://192.168.4.1`.
3. Log in with `WEB_USER` / `WEB_PASS` from `secrets.h`.

Tip: use "Add to Home Screen" in your browser for an app-like icon.

## Install as an app (PWA)

The control page is a Progressive Web App: it has a manifest, icons and a
service worker, so it can be installed on a phone or laptop and opens in its
own window like a native app.

| Device | How to install |
|---|---|
| **iPhone / iPad** (Safari) | Open the page, tap Share, then **Add to Home Screen**. Works as-is. |
| **Android** (Chrome) | Needs the one-time flag below, then tap **Install App** on the page (or browser menu, Install app). |
| **Windows / Mac / Linux** (Chrome, Edge) | Needs the one-time flag below, then click **Install App** on the page (or the install icon in the address bar). |

**One-time flag for Android and desktop.** Browsers only allow PWA install on
HTTPS or `localhost`, and the board serves plain HTTP on your local network.
Tell the browser to trust your board's address:

1. Open `chrome://flags/#unsafely-treat-insecure-origin-as-secure`
   (Edge: `edge://flags/...`).
2. Add the address you use, e.g. `http://mzboard.local` (or `http://192.168.1.50`
   if you use the IP; give the board a fixed IP in your router so it does not change).
3. Set the flag to **Enabled** and relaunch the browser.

The installed app needs the board to be reachable (same Wi-Fi or the board's
hotspot). Offline it shows the last page with "Board not reachable"; controls
never run from cache. The `/api/*` calls are never cached.

## HTTP API

All endpoints use HTTP Basic auth.

| Endpoint | Description |
|---|---|
| `GET /` | Mobile control page |
| `GET /api/status` | JSON: `main, light, fan, socket, load, fault, reason, current` |
| `GET /api/toggle?ch=main` | Toggle MAIN |
| `GET /api/toggle?ch=0\|1\|2` | Toggle Light / Fan / Socket |
| `GET /api/toggle?ch=reset` | Reset latched fault |

Example:

```bash
curl -u admin:change-me http://mzboard.local/api/status
```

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

See [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) for the design.

## Configuration

Everything tunable is in [`include/config.h`](include/config.h): pins, relay
polarity (`RELAY_ACTIVE_LOW`), current limit, trip delay, boot behaviour.

## Roadmap

- [ ] Blynk / MQTT remote control from anywhere
- [ ] OLED display
- [ ] Voltage monitoring (ZMPT101B) and energy (kWh) metering
- [ ] Timers and schedules
- [ ] OTA firmware updates

## License

[MIT](LICENSE) (c) 2026 MZ Tech Solution

## Disclaimer

This project switches mains voltage. See [docs/SAFETY.md](docs/SAFETY.md).
