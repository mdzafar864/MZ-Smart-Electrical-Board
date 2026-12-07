# Wiring

> **Mains warning:** 230 V AC can kill. Keep mains wiring physically separated
> from the NodeMCU and low-voltage side. Use a fuse/MCB. Have a qualified
> electrician check the build.

## NodeMCU ESP8266 pin map

| Function | NodeMCU pin | GPIO | Notes |
|---|---|---|---|
| Relay 1 - LIGHT | D3 | 0 | Relay module IN1 (active LOW) |
| Relay 2 - FAN | D4 | 2 | Relay module IN2 (active LOW) |
| Relay 3 - SOCKET | D0 | 16 | Relay module IN3 (active LOW) |
| Switch MAIN | D1 | 5 | Other side to GND |
| Switch LIGHT | D2 | 4 | Other side to GND |
| Switch FAN | D5 | 14 | Other side to GND |
| Switch SOCKET | D6 | 12 | Other side to GND |
| LED LOAD (yellow) | D7 | 13 | 330 ohm to GND |
| LED FAULT (red) | D8 | 15 | 330 ohm to GND |
| LED POWER (green) | 3V3 | - | 3V3 -> 330 ohm -> LED -> GND (always on, no GPIO) |
| ACS712 OUT | A0 | ADC | **Through voltage divider** |

Why these pins: the ESP8266 has very few usable GPIOs and some are boot
"strapping" pins. D3 (GPIO0) and D4 (GPIO2) must be HIGH at boot and D0
(GPIO16) is HIGH at boot too, so an **active-LOW** relay module stays OFF while
the chip starts. Do **not** connect switches or LEDs-to-GND to D3/D4, and do not
use an active-HIGH relay module with this pin map.

While flashing over USB, D3 is pulled LOW by the auto-reset circuit, so relays
can click. Keep mains disconnected whenever you upload firmware.

## Current sensor divider (important)

ACS712 runs from 5 V and outputs up to 5 V. The NodeMCU A0 pin tolerates 3.3 V
max (NodeMCU boards have an on-board divider; a bare ESP-12 module only allows 1 V).

```
ACS712 OUT ----[10k]----+----[20k]---- GND
                        |
                      A0
```

The ESP8266 ADC is 10-bit, so current resolution is about 0.05 A per step.
That is fine for overload protection and a rough display, not for billing.

The ACS712 live wire passes **through** the sensor terminals, in series with the
common load feed (after the MAIN switch / before the relays).

## Power

- NodeMCU (VIN pin) and relay module: 5 V from an isolated AC-DC supply (e.g. HLK-PM01).
- Common GND between NodeMCU, relay module and sensor.
- Relays must be rated for at least 16 A / 250 V AC.

## Power path (concept)

```
230V AC IN -> fuse/MCB -> ACS712 -> relay COM (x3) -> NO -> Light / Fan / Socket
```
