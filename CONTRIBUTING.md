# Contributing to Cipher7800

Thank you for your interest in improving Cipher7800. This is an experimental emulation project with a focus on accurate hardware behavior and reproducible fixes, rather than per-game workarounds.

## Before proposing changes

- Search existing issues and consult the [system accuracy audit](docs/SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md).
- Describe the affected hardware component, a minimal reproduction, expected real hardware behavior, and evidence for your interpretation.
- For copyrighted game testing, **do not** attach ROM or BIOS images; provide the title/version/hash and a reproducible symptom description instead.
- No public open-source license has been finalized yet. See [licensing status](docs/LICENSING.md) before submitting code that you intend to contribute for redistribution.

## Build and verify

```bash
./build.sh
```

This performs a clean full build and synthetic tests, checks the C ABI and attempts legacy X11 and SDL2 desktop smoke tests. For faster incremental work, use `make emulator`, `make test` and `make check-abi` separately.

## Architecture requirements

- Keep emulator systems in `src/core/`, without X11, desktop GUI or host-input dependencies.
- Preserve `libCipher7800Core.so.1` C ABI major 1 and existing exported functions unless a deliberate ABI change is discussed and documented.
- Preserve the SDL2 desktop, optional legacy X11 frontend and Code::Blocks workspace.
- Prefer general hardware timing/register fixes supported by new regression coverage; do not add title-specific hacks.
- Update any affected documentation and distinguish synthetic test passes from physical-hardware correctness.

## Pull request checklist

1. Explain the problem and what changed, including any compatibility tradeoffs.
2. Add or adjust a synthetic regression test when applicable.
3. Run relevant tests and report actual pass/fail/skip results; do not claim hardware accuracy without independent evidence.
4. Confirm no proprietary ROMs, BIOS, binary build outputs, private checkpoint material or credentials are included.
