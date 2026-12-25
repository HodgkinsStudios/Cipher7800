# Cipher7800 — v0.3 release verification

[Documentation index](README.md) · [Project README](../README.md)

Experimental Linux source pre-release candidate, verified locally December 13, 2026. This document records the local preparation stage, before publication; see the [GitHub release page](https://github.com/HodgkinsStudios/Cipher7800/releases/tag/v0.3) for distribution status.

| Local release gate | Result |
|---|---|
| Clean developer build and 99 automated regression suites | PASS (99/99) |
| Core/public headers and ABI | Unchanged from v0.2; 62 public exports |
| Clean emulator-only build and default HOME data path | PASS: one executable plus shared core; config, replay, TAS and captures under requested root; dummy SDL audio execution |
| Three legacy X11 GUI tests and SDL desktop regression | PASS |
| Native GTK/XTest integration | PASS: synthetic BIOS imports, HSC attach/persistence, ROM chooser, fullscreen cycling |
| Expanded SDL XTest release smoke | PASS: keyboard menu and submenu navigation, all seven preferences tabs, P2 remapping, 900×650 navigation, settings restart, Ctrl+O, exact data-folder launch argument |
| Deterministic core framebuffer and PCM comparison | PASS: identical hashes across 180 NTSC and 180 PAL synthetic frames |
| Local performance comparison | 332.29 → 348.27 frames/s median (+4.81%); synthetic 600-frame unpaced software-rendered runs, three per version; audio disabled; not a hardware-wide benchmark |
| Frontend build warnings | Clean; vendored ymfm unused-parameter warnings remain in a diagnostic/test build |
| Compatibility register | Historical v0.2 1,674 rows and 3,348 verdicts structurally checked; no new commercial-ROM sweep |
| Release metadata, docs, relative links and third-party notices | Offline check passes |
| GitHub Actions v0.3 workflow | Prepared locally; not executed on GitHub |

The tab hit-test command range was corrected in release verification; preference and controller tab clicks no longer collide with top-level menu IDs. Keyboard navigation from a mouse-opened menu now selects the correct first/last entry. The data-folder test substitutes a logging `xdg-open` executable to confirm the exact argument; actual desktop file-manager behavior is not certified.

## Outstanding manual checks

- Physical gamepads, hot-plug, optical light gun and paddle hardware/feel; real high-DPI/multi-monitor and different desktop sessions; audible audio and real file-manager launch.
- Maintainer review of [licensing and branding](LICENSING.md); no new license is selected by this release preparation.
- Maintainer approval to push/tag/publish. The new workflow is manual-only and defaults to verification without publication; selecting `publish` explicitly runs a source-only experimental pre-release after the CI verification job passes.

Historical v0.2 release checklist and workflow are preserved for reference, not used to claim v0.3 publication. See [release notes](RELEASE_NOTES_v0.3.md) and [desktop guide](DESKTOP_USER_GUIDE.md).
