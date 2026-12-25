# Cipher7800 — v0.3 release notes

[Documentation index](README.md) · [Project README](../README.md)

Cipher7800 v0.3 is an experimental Atari 7800 emulator source update for Linux. This version focuses on the desktop experience, while preserving the independent C++17 core and its C ABI.

## What's new

- Six-menu SDL2 desktop with System, Light and Dark appearances, compact menus and status bar, and optional Cairo text rendering.
- Seven-category Preferences screen, port-specific controller configuration, keyboard menu navigation and configurable host volume.
- Redesigned hardware, cheat, About and keyboard-shortcut screens.
- Consistent runtime storage at `~/.local/share/HodgkinsStudios/Cipher7800/`, with safe legacy input migration. Absolute `XDG_DATA_HOME` and explicitly chosen recording directories remain supported.
- Fixed preference and controller tab mouse hit testing and keyboard selection from mouse-opened menus.
- Preserved BIOS and HSC handling, region and expansion policies, replay-based saves and rewind, capture, TAS, cheats and the legacy X11 fallback.

## Verification and limitations

99/99 regression suites and all 62 public ABI exports pass local verification. The core/public headers remain unchanged. Synthetic NTSC and PAL frame and PCM hashes match the v0.2 build; additional SDL/XTest and GTK integration tests passed. Physical controllers, real desktop DPI, audible audio and actual file-manager behavior still need target-system validation. No new hardware accuracy or whole-ROM-library compatibility claim is made. The existing v0.2 historical startup assessment records 1,674 ROMs in both BIOS and bypass modes; startup is not full gameplay certification.

## Build

On Ubuntu install `build-essential libx11-dev libminizip-dev zlib1g-dev libsdl2-2.0-0 libgtk-3-0t64 libcairo2`, then run `./build_emulator.sh` and `./bin/Cipher7800`. On older Ubuntu releases use `libgtk-3-0`. The release is source-only; no commercial games or BIOS firmware are included. See the repository's README and `docs/` for full usage, release verification and compatibility details.
