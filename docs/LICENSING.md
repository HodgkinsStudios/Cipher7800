# Licensing status and third-party rights

**Status for the v0.3 release candidate: license decision pending.** The repository currently contains **no `LICENSE` file**, and no public permission is granted to reuse, modify, or redistribute source code solely because it can be viewed online. Unless and until the maintainer affirmatively chooses a license, assume that all rights are reserved.

The maintainer should select and approve a software license **before publishing an open-source release**. Common choices are MIT, Apache-2.0 or GPL-3.0-or-later; they carry different requirements. This document does not select a license or make a legal determination.

The supplied emulator does not include Atari commercial game ROMs or BIOS images. Users are responsible for obtaining and using their own files lawfully. Atari-related trademarks and console imagery in the project emblem are third-party-related references, not an indication of affiliation with or endorsement by Atari. The emblem is intended for Cipher7800 branding; users should review rights and trademark implications before redistribution.

Dependencies such as Xlib, minizip, zlib and SDL2 and GTK3 are separate third-party components with their own licenses and platform package requirements. The Makefile uses system packages rather than bundling those libraries.

The core vendors the [ymfm](https://github.com/aaronsgiles/ymfm) OPM source by Aaron Giles, licensed BSD-3-Clause. The original license and verified upstream Git blob hashes are in `src/core/ymfm/`. The vendor files retain their notices; Cipher7800’s own licensing decision remains pending.

The desktop adapts UI, SDL2 declarations, native chooser and host capture components from the maintainer-supplied CipherSMS project. The source MIT notice is retained in `src/frontend/desktop/LICENSE-CipherSMS.txt`; this does not change the licensing status of the remainder of Cipher7800.

The v0.3 style and optional Cairo text renderer adapt the supplied CipherNES `DesktopStyle.h`; its MIT notice is retained in `src/frontend/desktop/LICENSE-CipherNES.txt`.
