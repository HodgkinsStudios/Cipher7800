# Changelog

Notable Cipher7800 changes are collected here. The v0.2 entry describes a local release candidate, not a published tag.

## v0.2 — experimental source preview (prepared locally)

### Desktop

- New CipherSMS-style SDL2 desktop with GTK3 file chooser, input remapping and gamepad selection, aspect-preserving and stretched fullscreen, and emulation speed controls.
- Add screenshots, AVI recording with PCM audio, replay-based save slots, keyboard rewind, input movies and native RAM cheats. Keep replay and audio menus compact.
- Retain the original X11 application as an optional fallback.

### Emulation

- Expand SALLY NMOS instruction, interrupt and bus-access handling and MARIA raster, line RAM, display-list DMA and boundary behavior.
- Improve RIOT timer, port readback and edge interrupts, TIA digital audio and controller input, and POKEY timers, noise phase, high-pass timing, PCM integration and serial logic.
- Support persistent region-specific NTSC/PAL BIOS selection and cartridge-free PAL BIOS execution while preserving native firmware authentication.
- Extend cartridge mapping, including bankset and partial original SOUPER, partial XBoard/XM, High Score Cartridge, YM2151 FM and COVOX DAC.
- Add regression coverage for mapper geometry and incomplete dumps, light gun and paddles, regional firmware, and CPU/DMA/audio boundary cases.

### Development

- Preserve C++17 shared-core architecture, C ABI major 1 (now v1.16, 62 exports), Code::Blocks projects and both build workflows.
- Consolidate documentation and remove private historical reports and generated output from the release tree. Add the completed v0.2 ROM startup assessment: 1,674 files and 3,348 boot configurations, including exact SHA-256 hashes and separate BIOS/bypass outcomes.

## v0.1 — experimental source preview

- Initial Linux/X11 application, independent C++17 emulation core, ROM and ZIP loading, optional BIOS and SDL2 controllers, and selected hardware and cartridge implementations.
- Initial synthetic regression and GUI smoke coverage, C ABI v1.9, and developer diagnostics.
