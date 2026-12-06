#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
python3 - "$tmp" <<'PY'
from pathlib import Path
import sys
p=Path(sys.argv[1]); (p/'hsc.rom').write_bytes(bytes([0xea])*4096)
rom=bytearray([0xea])*32768
# Store $5A at first HSC SRAM byte, then loop forever.
rom[:8]=bytes([0xa9,0x5a,0x8d,0x00,0x10,0x4c,0x05,0x80]);rom[-4:-2]=b'\x00\x80'
h=bytearray(128);h[0]=3;h[1:10]=b'ATARI7800';h[17:49]=b'CP74 HSC GUI TEST'.ljust(32,b'\0');h[49:53]=(32768).to_bytes(4,'big');h[55:57]=b'\x01\x01';(p/'game.a78').write_bytes(h+rom)
save=p/'data/HodgkinsStudios/Cipher7800/hsc/scores.bin';save.parent.mkdir(parents=True);save.write_bytes(bytes([0x37])*2048)
PY
cat > "$tmp/zenity" <<'EOF'
#!/bin/sh
case "$*" in
 *'High Score Cartridge ROM'*) printf '%s\n' "$CP74_TMP/hsc.rom";;
 *'Select Atari 7800 ROM'*) printf '%s\n' "$CP74_TMP/game.a78";;
 *) exit 1;;
esac
EOF
chmod +x "$tmp/zenity"
export CP74_TMP="$tmp" XDG_DATA_HOME="$tmp/data" XDG_CONFIG_HOME="$tmp/config" HOME="$tmp/home" CIPHER7800_NO_AUDIO=1
export PATH="$tmp:$PATH"
xvfb-run -a sh -c './bin/Cipher7800 --legacy-x11 > "$CP74_TMP/gui.log" 2>&1 & pid=$!; trap "kill $pid 2>/dev/null || true" EXIT; ./bin/gui_hsc_smoke; wait "$pid"'
python3 - "$tmp" <<'PY'
from pathlib import Path
import sys
s=(Path(sys.argv[1])/'data/HodgkinsStudios/Cipher7800/hsc/scores.bin').read_bytes()
assert len(s)==2048 and s[0]==0x5a and s[1:]==bytes([0x37])*2047, (len(s),s[:8])
print('PASS CP74 GUI loaded previous SRAM, CPU updated it, normal exit persisted exact bytes')
PY
