# Cipher7800 v0.1 — GitHub Release Readiness

**Scope:** GitHub-ready source candidate prepared locally, not published to a repository or tagged as a release.

## Source and documentation

- [x] Continue from the verified CP20 source; do not change CPU/MARIA/RIOT/TIA/POKEY hardware behavior.
- [x] Preserve C++17 separated shared core, original Linux/X11 frontend and two Code::Blocks projects.
- [x] Add a root `README.md` with the approved Cipher7800 emblem and defensible feature/accuracy claims.
- [x] Package high-resolution emblem and smaller icon variants for the application and README.
- [x] Include professional build, API, development history, changelog, security, contribution, release-note and system-accuracy documentation.
- [x] Add `.github/workflows/ci.yml` and basic issue/PR templates; CI is **configured**, not claimed to have run on GitHub.
- [x] Keep internal Drive checkpoint and handoff material out of the public repository source tree.
- [x] Retain both build scripts and all synthetic regression/GUI test sources.
- [x] Ensure ZIP contains no build outputs, commercial ROMs, BIOS, keys or private log material.

## Verification

- [x] 48/48 synthetic regressions passed in local developer build.
- [x] X11 GUI smoke and ZIP loading smoke passed locally under Xvfb.
- [x] Core C ABI v1.9 exports preserved (41 symbols).
- [x] Emulator-only build produces only the application and required library files.
- [ ] GitHub Actions workflow executed in the actual remote repository (not performed locally).

## Publication decisions and hardware testing still pending

- [ ] **Select and approve a source license.** Until then no `LICENSE` file or open-source grant is provided.
- [ ] Approve branding/trademark usage before public redistribution.
- [ ] Test real physical gamepad hot-plug, native file chooser and audio on supported Ubuntu hardware.
- [ ] Validate broader game compatibility; **0 games currently certified fully playable**.
- [ ] Publish/push the repository, choose v0.1 tag and create GitHub release (only by explicit user request).

**Release classification:** Early **experimental source preview**, not a compatibility-certified emulator or a guaranteed commercial game launcher. See the [accuracy audit](SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md).
