#!/usr/bin/env python3
"""Offline source-release checks; historical compatibility results are not rerun."""
from collections import Counter
import csv, re
from pathlib import Path
root=Path(__file__).resolve().parents[1]
assert (root/'VERSION').read_text().strip()=='0.3'
rows=list(csv.DictReader((root/'docs/ROM_COMPATIBILITY.csv').open(encoding='utf-8',newline='')))
assert len(rows)==len({r['rom'] for r in rows})==1674
assert all(re.fullmatch('[0-9a-f]{64}',r['sha256']) for r in rows)
assert Counter(r['bios_status'] for r in rows)=={'PASS':1341,'FAIL':69,'UNVERIFIED':261,'BAD DUMP':2,'UNSUPPORTED':1}
assert Counter(r['bypass_status'] for r in rows)=={'PASS':1457,'FAIL':1,'UNVERIFIED':213,'BAD DUMP':2,'UNSUPPORTED':1}
for f in ['README.md','CHANGELOG.md','docs/RELEASE_NOTES_v0.3.md','docs/RELEASE_READINESS_v0.3.md','docs/DESKTOP_USER_GUIDE.md','src/frontend/desktop/LICENSE-CipherNES.txt','src/frontend/desktop/LICENSE-CipherSMS.txt','src/core/ymfm/LICENSE']:
    assert (root/f).is_file(),f
# Check that Markdown links to local project documentation/assets actually exist.
for f in [root/'README.md',root/'CHANGELOG.md',*(root/'docs').glob('*.md')]:
    for target in re.findall(r'\]\(([^\s)]+)\)',f.read_text(encoding='utf-8')):
        if ':' in target or target.startswith('#'):continue
        local=target.split('#',1)[0]
        assert (f.parent/local).exists(),f'{f.name}: {target}'
print('PASS: v0.3 version, 1,674 historical ROM rows/3,348 verdicts, required docs, licenses and relative Markdown links')
