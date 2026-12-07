# Changelog

All notable changes to this project are documented here.
Format based on [Keep a Changelog](https://keepachangelog.com/).

## [1.2.0] - 2026-10-18
### Added
- Installable PWA: web app manifest, service worker, app icons, in-page Install App button
- "Board not reachable" message when the connection drops

## [1.1.0] - 2026-10-18
### Changed
- Ported from ESP32 to NodeMCU ESP8266 (new pin map, A0 current sensing, EEPROM storage)
- POWER LED is now hard-wired to 3V3 (saves a GPIO)

## [1.0.0] - 2026-10-17
### Added
- 3-channel relay control (Light, Fan, Socket) with MAIN master switch
- Front-panel toggle switches with debouncing
- POWER / LOAD / FAULT status LEDs
- Over-current protection (16 A) with latched fault
- Mobile web interface with login, JSON API and mDNS (`mzboard.local`)
- Automatic hotspot fallback when home Wi-Fi is unavailable
- Optional state persistence in flash
- PlatformIO project with GitHub Actions build check
