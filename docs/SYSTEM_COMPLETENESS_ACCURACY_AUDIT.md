# Cipher7800 — System Completeness & Accuracy Audit

**HodgkinsStudios · v0.1 experimental source — engineering review**  
**Review date:** 2026-11-15 (America/Toronto) · **Source baseline:** verified CP19, SHA-256 `62b8581bfa522494a11004abdd1ffdfba63643abe116dc34f47ccc1db5e1ee96` · **Base audit:** CP20 · **Public repository documentation revision:** CP21 (no emulator hardware changes)

> **Read this first:** Cipher7800 is an experimental Atari 7800 emulator, not a certified hardware-accurate or broadly compatible implementation. A passing synthetic regression suite establishes that explicitly tested behavior remains stable; it does **not** establish hardware accuracy or game playability.

## Executive assessment

**Release engineering:** The C++17 shared core and Linux/X11 frontend are buildable and independently organized. The v1.9 C ABI exposes 41 entry points. A synthetic regression suite contains 48 executable cases, while separate X11 GUI and ZIP-picker smoke tests exercise the application. Build-generated objects, libraries, executables and old handoff material are excluded from the cleaned source archive. The project is ready for a **clearly marked experimental / early v0.1 source preview**, subject to transparent compatibility disclosures. It is **not ready to advertise general Atari 7800 gameplay compatibility or timing accuracy**.

**Hardware correctness:** The CPU is instruction-interpreted rather than HALT/RDY/phi2-cycle driven; MARIA raster rendering and DMA use an estimated budget rather than actual bus transfer phases; TIA/POKEY are approximate digital synthesizers; cartridge-board support is intentionally a subset. These weaknesses can manifest as missing graphics, stalled games, wrong interrupts, timing drift, or inaccurate sound despite a successful ROM load.

**Gameplay certification:** **0 titles have been certified** by complete menu/gameplay/input/audio/playthrough validation on hardware-equivalent reference output. Prior traces showing ROMs stepping hundreds of frames should *not* be counted as certified working games.

## Scope, method, and evidence standard

1. Authenticated CP19 against its external Google Drive SHA-256 manifest; extracted the exact checkpoint, then made changes only in a copy.
2. Reviewed the real implementation in `src/core/`, `src/frontend/`, public `include/cipher7800/core_api.h`, build scripts, Code::Blocks projects, and regression tests. Selected key paths are cited below so findings are actionable.
3. Performed a clean compiler/linker build, `make test`, both X11 smoke targets, and symbol export check in the original CP19 baseline. These checks passed in CP20; they are repeated during the public-repository preparation validation.
4. Compared high-level intended behavior against the Atari 7800 Software Guide and publicly described hardware registers/timing; **this is a static source review, not a logic-analyzer, waveform, or golden-frame validation**.
5. No proprietary game ROMs or BIOS data were added, included in the ZIP, or needed by the synthetic suite.

**Labels used below:** *Implemented* = code path exists and the described local tests pass; *Partial* = modeled, but notable features or fidelity are missing; *Unverified* = no adequate independent validation; *Absent* = not implemented. No subjective maturity percentage is presented as an accuracy score.

## Component-by-component findings

