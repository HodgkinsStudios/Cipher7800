# Cipher7800 — Consolidated Engineering History

HodgkinsStudios · Atari 7800 C++17 emulator · **historical summary, not a claim of current accuracy**.

This replaces redundant CP01–CP19 status/log/handoff duplicates in the source working tree. Full archival checkpoints and external manifests are maintained separately from this public source tree. Detailed gameplay/ROM traces remain historical diagnostics, not game certifications.

| Checkpoints | Development milestone |
|---|---|
| **CP01–CP02** | C++17 core/frontend separation, X11 initial GUI, keyboard/controller scaffolding, file/BIOS loading, basic SALLY CPU bring-up and Code::Blocks workspace. |
| **CP03–CP04** | Provisional MARIA rendering, early BIOS startup, audio FIFO and public core audio API. |
| **CP05–CP07** | MARIA extended headers, indirect graphics, physical DMA instrumentation, horizontal wrap and RIOT/WSYNC scheduling improvements. |
| **CP08** | RIOT PA7 IRQ and timer behavior, MARIA DMA budget, per-frame timing diagnostics; 19 synthetic test suites. |
| **CP09–CP10** | Cartridge variants, MARIA diagnostic line records, physical line-RAM modes, PAL raster handling and display-list pointer latch. |
| **CP11** | NMOS unofficial opcode subsets, POKEY cartridge locations and sound, stricter unsupported-board reports. |
| **CP12–CP13** | SuperGame switching, Activision/Absolute boards, SALLY indexed dummy reads, CLI interrupt delay and deeper ROM diagnostics. |
| **CP14** | Seven initial pre-DMA CPU slots, additional branch/BRK bus access behavior, POKEY RNG/clock work, optional BIOS bypass (ABI 1.8); 37 suites. |
| **CP15** | Reset input defaults, RIOT phase tracking, NMI/IRQ dummy fetches, stable LAS opcode; 41 suites. |
| **CP16** | Opt-in generic fixed Bank6 cartridge override, mirrored POKEY@4000 handling, C ABI 1.9; 43 suites. |
| **CP17** | TIA input read aliases, implied NOP bus access and retail ROM state regression diagnostics; 45 suites. |
| **CP18** | JSR/RTS/stack bus sequencing and approximate POKEY digital high-pass; 47 suites. |
| **CP19** | In-core ZIP ROM Store/Deflate loading with CRC/bounds and X11 native ZIP picker; 48 suites, two GUI smoke checks; C ABI v1.9 / 41 exports unchanged. |
| **CP20** | v0.1 source cleanup and document consolidation; separate full-developer and emulator-only build scripts; structured system completeness/accuracy review. No emulator hardware implementation changes. |
| **CP21** | Public repository preparation: branded README/icon assets, release notes, docs polish, CI and contribution templates. No emulator hardware changes. |

## Carry-forward warnings

The CP19 historical reports listed internal subjective engineering estimates; they were never validated Atari hardware accuracy scores. Known unresolved subjects include Robotron sparse graphics, MARIA DLI/NMI and CPU arbitration, BIOS/INPTCTRL timing, PAL/NTSC fidelity, and accurate TIA/POKEY sounds. The experimental CP20 cleanup does not address those.

Historical raw/ZIP equivalence results from CP19 may be inspected in `ZIP_ROM_VALIDATION_CP19.csv`. **No proprietary game ROM or BIOS bytes are distributed.**
