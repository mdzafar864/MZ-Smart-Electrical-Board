# Contributing

Thanks for helping improve the MZ Smart Electrical Board!

1. Fork the repo and create a branch: `git checkout -b feature/my-change`
2. Copy `include/secrets.h.example` to `include/secrets.h` (never commit it)
3. Build locally: `pio run`
4. Keep one module = one responsibility (see `docs/ARCHITECTURE.md`)
5. Update `CHANGELOG.md` and open a Pull Request

**Safety-related changes** (protection, relay logic) must describe how they
were tested on real hardware, with mains safely isolated or using a low-voltage
test setup.