| Area | What is implemented | Accuracy / completeness gap | Assessment |
|---|---|---|---|
| **SALLY (6502C) CPU** | All 151 documented NMOS official opcodes are reported by the API; BCD arithmetic, IRQ/NMI/BRK, branch/page penalties, and numerous stable unofficial opcodes; selected dummy reads and stack bus sequencing | Whole instructions advance atomically; no full per-bus-phase HALT/RDY interface; incomplete/unstable unofficial opcodes deliberately stop; no full independent instruction trace certification | **Partial — high risk** |
| **MARIA graphics** | DLL zones, extended headers, direct/indirect character fetches, holey DMA, 160/320 display modes, two 160×5-bit line buffers, transparency/overlap, palette registers and PAL viewport | Fetch/pixel pipeline and DMA startup/shutdown are not oscillator-exact; DLI/NMI is asserted at an approximate point; color palettes are approximate; game visual comparison is incomplete | **Partial — critical** |
| **CPU/MARIA timing** | NTSC/PAL raster loops, approximately alternating 114/113 CPU slots, 7-slot pre-DMA head-start, scanline DMA budget, WSYNC stalls and instrumentation | No SALLY cycle-by-cycle bus ownership, slow I/O phi2 coupling, precise NMI sampling or correct DMA write-stall interactions. Instruction-boundary credit overshoot remains possible | **Partial — critical** |
| **RIOT 6532** | Joystick/console switches, DDR/output latches, timer with 1/8/64/1024 prescaler, timer underflow, PA7 edge IRQ and selected aliases | Timer phase is coarsely advanced in frame slices; full open-bus electrical behavior and hardware clock-by-clock interaction not established | **Partial** |
| **Memory, RAM and BIOS** | Main RAM/mirrors, zero-page/stack mappings, BIOS storage and optional overlay/bypass, reset vector selection, INPTCTRL lock control | Some 7800 decode/overlay sequencing is still provisional; bus electrical effects, complete reset sequencing and 2600-mode mapping are unverified or absent | **Partial** |
| **TIA input and audio** | Input pin register reads, console control, 2-channel 48 kHz PCM, approximate AUDC tone/noise families, mute and bounded audio queue | TIA graphics/2600 compatibility mode not emulated; analog paddles and discharge timing absent; polynomial/divider phases and measured tone/noise output not matched to hardware | **Partial — audio critical** |
| **POKEY cartridge audio** | Multiple POKEY locations, dual POKEY where declared, four-channel divider/noise, 9/17-bit RNG, channel join and digital high-pass approximation | No calibrated analog mix/filter; exact divider/poly phase, serial, input pot and IRQ behaviors not validated; not every modern audio expansion is supported | **Partial** |
| **Cartridge boards / headers** | `.a78` metadata (legacy/v4), headerless images, linear ROM, SuperGame and selected RAM/ROM mappings, Activision/Absolute, manual fixed Bank6, selected POKEY boards | Bankset/XM/Souper/other expansions and unsupported board combinations intentionally rejected; inaccurate/missing headers cannot always be inferred | **Partial — compatibility limiting** |
| **ZIP ROM loading** | `.a78`/`.bin`/`.rom` from Store/Deflate ZIP, CRC check, filename/size/entry-count bounds, `.a78` precedence, ambiguous archive rejection | ZIP64, unusual archive features, and all possible host-platform interactions not broadly validated; ZIP support does not imply mapper/game compatibility | **Implemented for tested formats** |
| **Input and controls** | Keyboard remapping, on-disk input bindings, optional SDL2 controller backend, dual player mapping, automatic keyboard/gamepad choice | Physical controller hotplug/remap/latency testing not completed; specialist controllers, paddles and lightguns not implemented | **Partial / physical-device unverified** |
| **Linux frontend** | X11 display, File and Config menus, BIOS and Bank6 controls, native chooser via Zenity/KDialog, resize and software video presentation, optional audio | No demonstrated multi-desktop compatibility matrix, no render pacing/latency characterization, no proven fullscreen or all-aspect user preference support | **Implemented / environment-limited** |
| **Core integration / API** | Separate shared core `libCipher7800Core.so.1` with C ABI v1.9 and 41 exports, frame/audio/CPU/debug diagnostics | Core is not guaranteed thread-safe; debug read may have hardware side effects; no validated non-Linux portability build | **Implemented on tested Linux environment** |
| **Full-game compatibility** | Private prototype/raw-ZIP equivalence checks and past finite-frame diagnostics | No independent golden-frame/audio comparisons, no controller/gameplay milestone certification, and no full-game playthrough | **Unverified (0 certified)** |

### Source-backed technical notes

**SALLY execution.** `src/core/Cpu6502.cpp:1–90` defines opcode decode, instruction-level cycle counts, interrupt entry and bus read helpers. `Cpu6502C::step()` returns a whole-instruction tick count; `src/core/Emulator.cpp:84–125` accounts for it inside a scanline. Tests such as `cpu_tests`, `cpu_stack_bus_phase_tests`, `cpu_irq_pipeline_tests`, `cpu_decimal_tests`, `cpu_branch_brk_bus_tests` and `cpu_nmos_extended_tests` cover important **selected** cases, not all externally measured bus sequences. `cipher7800_official_opcode_count()` reports 151, but the count is not a hardware timing proof.

**MARIA and DMA.** `src/core/Hardware.cpp:1–255` implements line buffering, six rendering mode combinations, header/character reads, line trace, an approximate palette and a 440-MARIA-clock clamp. `src/core/Emulator.cpp:56–141` explicitly schedules CPU instructions around a raster-derived DMA estimate; its code comments document the approximation. The current end-of-zone/DLI behavior (`Hardware.cpp` DLL entry processing) and servicing of `dliPending` after DMA (`Emulator.cpp:119–125`) lack exact boundary validation. The old Robotron sparse graphics regression remains unresolved; treating this as a MARIA-only issue would be premature because CPU execution/interrupts can also influence drawing.

**RIOT, BIOS and input.** `src/core/MemoryBus.cpp` implements RAM decoding, low-page aliases, RIOT windows, slow-access accounting, and BIOS/cart overlay. `src/core/Hardware.cpp` includes RIOT timer, PA7 edges, input state and TIA sound. `src/core/Emulator.cpp:23–45` resets the system and maps controller presses to TIA/RIOT. `src/frontend/Gamepad.cpp:1–65` dynamically loads SDL2 and polls attached controllers; it does not substitute for a physical hot-plug test.

**Audio.** `src/core/Hardware.cpp:325–396` produces estimated TIA waveforms and PCM samples, while `src/core/Pokey.cpp:1–93` synthesizes cartridge POKEY with joined dividers and high-pass latches. Several synthetic tests validate deterministic differences and API behavior, **not hardware-measured pitch/noise/amplitude equivalence**.

**Cartridge and ZIP.** `src/core/Cartridge.cpp:18–66,83–231` implements file loading, A78 parsing and a defined set of cartridge boards. `src/core/RomZip.cpp:1–119` selects and decodes ZIP images in memory with strict bounds/CRC. The new `rom_zip_loading_tests` and GUI ZIP smoke test cover both library and file-picker paths.

