#!/usr/bin/env bash
# Cipher7800 minimal runtime build: frontend and libCipher7800Core only.
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")"
jobs="${JOBS:-$(getconf _NPROCESSORS_ONLN 2>/dev/null || echo 2)}"
if [[ "$jobs" =~ ^[0-9]+$ ]] && ((jobs>0)); then :; else echo 'JOBS must be a positive integer' >&2; exit 2; fi
# Start clean so this mode cannot accidentally retain test/tool binaries.
make clean
make -j "$jobs" emulator
printf '%s\n' 'Emulator-only build complete:' '  bin/Cipher7800' '  lib/libCipher7800Core.so.1.0.0 (+ ABI symlinks)'
