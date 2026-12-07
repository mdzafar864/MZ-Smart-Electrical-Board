#pragma once
/**
 * Copy this file to include/secrets.h and fill in your values.
 * include/secrets.h is git-ignored so your credentials are never committed.
 */

// Home Wi-Fi (station mode)
#define WIFI_SSID "Skynet"
#define WIFI_PASSWORD "A@9504655363@Z"

// Fallback hotspot created by the board when home Wi-Fi is not found
#define AP_SSID "MZ-Smart-Board"
#define AP_PASSWORD "change-me-123"  // min 8 characters

// Address on the local network: http://mzboard.local
#define MDNS_NAME "mzboard"

// Web login shown in the phone/PC browser
#define WEB_USER "admin"
#define WEB_PASS "change-me"