## Known externally observable limitations

- **Robotron: 2084:** The CP18/CP19 historical reports record unusually sparse output (~282 foreground pixels at frame 1000) and an execution wait near `$912C`. That is an unresolved historical observation, **not newly reproduced with a copyrighted ROM in this cleanup pass**.
- **PAL/NTSC differences:** PAL raster and DMA ranges are modeled, but the output surface remains a 240-line viewport and the timing is approximate. A PAL cartridge with a mismatched NTSC BIOS can also produce misleading failures; no blanket PAL correctness claim is warranted.
- **Controller/BIOS assumptions:** Successful cartridge file parsing or frame stepping can happen without a correct board layout, BIOS environment or controller mapping. A title needs actual game-state evidence to be counted as working.
- **Accuracy percentage:** The previous CP19 status included subjective planning percentages (62–70% overall). They are **not** statistically meaningful hardware-accuracy scores and are intentionally replaced here with qualitative evidence grades.

## Verification matrix and limits

| Verification layer | Evidence | What it proves | What it does **not** prove |
|---|---|---|---|
| Clean C++17 build | Shared library and X11 executable linked | Toolchain and declared dependencies build | All Ubuntu versions, other OSes, hardware equivalence |
| Automated regression | 48/48 local synthetic executable tests | Covered feature contracts still behave as tested | Broad title compatibility or waveform/scanline fidelity |
| X11 GUI smoke | Synthetic Xvfb menu and input-window flow | Basic application/menu responsiveness | Physical controller and display performance |
| X11 ZIP GUI smoke | Native chooser contract with test-only synthetic ZIP | ZIP option reaches core from File menu | Real-world archives/gameplay across formats |
| ABI check | `nm -D` returns 41 `cipher7800_` exports; pure-C smoke | Existing exposed interface survives rebuild | Complete binary compatibility across compilers/OSes |
| Private ROM testing | CP19 reported two 3D Asteroids prototype variants, 6 raw/ZIP comparisons at frame 30 | ZIP format equivalence within the same emulator snapshot | A video/audio match against Atari hardware |
| End-to-end gameplay | **Not performed** | — | No titles may be advertised as fully playable |

## Prioritized correctness work for after v0.1 cleanup

| Priority | Work item | Exit criterion (required evidence) |
|---|---|---|
| **P0** | MARIA DLI/NMI delivery and SALLY HALT/RDY/DMA bus-phase synchronization | Deterministic synthetic edge-timing tests; NTSC **and** PAL regression preservation; independent trace comparison |
| **P0** | Investigate Robotron graphics and game-state wait without game-specific hacks | Reproduced trace, root cause, tests from generic hardware behavior, no PAL Galaga or other visual regressions |
| **P1** | Complete BIOS/INPTCTRL overlay, DMA/slow I/O timing and WSYNC edge cases | Bus-visible instruction/memory tests and independent BIOS boot comparison |
| **P1** | Calibrate TIA and POKEY sound against hardware or trusted reference traces | Waveform/frequency/noise/volume comparisons, sample-level repeatability and real output-device testing |
| **P1** | Expand supported cartridge boards and v4 A78 metadata | Header+board fixture tests; clearly counted supported/unsupported hardware variants |
| **P2** | Verify physical input devices, PAL display viewport, X11/XWayland performance | Reproducible Ubuntu device/hotplug tests and measured frame pacing |
| **P2** | Maintain real-game compatibility certification table | For each title: hash/version/region, BIOS, board, boot/menu/gameplay/input/audio tests, screenshots and known failures; never distribute copyrighted ROMs |

## Pre-release decision

**Appropriate label:** *Cipher7800 v0.1 — experimental emulator source preview*.  
**Not appropriate:** “full speed,” “high accuracy,” “broad compatibility,” “cycle exact,” “all commercial games playable,” or “100% passed Atari 7800 system accuracy.”

For a public GitHub release, make the limitations clear, keep ROMs/BIOS absent, and add a fresh user-facing README/license/release metadata **only when explicitly authorized**. This GitHub-ready source includes a README and CI configuration; it has not been published to a GitHub repository or tagged as a release.

## Technical references

- Atari 7800 Software Guide, preserved transcription: https://7800.8bitdev.org/index.php/7800_Software_Guide — MARIA DLL, line RAM, DMA, interrupts and timing background.
- Atari 7800 ProSystem platform register notes: https://8bitworkshop.com/docs/platforms/atari7800/index.html — MARIA, TIA and RIOT register overview.
- 7800 hardware interfacing guide: https://7800.8bitdev.org/index.php/Atari_7800_Hardware_Interfacing_Guide_For_Programmers — slow I/O clock and cartridge interaction.
- Historical CP19 evidence: retained `docs/ZIP_ROM_VALIDATION_CP19.csv` and this archive's `docs/DEVELOPMENT_HISTORY.md`; full historical checkpoints are preserved privately outside the GitHub-facing source tree.

*Evidence policy: technical references describe expected hardware operation. No assertion above should be read as a claim that Cipher7800 passes a third-party hardware conformance suite.*
