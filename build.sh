#!/usr/bin/env bash
# Cipher7800 developer build: emulator, diagnostic utilities and all regression tests.
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")"
jobs="${JOBS:-$(getconf _NPROCESSORS_ONLN 2>/dev/null || echo 2)}"
if [[ "$jobs" =~ ^[0-9]+$ ]] && ((jobs>0)); then :; else echo 'JOBS must be a positive integer' >&2; exit 2; fi
make clean
make -j "$jobs" all dev-tools bin/gui_smoke bin/gui_zip_smoke bin/gui_hsc_smoke
make -j "$jobs" test
make check-abi
if command -v xvfb-run >/dev/null 2>&1 && command -v python3 >/dev/null 2>&1; then
    make gui-smoke gui-zip-smoke gui-hsc-smoke gui-desktop-smoke
else
    echo 'GUI smoke tests SKIPPED: install xvfb and python3 to run them.'
fi
echo 'Developer build complete. Run ./bin/Cipher7800; diagnostics and tests are under bin/.'
