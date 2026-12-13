# Cipher7800 v0.2 — GitHub Release Readiness (historical)

For the current candidate see [v0.3 release readiness](RELEASE_READINESS_v0.3.md).

**Scope:** cleaned and locally verified v0.2 source; GitHub publication is handled by the release workflow.

## Source and documentation

- [x] Restore verified source; preserve emulation core, public header, regression fixtures and desktop behavior.
- [x] Retain C++17 shared-core architecture, SDL2 desktop, X11 fallback and Code::Blocks workspace.
- [x] Update version in About, README, changelog, user guide and release documents.
- [x] Remove generated output, private checkpoint reports, historical compatibility registers and obsolete repository automation/templates; keep useful `.gitignore` rules and the v0.2 release workflow.
- [x] Retain third-party license notices and required assets. No commercial ROMs, BIOS or saved data included.

## Verification

- [x] Clean developer build with `-std=c++17 -O2 -g0 -Wall -Wextra -Wpedantic` completed locally on Debian 13 (Linux x86-64), December 6, 2026.
- [x] Emulator-only clean build (`./build_emulator.sh`) completed separately; only the application and versioned shared library were produced, with no test/diagnostic binaries.
- [x] All 99 regression executables completed successfully.
- [x] ABI audit: 62 exports, major 1; frontend resolves the shared library.
- [x] All three legacy X11 smoke tests passed.
- [x] SDL desktop smoke passed (menus, replay, rewind, capture, input settings and synthetic fixtures).
- [x] Optional native GTK/XTest integration test passed under Xvfb (1600×1000): both BIOS imports, BIOS bypass, HSC attach/load/save/exit and fullscreen cycling. An earlier local candidate could not observe the dialog under Xvfb; the current rerun passed. Real desktop validation remains separate.
- [x] Full release-specific initial ROM compatibility assessment — all 3,348 initial configurations recorded; all 1,674 per-ROM Markdown and CSV rows independently checked against the archived sweep; see the [ROM compatibility assessment](ROM_COMPATIBILITY.md).

Existing compiler warnings include misleading indentation and unused parameters in vendored code. GTK emitted nonfatal dconf warnings in the headless environment. Neither blocked the checks. No new hardware accuracy claim is made.

## Publication decisions and hardware testing still pending

- [ ] Approve project license and review branding/distribution rights; third-party notices retained.
- [ ] Verify manual operation, physical controllers, audio and native chooser on target Ubuntu systems.
- [ ] Review the new compatibility assessment and known limitations.
- [x] Maintainer approved updating main and creating the experimental v0.2 pre-release.
