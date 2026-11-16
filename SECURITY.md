# Security policy

## Supported versions

Cipher7800 is experimental. There is currently no published long-term support or security-update schedule. If a v0.1 GitHub release is published, its maintenance status will be indicated in release notes.

## Reporting a vulnerability

Please use GitHub's **private vulnerability reporting** feature for this repository if enabled, or contact the maintainer privately through an existing official project channel. Do not publicly disclose exploit details or sensitive user data before coordination is possible.

Useful reports include the affected commit/version, build environment, reproduction steps, impact, and any safely shareable test fixture. Do not send copyrighted ROMs, BIOS files, credentials, or other people's data.

The ZIP cartridge loader parses untrusted archive data. Treat malformed archive behavior, unsafe memory accesses, and file/path handling flaws as security-relevant. The program is not intended to run untrusted input with elevated privileges.
