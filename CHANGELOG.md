# Changelog

Notable Cipher7800 changes are collected here. This document reports work completed in the source tree; it is **not** an assertion that a GitHub release or tag already exists.

## [0.1.0] — Release candidate (not yet published)

### Included
- Linux/X11 frontend with native file picking, keyboard mappings, optional SDL2 gamepad support, audio and BIOS controls.
- Separate C++17 `libCipher7800Core.so.1` library and C ABI v1.9 with 41 public exports.
- ROM support for `.a78`, `.bin`, `.rom` and Store/Deflate `.zip` containers; bounds checks and archive-entry CRC validation.
- Selected SALLY, MARIA, RIOT, TIA, POKEY and cartridge-board behaviors, with known accuracy limitations.
- Source for 48 synthetic regression suites, two GUI smoke tests, diagnostic tools and Code::Blocks projects.
- Independent developer and emulator-only build scripts.
- Professional README, emblem assets, release notes, API documentation, completeness audit and GitHub CI/template files.

### Known limitations
- CPU/MARIA cycle arbitration and DLI/NMI timing are incomplete.
- Graphics, PAL/NTSC behavior and audio are not hardware-accurate.
- Game compatibility is unverified; **zero games certified fully playable**.
- Only Linux/X11 and XWayland currently have a maintained frontend build.

### Verification
- Local synthetic regression suites: **48/48 passing**.
- Local GUI smoke and ZIP GUI smoke: passing.
- ABI export check: **41 public `cipher7800_` exports**.

See [the full audit](docs/SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md). For implementation chronology, see [development history](docs/DEVELOPMENT_HISTORY.md).
