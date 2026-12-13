# Cipher7800 — Consolidated Engineering History

HodgkinsStudios · Atari 7800 C++17 emulator · historical summary, not a claim of current accuracy.

| Stage | Major engineering milestones |
|---|---|
| v0.1 source preview | Independent C ABI core, Linux X11 application, initial SALLY/MARIA/RIOT/TIA/POKEY support, cartridge and ZIP loading, developer tools and synthetic tests. |
| v0.2 CPU and memory | Expanded NMOS arithmetic and opcode, interrupt, stack and bus-window behavior; improved I/O wait states and boot-mode decoding. |
| v0.2 video and input | MARIA display-list, DLL, line RAM, palette and DMA boundary refinements; improved controller switches, light gun and paddle models. |
| v0.2 audio | Refined TIA digital generation; POKEY timer/IRQ, serial, noise, high-pass and PCM integration; YM2151 FM and COVOX support. |
| v0.2 firmware and cartridges | Persistent dual-region BIOS handling, PAL BIOS-only execution, extended board mapping, partial SOUPER/XM/XBoard and original HSC firmware/SRAM support. |
| v0.2 desktop | CipherSMS-derived SDL2 UI, native chooser, configurable input, replay, recording, capture and cheats; legacy X11 fallback retained. |

| v0.3 desktop | CipherNES-derived theme, unified preferences, runtime migration, menu/port-tab fixes and additional end-to-end GUI verification; core and ABI unchanged. |

## Carry-forward warnings

Hardware support remains partial. Improvements to regression coverage do not measure total system accuracy. Historical internal checkpoint evidence is maintained separately, not in the distributable source tree. See [the current engineering audit](SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md) for outstanding work.
