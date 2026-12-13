#!/usr/bin/env bash
# Self-contained SDL desktop regression. All generated ROM, HSC, config and
# captures are temporary; no copyrighted media or personal saves are used.
set -euo pipefail
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
export XDG_DATA_HOME="$tmp/data" XDG_CONFIG_HOME="$tmp/config" HOME="$tmp/home" CIPHER7800_NO_AUDIO=1 SDL_RENDER_DRIVER=software
mkdir -p "$HOME"
python3 - "$tmp" <<'PY'
import sys,zipfile
from pathlib import Path
p=Path(sys.argv[1]); rom=bytearray([0xea])*32768
# Set background, increment RAM, sample RIOT joystick; loop.
rom[:16]=bytes([0xa9,0x46,0x85,0x20,0xee,0x00,0x18,0xad,0x80,0x02,0x8d,0x01,0x18,0x4c,0x04,0x80])
rom[-6:]=b'\x00\x80'*3
h=bytearray(128);h[0]=3;h[1:10]=b'ATARI7800';h[17:49]=b'CP111 FRONTEND TEST'.ljust(32,b'\0');h[49:53]=(32768).to_bytes(4,'big');h[55:57]=b'\x01\x01'
(p/'game.a78').write_bytes(h+rom)
with zipfile.ZipFile(p/'game.zip','w',compression=zipfile.ZIP_DEFLATED) as z:z.writestr('game.a78',h+rom)
PY
xvfb-run -a ./bin/Cipher7800 "$tmp/game.zip" --desktop-smoke
for view in game controller hardware about cheats preferences shortcuts; do
    xvfb-run -a ./bin/Cipher7800 --preview "$tmp/$view.png" --view "$view"
done
python3 - "$tmp" <<'PY'
import sys,struct
from pathlib import Path
p=Path(sys.argv[1]); root=p/'data/HodgkinsStudios/Cipher7800'
for view in ['game','controller','hardware','about','cheats','preferences','shortcuts']:
    b=(p/f'{view}.png').read_bytes(); assert b[:8]==b'\x89PNG\r\n\x1a\n' and struct.unpack('>II',b[16:24])==(1100,720),view
shots=list((root/'Screenshots').glob('*.png')); assert len(shots)==1
assert struct.unpack('>II',shots[0].read_bytes()[16:24])==(320,240)
avi=list((root/'Videos').glob('*.avi')); assert len(avi)==1
b=avi[0].read_bytes(); assert b[:4]==b'RIFF' and b[8:12]==b'AVI ' and b'idx1' in b and b'auds' in b
assert len(list((root/'SaveState').glob('*.rpl')))==1
assert (root/'TAS/self-test.tas').exists()
assert 'bind 0 4 6 ' in (root/'config/desktop.ini').read_text()
print('PASS: 7 desktop panel previews, native 320x240 PNG, indexed AVI with audio, replay slot, input movie and persisted binding')
PY
