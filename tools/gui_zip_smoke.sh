#!/usr/bin/env bash
# Fully self-contained GUI smoke; creates only a synthetic ROM ZIP outside source.
set -euo pipefail
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
python3 - "$tmp/demo.zip" <<'PY'
import sys, zipfile
rom=bytearray([0xea])*(128+32768)
rom[0]=3
rom[1:10]=b'ATARI7800'
rom[17:49]=b'CP19 ZIP GUI TEST'.ljust(32,b'\0')
rom[49:53]=(32768).to_bytes(4,'big')
rom[53:55]=b'\0\0'
rom[55:58]=b'\x01\x01\0'
rom[-4:-2]=b'\x00\x80'
with zipfile.ZipFile(sys.argv[1],'w',compression=zipfile.ZIP_DEFLATED) as z:
    z.writestr('docs/notes.txt','This archive is generated for testing only')
    z.writestr('games/demo.a78',rom)
PY
cat > "$tmp/zenity" <<'SH'
#!/bin/sh
case "$*" in
  *"*.zip"*) ;;
  *) echo 'ROM picker did not expose ZIP files' >&2; exit 1 ;;
esac
printf '%s\n' "$CIPHER7800_TEST_ROM"
SH
chmod +x "$tmp/zenity"
export CIPHER7800_TEST_ROM="$tmp/demo.zip"
export PATH="$tmp:$PATH"
export CIPHER7800_NO_AUDIO=1
xvfb-run -a sh -c '
  ./bin/Cipher7800 --legacy-x11 > /tmp/cipher7800_zip_gui_smoke.log 2>&1 &
  pid=$!
  ./bin/gui_zip_smoke
  code=$?
  kill "$pid" 2>/dev/null || true
  wait "$pid" 2>/dev/null || true
  exit "$code"
'
