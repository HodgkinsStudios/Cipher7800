#!/usr/bin/env python3
"""Batch Atari 7800 cartridge diagnostics, ROMs/BIOS supplied separately.

Does not package or copy cartridge bytes. Frame progression is NOT gameplay
certification. This is a thin orchestration wrapper around rom_boot_audit.
"""
import argparse
import csv
import pathlib
import subprocess
import sys


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('directory', type=pathlib.Path, help='Directory containing private .a78 ROM files')
    p.add_argument('--bios', default='none', help='BIOS filename or none (default)')
    p.add_argument('--frames', type=int, default=300, help='1..10000; default 300')
    p.add_argument('--fixed-bank6', action='store_true', help='Explicit generic SuperGame $4000 bank6 board override')
    p.add_argument('--output', type=pathlib.Path, default=pathlib.Path('rom_sweep.csv'))
    p.add_argument('--runner', type=pathlib.Path, default=pathlib.Path('bin/rom_boot_audit'))
    a = p.parse_args()
    if not a.directory.is_dir() or not (1 <= a.frames <= 10000):
        p.error('Existing input ROM directory and frames 1..10000 required')
    exe = a.runner.absolute()
    if not exe.exists():
        p.error('Build bin/rom_boot_audit first, or pass --runner')
    files = sorted(x for x in a.directory.iterdir() if x.is_file() and x.suffix.lower() == '.a78')
    fields = ('rom', 'exit', 'frames', 'pc', 'halted', 'foreground_pixels', 'distinct_colors', 'frame_hash', 'error')
    a.output.parent.mkdir(parents=True, exist_ok=True)
    count = 0
    with a.output.open('w', newline='', encoding='utf-8') as dst:
        out = csv.DictWriter(dst, fieldnames=fields)
        out.writeheader()
        for path in files:
            cmd = [str(exe), str(path), str(a.bios), str(a.frames)]
            if a.fixed_bank6:
                cmd.append('fixed-bank6')
            try:
                result = subprocess.run(cmd, capture_output=True, text=True, timeout=90, check=False)
                readings = [line.split(',') for line in result.stdout.splitlines() if line[:1].isdigit()]
                last = readings[-1] if readings else []
                data = dict(rom=path.name, exit=result.returncode,
                            frames=last[1] if len(last) >= 11 else 0,
                            pc=last[2] if len(last) >= 11 else '',
                            halted=last[3] if len(last) >= 11 else '',
                            foreground_pixels=last[8] if len(last) >= 11 else '',
                            distinct_colors=last[9] if len(last) >= 11 else '',
                            frame_hash=last[10] if len(last) >= 11 else '',
                            error=result.stderr.strip()[-200:])
            except subprocess.TimeoutExpired:
                data = dict(rom=path.name, exit=124, frames=0, error='timeout')
            out.writerow(data)
            count += 1
    print(f'Checked {count} .a78 images; results: {a.output}; not gameplay certification.')
    return 0


if __name__ == '__main__':
    sys.exit(main())
