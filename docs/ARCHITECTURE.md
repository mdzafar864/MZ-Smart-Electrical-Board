# Architecture

The firmware follows a simple layered design. **Every** way of controlling the
board (front switches, web UI, protection) goes through one class,
`BoardController`, so behaviour is identical no matter who asks.

```mermaid
flowchart TD
    subgraph Inputs
        SW[PanelInputs<br/>4 toggle switches]
        WEB[WebUI<br/>phone / PC]
        CS[CurrentSensor<br/>ACS712]
    end

    PROT[Protection<br/>over-current trip]
    CTRL[BoardController<br/>core logic]
    STATE[(BoardState)]

    subgraph Outputs
        REL[RelayManager<br/>3 relays]
        LED[StatusLeds<br/>POWER / LOAD / FAULT]
        EEPROM[Storage<br/>flash]
    end

    SW --> CTRL
    WEB --> CTRL
    CS --> PROT --> CTRL
    CTRL --> STATE
    CTRL --> REL
    CTRL --> EEPROM
    STATE --> LED
    NET[NetworkManager<br/>Wi-Fi + hotspot + mDNS] --- WEB
```

## Modules

| Module | File | Responsibility |
|---|---|---|
| Entry point | `main.cpp` | Wires modules together, runs the loop |
| Configuration | `include/config.h` | Pins and tuning constants |
| Secrets | `include/secrets.h` | Wi-Fi + passwords (git-ignored) |
| State | `include/BoardState.h` | One struct describing the whole board |
| Controller | `BoardController` | All state changes + commit to relays/flash |
| Relays | `RelayManager` | Drives relay GPIOs (active-low aware) |
| Switches | `PanelInputs`, `DebouncedInput` | Non-blocking debounced front switches |
| LEDs | `StatusLeds` | POWER, LOAD, blinking FAULT |
| Sensor | `CurrentSensor` | RMS current measurement |
| Protection | `Protection` | Trips latched fault above 16 A for 2 s |
| Network | `NetworkManager` | STA connect, hotspot fallback, mDNS |
| Web | `WebUI`, `web_page.h` | Mobile page + JSON API |
| Storage | `Storage` | Saves state in flash (EEPROM emulation) |

## Rules of the design

- A relay is ON only when `MAIN on AND no fault AND channel requested`
  (`BoardState::outputOn`).
- Relays are forced OFF first thing in `setup()` to avoid a boot glitch.
- The main loop never blocks (except the 40 ms current sample every 500 ms),
  so switches and web stay responsive.
- Turning MAIN off acknowledges a latched fault.
