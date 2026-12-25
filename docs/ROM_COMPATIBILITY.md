# Cipher7800 — Game compatibility — historical v0.2

[Documentation index](README.md) · [Project README](../README.md)

**HodgkinsStudios · Atari 7800 · Experimental release**  
**Assessment:** Historical startup verification (December 6, 2026)  
**Scope:** startup/title screen or recognizable equivalent; not full gameplay certification.

This release-specific assessment uses the unchanged v0.2 core from the verified source candidate. Every recorded result comes from a new headless execution; prior review records are used only as exact SHA-256 references for freshly reproduced title/equivalent frames. No inherited classification is counted without a fresh run.

## Coverage and results

- Collection inventory: **1,674 distinct A78 files**; all original SHA-256 hashes verified.
- Primary configurations recorded: **3,348/3,348 (100.00%)**.
- ROMs exercised in both modes: **1,674/1,674**; at least one mode: **1,674/1,674**.
- Successful execution windows: 1,883 full 600-frame runs and 1,389 early stops after matching reviewed startup evidence.

| Status | Authentic regional BIOS | BIOS bypass |
| --- | ---: | ---: |
| PASS | 1,341 | 1,457 |
| FAIL | 69 | 1 |
| UNVERIFIED | 261 | 213 |
| BAD DUMP | 2 | 2 |
| UNSUPPORTED | 1 | 1 |
| ERROR | 0 | 0 |
| NOT TESTED | 0 | 0 |
| **Total inventory** | **1,674** | **1,674** |

All 1,674 inventory entries were exercised in both modes. Rates use the entire supplied collection, including bad dumps and specialized hardware. The collection is not exhaustive; additional releases, revisions and homebrew may remain untested. The v0.3 desktop update retained the v0.2 core and these historical verdicts.

| Metric | BIOS | Bypass |
| --- | ---: | ---: |
| Tested | 1,674 | 1,674 |
| Confirmed startup | 80.11% | 87.04% |
| Successful execution (full window or verified early stop) | 1,602 (95.70%) | 1,670 (99.76%) |

Across both modes, 1,340 files have confirmed startup in both, 118 in exactly one, and 216 in neither (including inconclusive outcomes). A successful execution is not itself a confirmed startup.

## Test procedure

The v0.2 C++17 core was compiled from the release source and exercised directly by an instrumented headless harness. The frontend was not involved in this assessment. Every ROM was read unmodified, and the SHA-256 covers the complete original file including its A78 header. BIOS mode uses the supplied matching 4 KiB NTSC or 16 KiB PAL firmware loaded through the core’s explicit BIOS API; bypass mode disables BIOS. Auto cartridge region is selected using the original header; unknown region defaults to NTSC. Expansion hardware uses the core’s default automatic policy; no separate HSC firmware is attached. Each execution starts with a fresh isolated data directory, idle controls and a maximum initial window of 600 emulated frames (approximately 10–12 seconds). In the first batches, captures were sampled at 120, 300 and 600 frames; later batches additionally sampled every 60 frames when reviewed references existed. An early stop is allowed only after a successful native handoff and an exact ordered match to previously reviewed SHA-256 framebuffer capture(s). Unmatched attempts run up to 600 frames. A fresh frame-hash match verifies reproduced output, not independent gameplay or pixel-perfect original-hardware accuracy. Longer startup sequences, unusual controller input and audio-only programs may require supplemental review.

| Firmware | Bytes | SHA-256 |
| --- | ---: | --- |
| NTSC (USA) | 4,096 | `7d94551defcd8e7b045a34255654d6d169a683f63062d51dee3eedabf2042db0` |
| PAL (Europe) | 16,384 | `63e1884e27c89d47e968e2c31dd268e17b415be590865739d5b366c76c123c48` |

## Status definitions

| Status | Meaning |
| --- | --- |
| PASS | Fresh native execution reproduced a previously reviewed title/menu/playfield/equivalent capture exactly, or was independently visually confirmed. |
| FAIL | Observable startup failure, such as CPU halt or unhandled cartridge rejection; not necessarily an emulator defect. Authentic BIOS rejection and 2600 fallback remain distinct from native failures in the notes. |
| UNVERIFIED | Execution occurred but the required startup evidence is inconclusive, e.g. blank output, incomplete introduction, ambiguous graphics or no sustained native entry. |
| BAD DUMP | A fresh rejection of an image with independently established missing cartridge data. |
| UNSUPPORTED | A fresh rejection of a known specialized hardware configuration not implemented. |
| ERROR | Test-harness or host error; repeat required. |
| NOT TESTED | No fresh result yet; excluded from the tested denominator. |

## Per-ROM results

The tables below list all 1,674 tested ROM files, with one row per original file and separate BIOS and bypass verdicts. The [complete CSV inventory](ROM_COMPATIBILITY.csv) also includes actual completed frame counts and verdict notes. Match by SHA-256 rather than relying on filenames. A PASS does not certify graphics, audio, input devices or complete gameplay.

| ROM file (archive-relative) | SHA-256 | Region | BIOS | Bypass |
| --- | --- | --- | --- | --- |
| Atari 7800/0-9/2015-05-25-graze.bas.a78 | `ae6195c88d767c87f65ce2f0cead15f9062d3e121635431de803d2c7fe71255b` | NTSC | PASS | PASS |
| Atari 7800/0-9/2015-08-14-graze.bas.a78 | `6cb0d73bd38fd84c11a2411c6dbbeeb1e5f48adfb04eec6c5cadad6c9c6ba8e0` | NTSC | PASS | PASS |
| Atari 7800/0-9/2015-09-04-graze.bas.a78 | `6ebe80ce61e9bf1be7a755c660dca662b1e9265aca4e35af842251d9bfd36b7d` | NTSC | PASS | PASS |
| Atari 7800/0-9/2015-09-25-2-rpgtiledemo.bas.a78 | `7cae8ecb25a5878313f9980e08905f98af97e33358cf308d9cfaa53ce564651f` | NTSC | PASS | PASS |
| Atari 7800/0-9/2015-09-25-rpgtiledemo.bas.a78 | `221698dc3dee2b7dcf414cf5999fed819eea93d6b81144e538103a6e0edb3ae6` | NTSC | PASS | PASS |
| Atari 7800/0-9/2015-11-20-graze-nov20-test.bas.a78 | `0c61d6f6c269be62506249d52d56172fc0d909a5482c07664f6daf22a30701f2` | NTSC | PASS | PASS |
| Atari 7800/0-9/2016-01-29-graze.bas.a78 | `fd373dc6399d64971af72254d556a6345a0d52beafee3541eb5e30860c221ea4` | NTSC | PASS | PASS |
| Atari 7800/0-9/2016-03-20-graze.bas.a78 | `c655757b8a8aa5c7a1cd8437ac47f8ca1f7ffcbf3a5593f9cb63bc7fb36aded8` | NTSC | PASS | PASS |
| Atari 7800/0-9/2016-06-09-graze.bas.a78 | `730a1d0a2ceb7f02a39b0976b882993fa0fac963f165f33da91a2d8c531f34eb` | NTSC | PASS | PASS |
| Atari 7800/0-9/2016-07-30-graze.bas.a78 | `dd6c20cbed5ad76ef9d0e65e87b51fa4e5eb258b81951c26ecbc148ffdfa3110` | NTSC | PASS | PASS |
| Atari 7800/0-9/2017-09-02-graze.bas.a78 | `b3488b7ab1ddd30a78e99239de31ae1a1e1ac500f01583ead0bd280b779a9967` | NTSC | PASS | PASS |
| Atari 7800/0-9/320btest by Schmutzpuppe (PD).a78 | `ec760a7062b7ff8a9bc25adb1432b6041d99aebac485182c1f5cf3dc3797fc60` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/0-9/3D Asteroids (1987) (Atari) (Prototype).a78 | `53e6395bc900a6ccf56d93f9b41d8993efd3875fa01212dd7a9397b8745fdebe` | NTSC | FAIL | PASS |
| Atari 7800/0-9/3D Asteroids (1987) (Atari) (Prototype-NTSC).a78 | `c5070bc9c630bc9f41a01660da3b4676845ccf71bb03048afae5494b35dda0ac` | NTSC | PASS | PASS |
| Atari 7800/0-9/3D Maze Game (20170318).a78 | `cb8031a7f698d3c744ac6fc1c1fe2f39a556ba6903995a785d05d7c72469fd10` | NTSC | PASS | PASS |
| Atari 7800/0-9/3D maze wip1.a78 | `fa61f5495bf5126cd3e664402f3621239e856a8e8ef141ac2356a283d6bf8492` | NTSC | PASS | PASS |
| Atari 7800/0-9/3D maze wip2.a78 | `faeda0ee07afd70867c4770c18b187afc02aed0bd04ee782b64333032bee87b4` | NTSC | PASS | UNVERIFIED |
| Atari 7800/0-9/3D maze wip3.a78 | `e61a6f9525936aad186c7dd98a3531f7773a37cdc3091c38d8252fd738e30a8f` | NTSC | PASS | PASS |
| Atari 7800/0-9/3D maze wip4.a78 | `98dad91119914d237dc2a0dd0e75501c647a5e3dd398d5e391af64d431adf02a` | NTSC | PASS | PASS |
| Atari 7800/0-9/7800 Birthday by Mark Ball (V1.13).a78 | `538421c328dda172df9f610f7e8f70d0443ab602897279c1efd858b60eadd49e` | NTSC | PASS | PASS |
| Atari 7800/0-9/7800 Birthday by Mark Ball (V1.14).a78 | `3703221e767662526cd4818a8da6d6700ed4554bc844f6fb1310f0629bec5ba8` | NTSC | PASS | PASS |
| Atari 7800/0-9/7800 Birthday by Mark Ball (V1.15).a78 | `6b0aee64f7a71675d834d978de1b079aaf87e17103408160fc6a519c561e7d5d` | NTSC | PASS | PASS |
| Atari 7800/0-9/7800 Controller Based Select and Reset (and a joystick test) (sticktest.bas) (2014.12.17 07.34).a78 | `4eb2dc2f52a60d1c0f2bb3711388ca175c93e5011ad3d703f2092caf17bf8fd9` | NTSC | PASS | PASS |
| Atari 7800/0-9/7800 DEV OS BIOS (PD).a78 | `b8dfa071db5bdf988274f447d5b53191df9b1d69873521d9282f2ac925ca94f7` | NTSC | UNVERIFIED | PASS |
| Atari 7800/0-9/7800 Kern Demo by Christopher Tumber (2004).a78 | `ab404aab4575243d82957b9cf30e3aa632af588bebc9c461d0eea6cba4c354a3` | PAL | UNVERIFIED | UNVERIFIED |
| Atari 7800/0-9/7800 Sprite Sample by Dan Boris (PD).a78 | `efb469999abb5c079a15329e020384c19d9ccf63f1ec5ad00ad0cb8fe75fa957` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/0-9/7800 Test (NTSC) (20140406).a78 | `2483f3618d08dbc76dfc2ac220a68d57cdc7618bd5135a22dd9ae08a2643bce6` | NTSC | PASS | PASS |
| Atari 7800/0-9/7800 Test (PAL) (20140406).a78 | `dd4b997d816669f97aa94d84f1a45e69b902444426a700799f47ce434cef14c0` | PAL | PASS | PASS |
| Atari 7800/0-9/7800 Utility Cart (20161210).a78 | `e900f5152445505862d068ab2fcea5844149fb53db5038ebb80fdd03c8c2eec9` | NTSC | PASS | PASS |
| Atari 7800/0-9/7800Basic Horizontal Scrolling (2015-03-07-scroll) (2015.03.07 18.44) (scroll.bas).a78 | `33ee5943dd2ea8bac9db06d3d8e1245e0e2821dec790a712050a27122ae43193` | NTSC | PASS | PASS |
| Atari 7800/0-9/7800Basic Horizontal Scrolling (2015-03-12-scroll) (2015.03.12 03.40) (scroll.bas).a78 | `40abab27a73a58dd68b7389e9de1dc355303b45e03282ff8ffbbda30d187e507` | NTSC | PASS | PASS |
| Atari 7800/0-9/7800Basic Horizontal Scrolling (scroll) (2015.03.07 12.58) (scroll.bas).a78 | `108000ec0e77a3d24464077b6eb8b08d461b4c635c2390bbd22554c8007f19cc` | NTSC | PASS | PASS |
| Atari 7800/0-9/7800Basic Horizontal Scrolling (scroll.bas) (2015.03.07 12.58).a78 | `5fd7aff488a7ad11c2a602ad72f58edbba4adcfa7ebc174549409ff53179ad41` | NTSC | PASS | PASS |
| Atari 7800/0-9/7800demo.a78 | `32ca3221da1b9940ed4feaa23cf763cc9acbf5bae6052b4fc3ff6b137c7b7ae8` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/0-9/7800demo_NO_DLI.a78 | `2e1f2d2d256a7b9c597d87658f6044b9a1d5d119b4c37a19a661836fd0757959` | NTSC | UNVERIFIED | PASS |
| Atari 7800/0-9/7800test.bas.ntsc.a78 | `7d790b52608f129bcf32688cafb91bdc8b6016b981b3113f24406d3192d159f4` | NTSC | PASS | PASS |
| Atari 7800/0-9/7800test.bas.pal.a78 | `168d07bddb74ded7538dfa49b28db76a0caaf62050d6dbdfeb440e940c0d0f10` | NTSC | PASS | PASS |
| Atari 7800/0-9/7800utilitycart.32k.a78 | `f1e5bd1a1957fcf333db76a70dd4c99343fd53e31fa92c89f882118432f5e4a9` | NTSC | PASS | PASS |
| Atari 7800/0-9/78scroll (PD).a78 | `2c394bfb8c26b4f45ab4760788c884bbead3cc6df2c3dd9bc09b91db2fd588c4` | PAL | UNVERIFIED | UNVERIFIED |
| Atari 7800/A/A Warm Welcome (POKEY Music Demo) (20130612).a78 | `ca92c57b5e9599a1631ec0ec2fa584eb943f10f793ab8df00d44a33867546b69` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/A/a78-robbo.a78 | `ac4168da4b9315c670b158891ca9bf74fe30df7d2c4b629bb36409af6962ab9c` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/A/Ace of Aces (1988) (Atari) (PAL).a78 | `efb907a605891ac04cc5de9deda4dd578c34f145132506f2a44984e769ce2dd7` | PAL | PASS | PASS |
| Atari 7800/A/Ace of Aces (1988) (Atari).a78 | `35602970be2390d55f55db674f39acdfccca7068dbf6a8cf774e989a66df3b2e` | NTSC | PASS | PASS |
| Atari 7800/A/Ace of Aces (PAL) (Atari) (1988).a78 | `c224a1b516308800e5469e7ed39fcb0c3fd31bf42fb0398616c33b4a1735bc55` | PAL | PASS | PASS |
| Atari 7800/A/Adapter by RSS Bot (V20111004) (PD).a78 | `e4661c939343974646a7ae9067f8a2be7873bd4ba76ab275e9c625d363e15023` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/A/Adapter by RSS Bot (V20111008) (PD).a78 | `08b0222e119890b9e4b88e555f9376d2dd887b800a226f6eceacceab3207fdb0` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/A/Adapter by RSS Bot (V20111009) (PD).a78 | `cc16a2238bf9c3519f62018ef477c59a154abd3b8cb3cf0e0a0782566e760694` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/A/Adventure Demo (Map).a78 | `5425607d43cea5154d9c84516325944034ae362c5167d931a1dd4e166c1298ea` | NTSC | PASS | PASS |
| Atari 7800/A/Adventure Map Demo (20141230).a78 | `d5e695066b77f6cf7e53762993ed06042b62b366b9fcbe4e4e0aff7493d9a1c2` | NTSC | PASS | PASS |
| Atari 7800/A/Adventurer (Sample) (20140301).a78 | `7c47a715f77fea31d91c7676e93eb52e081b17413b0d51a18c2d2b74014d05f8` | NTSC | PASS | PASS |
| Atari 7800/A/Adventurer Scroll Demo (20150307).a78 | `0fb732971b8e5c160dec03e2ea8b97298e57f2f9e148cec2e4bb3b924b7f5bd3` | NTSC | PASS | PASS |
| Atari 7800/A/Adventurer Scroll Demo (v2) (20150312).a78 | `24c1907ba4159a96a3317b1acd6ccdbe25e1eea2fc3e8d8306e0e7811180b916` | NTSC | PASS | PASS |
| Atari 7800/A/Aim (Demo) (20150731).a78 | `5267877d8842706877f6ffe770dad55023b75630b6392549a3a09542807b4f5c` | NTSC | PASS | PASS |
| Atari 7800/A/Aim Demo Source (V20150731) (PD).a78 | `d0acb1fa111d65e58074283e0207f57e8249e8c0ad7ca3a675190e698a93df98` | NTSC | PASS | PASS |
| Atari 7800/A/Alien Brigade (1990) (Atari) (PAL) [f1] (CC2).a78 | `e87722529212657cc97dc515ac7eeef8cc6699b8801e067aec65a83096a7c0f3` | PAL | UNVERIFIED | UNVERIFIED |
| Atari 7800/A/Alien Brigade (1990) (Atari) (PAL).a78 | `80ea563038904c88c11094f77de044d2f7d08d2900dc92cd70cedc5e5bb718dd` | PAL | PASS | PASS |
| Atari 7800/A/Alien Brigade (1990) (Atari) [!].a78 | `07d4a067ee558468660715dbf735ab8d1a2d58c0f81f44eb40917a97f514cc9d` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/A/Alien Brigade (1990) (Atari) [f1] (CC2).a78 | `39918f564f9ba7608bfc534517df2fe498a9dfd2ca83458f0c071e8352540187` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/A/Alien Brigade (NTSC) (Joystick) (Atari) (1990).a78 | `eaef004486c329248c8e7251ce33221c8e3fa5d12c89492139b4599d9628c541` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/A/Alien Brigade (NTSC) (Lightgun) (Atari) (1990).a78 | `e7b2bd697b4bc491603c67585ade5b342573e9b0faba0e2ed72a14c572e643d9` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/A/Alien Brigade (PAL) (Joystick) (Atari) (1990).a78 | `45540a4ebc2b14620f7f0f0531c20f8d693e9a4540c9c256e0dedabbb36bf91b` | PAL | PASS | PASS |
| Atari 7800/A/Alien Brigade (PAL) (Lightgun) (Atari) (1990).a78 | `98c2518bc99e31fe35a9da810a50a4d023b1e5997af5b0298d17bd801ce92a5d` | PAL | PASS | PASS |
| Atari 7800/A/Allura (Picture Demo) (20170126).a78 | `f882eb3f10925f14e7a2eea4c5fd3595d01810c2bb38915d9d4749632711848b` | NTSC | PASS | PASS |
| Atari 7800/A/Alpha Race (20150920).a78 | `524fddda2415fec4b4c3528d463e2373c34dbb256df9b6fdcb3a5254f11359c1` | NTSC | PASS | PASS |
| Atari 7800/A/Alpha Race for Atari 7800 (V20150911) (PD).a78 | `65643f1a07ba217f99f8c6563eb1fb22defcf1888945b4f4d26ae8726798757e` | NTSC | PASS | PASS |
| Atari 7800/A/Alpha Race for Atari 7800 (V20150920) (PD).a78 | `851ea63ce1fa7baa51590eefa6430c0394d9c86cab4445f5aa2d9a39e2f5a517` | NTSC | PASS | PASS |
| Atari 7800/A/Animation (V20091113) (PD).a78 | `f1d9342fbebb9e7025a3067c3d66da73e7f9d1fe7240612167974451f46004be` | PAL | UNVERIFIED | UNVERIFIED |
| Atari 7800/A/animation problem (slots) (2014.12.21 02.24) (slots.bas).a78 | `0e4ab44f8533ddcb42901785f41e19f0178b4be925a95e5f0d08a9838c6b83ef` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/A/animation problem (slots.bas) (2014.12.21 11.21).a78 | `648f563819cbc3a50a3ce194b810eccc9878d527a3c050ebd904c428c9c9648d` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/A/Apple Snaffle by Mark Ball (V1.21_2009100907).a78 | `3548580684e9c739a856198c5f591e664418c335ac78d9fcd3a99b1300674a15` | NTSC | PASS | PASS |
| Atari 7800/A/Apple Snaffle by Mark Ball (V1.23_2009160907).a78 | `c5f41640c2b7b8b48a0847161270258f5b4dd1275033cecfbba154ddc27fcc23` | NTSC | PASS | PASS |
| Atari 7800/A/Apple Snaffle by Mark Ball (V1.24_2009180907).a78 | `a15caa87f51336762e8be11a4ee83f54a6a59f92bfae07a058b38f321dbc1b99` | NTSC | PASS | PASS |
| Atari 7800/A/Apple Snaffle by Mark Ball (V1.25_2009180907).a78 | `96d68a790b972e70d0a19b1095ca97838978a52279c02df87009c1a3cb219534` | NTSC | PASS | PASS |
| Atari 7800/A/Apple Snaffle by Mark Ball (V1.26_2009200907).a78 | `74476835b7e397ff2c38ce1f90d17cc4026e7c678a32bd31fc076b5cd4194e9e` | NTSC | PASS | PASS |
| Atari 7800/A/Apple Snaffle by Mark Ball (V1.27_20090723).a78 | `5010175baa44ccb231f4a4bc17a31c677ca4a21b0c70e63ea9ebf809044b159f` | NTSC | PASS | PASS |
| Atari 7800/A/Apple Snaffle by Mark Ball (V1.30_20090723).a78 | `28bf0492e4b84dc1a2332ae1b06d9f11466b6de8c8047f67295f7e7ee8e1ffa0` | NTSC | PASS | PASS |
| Atari 7800/A/ardemo.bas(1).a78 | `0c7413c064e65499ee852e98b755b22d36f66dc00a8027ada9de93cc9da2830a` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/A/ardemo.bas.a78 | `bf4a5cc3e11dc9db59fe39603093de04d3e0c31649b48006970adb576558154c` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/A/Arkanoid (20110911).a78 | `41bdeac3e69b3d14147dfb0a0aef8d55c00db608dc56522e4fa22290d715367e` | NTSC | PASS | PASS |
| Atari 7800/A/Arkanoid by John K. Harvey (V20091201).a78 | `399913ab77e58d6534284235defe86f13c6b49200ff69a827123aec3bab0c1ac` | PAL | PASS | PASS |
| Atari 7800/A/Arkanoid by John K. Harvey (V20091203).a78 | `fcaa240dbb5aac61c2a2dfbffe322c15acb435f2f54644d0986ae546c49ad4f7` | PAL | PASS | PASS |
| Atari 7800/A/Arkanoid by John K. Harvey (V20091204).a78 | `5d4667f281b9643ded268de4dbb8508e34dea3339bf61295fcdf07fb9379a166` | PAL | PASS | PASS |
| Atari 7800/A/Arkanoid by John K. Harvey (V20091205_fun).a78 | `355b976d5dc3ea295f0e464f8f2092d50f7daf7709be8b289c320461fd829ee7` | PAL | PASS | PASS |
| Atari 7800/A/Arkanoid by John K. Harvey (V20091205_test).a78 | `952857f8b95d6e2cb0444db98a301b48981480811226ea5baabff95469a7d507` | PAL | PASS | PASS |
| Atari 7800/A/Arkanoid by John K. Harvey (V20091206).a78 | `2bc66678bea2af0148074af8d93d41e34da63164daaf04c893d7e862dea1e394` | PAL | PASS | PASS |
| Atari 7800/A/Arkanoid by John K. Harvey (V20091207).a78 | `88f5a4afc19216a96115f6a2bde589dc58e50ff11041df25ae27c87843939f8b` | PAL | PASS | PASS |
| Atari 7800/A/Arkanoid by John K. Harvey (V20091207b).a78 | `915390e3ad65e71547d10776ca604e6191d1eca91e66e3843eb8af9db583a0f0` | PAL | PASS | PASS |
| Atari 7800/A/Arkanoid by John K. Harvey (V20091208).a78 | `90c4247b6118d2409e6968848dfbef31aab9b9ed8adeef256f7cb7469860c08d` | PAL | PASS | PASS |
| Atari 7800/A/Arkanoid by John K. Harvey (V20091210).a78 | `a009182950ea42a06d39bf227e4a359c1b8f664c58851196015d7fba9c33cc9a` | PAL | PASS | PASS |
| Atari 7800/A/Arkanoid by John K. Harvey (V20091211).a78 | `fc64351736adba1e05a0f5f07b1c7499463626d6f9dd055d6704a3441a4e9e4d` | PAL | PASS | PASS |
| Atari 7800/A/Arkanoid by John K. Harvey (V20091215).a78 | `124076788fd90027af4535895b78865e2dd14dabef52e4f6c904a55eff0548a4` | PAL | UNVERIFIED | UNVERIFIED |
| Atari 7800/A/Arkanoid by John K. Harvey (V20091216).a78 | `bc6fbfeda4899f8e8dd220e78d9a53264384c6ae7a71ba2b7c8f4d181f5e4b5e` | PAL | UNVERIFIED | UNVERIFIED |
| Atari 7800/A/Arkanoid by John K. Harvey (V20100101).a78 | `9f67f1cb67590d6f2316dd6a6277465d186449825a69cce900952b7e8ad38619` | PAL | UNVERIFIED | UNVERIFIED |
| Atari 7800/A/Arkanoid by John K. Harvey (V20110826).a78 | `ef523af738e5798bf27050b61ead90865dd3891139306c2039c1d4e12d2f1c70` | PAL | UNVERIFIED | UNVERIFIED |
| Atari 7800/A/Arkanoid by John K. Harvey (V20110911).a78 | `570da22b8057cf384b0e6d65757b4b89afb43e36d2aacaebad9e6c4d6e4758b2` | NTSC | PASS | PASS |
| Atari 7800/A/Armor Attack II (20130416).a78 | `bd8c87ddb22a4b224d77f01bfec227c509aefc87d049b9f4410d5b53205f162c` | NTSC | PASS | PASS |
| Atari 7800/A/Armor Attack II by Blue Azure (V20130407_NTSC) (Armor Attack II Hack) [t1] (99 Lives).a78 | `6d8bcb6a566c17741231addc7754f730c4c261d8254e8457beb2f24776890e3a` | NTSC | UNVERIFIED | PASS |
| Atari 7800/A/Armor Attack II by Bob DeCrescenzo (V20130402_NTSC).a78 | `ef2d96f80a5d75dfac835332c87b52befe3615afb5aae9e2b6bfa94c467e4fbd` | NTSC | PASS | PASS |
| Atari 7800/A/Armor Attack II by Bob DeCrescenzo (V20130402_PAL).a78 | `dd2267f47709befc4f10d650c9be80a6086a7f61c96e96b21a433658d584d856` | PAL | PASS | PASS |
| Atari 7800/A/Armor Attack II by Bob DeCrescenzo (V20130403).a78 | `a7aca5932b96fc5758599c86fa4dc3dd94b6161a7f30936053d747b9aaf6f4f3` | NTSC | PASS | PASS |
| Atari 7800/A/Armor Attack II by Bob DeCrescenzo (V20130404).a78 | `9fe4af6a8ace504c8e456a0876625e38f4088c45504bea700c3722458a52604d` | NTSC | PASS | PASS |
| Atari 7800/A/Armor Attack II by Bob DeCrescenzo (V20130404_RC1).a78 | `1452d7888e1dd997de18f4aa6188eeef090ead4a3b6a61f66ae59cc21197f70f` | NTSC | PASS | PASS |
| Atari 7800/A/Armor Attack II by Bob DeCrescenzo (V20130405).a78 | `c673689962eb3879dcf656c7f6334113da7485f41c152192595c32895c7362dc` | NTSC | PASS | PASS |
| Atari 7800/A/Armor Attack II by Bob DeCrescenzo (V20130405_RC2).a78 | `92c13817794f1c44a04c65a50b9dc87f65b845c1e9044119b1affe6aff569899` | NTSC | PASS | PASS |
| Atari 7800/A/Armor Attack II by Bob DeCrescenzo (V20130406_newer)007.a78 | `39fa85629846dbe0d2fd97f506421ef73fbd2732b4e497749f0d37deb6dc38ff` | NTSC | PASS | PASS |
| Atari 7800/A/Armor Attack II by Bob DeCrescenzo (V20130406_RC3).a78 | `c532d453b8df6a9343084b0b308a790e384f7e11c5515d4c9edb11341dd1f5d8` | NTSC | PASS | PASS |
| Atari 7800/A/Armor Attack II by Bob DeCrescenzo (V20130407_RC4).a78 | `4993bf12f2bd1e3bf0bf9df7a9ce1de8472d2215c10c345a513262898e6b7667` | NTSC | PASS | PASS |
| Atari 7800/A/Armor Attack II by Bob DeCrescenzo (V20130408).a78 | `ccdd70e83d297f28614700eff10a23b91ba71e4f0856229bab13a1176389f8d9` | NTSC | PASS | PASS |
| Atari 7800/A/Armor Attack II by Bob DeCrescenzo (V20130410_RC5).a78 | `74cc512f82237605414e25cfb5573303f6420f3861ab71ccfaadcbf8811bbb71` | NTSC | PASS | PASS |
| Atari 7800/A/Armor Attack II by Bob DeCrescenzo (V20130411_RC6).a78 | `781ad7368f8837c0ec3756dac56004ceabfe285fbbb8fa9a6d33599a17f217fb` | NTSC | PASS | PASS |
| Atari 7800/A/Armor Attack II by Bob DeCrescenzo (V20130412_RC7).a78 | `6567a23399a2a9b281c00e6a20005bf34f93abfaf9e46bcd096a0ecb69acd3e7` | NTSC | PASS | PASS |
| Atari 7800/A/Armor Attack II by Bob DeCrescenzo (V20130412_RC7_Fixed).a78 | `0ae068860d0f22d93f27f628ff70d0332610d2478beed08fa30b456fd29c549b` | NTSC | PASS | PASS |
| Atari 7800/A/Armor Attack II by Bob DeCrescenzo (V20130413_Final).a78 | `c31016262a6b92e65935b8289197a57f81f793b524b34d28adf42e108c8a1d9f` | NTSC | PASS | PASS |
| Atari 7800/A/Armor Attack II by Bob DeCrescenzo (V20130416_Final).a78 | `635c262f93f4ea9c5887c290ac5f941ab0752513fe11fd3c67c493867a071d34` | NTSC | PASS | PASS |
| Atari 7800/A/Asterix (Hack) (20110401).a78 | `673ebca707896a62fb39a9a13ccffc7dddd925aace7850732facc20280b3e5cd` | NTSC | PASS | PASS |
| Atari 7800/A/Asterix Quest (Hack) (20161224).a78 | `321fb69baddb3d6f87543f99d5f3c40fe0c20224217546639a961dccf5d84191` | NTSC | FAIL | PASS |
| Atari 7800/A/Asterix_test48rc04031.a78 | `134f708392e88c8cd01c3a45f94fd42b9d93983a0957a5c8a38e62aa1363820d` | NTSC | FAIL | PASS |
| Atari 7800/A/Asteroids (1987) (Atari) (Prototype).a78 | `02f2fa41c1ebf9eb80c8e63e93d09d893910698b00ce5ad5093c76cb2dab87c3` | NTSC | PASS | PASS |
| Atari 7800/A/Asteroids (1987) (Atari).a78 | `ec6ef6179644041a9fb77fc6b7c917387219fc388dd5a0fbf8236677f279402e` | NTSC | PASS | PASS |
| Atari 7800/A/Asteroids (NTSC) (Atari) (1987).a78 | `827cbf764985d0f43e0d1a08bd713617fc0d2af19600e28c56d4bfbdf46038cd` | NTSC | PASS | PASS |
| Atari 7800/A/Asteroids - VE (Vector Edition) by Bob DeCrescenzo (V20050723) (PD).a78 | `161b662911810d99e63ae6eb51ac908132a1d8f694e21eb47e48f53b2eceb6e3` | NTSC | PASS | PASS |
| Atari 7800/A/Asteroids - VE (Vector Edition) by Bob DeCrescenzo (V20050724) (PD).a78 | `f209e1bc8ba5cc5551c2e1258cabaaa2584885f4b3a563bff2ce01c33c1b3ac3` | NTSC | PASS | PASS |
| Atari 7800/A/Asteroids 3D 16K (2013).a78 | `3334195822f044d21f09dc0759678622b7de50ebd10d9384691250e8017bab73` | NTSC | PASS | PASS |
| Atari 7800/A/Asteroids Deluxe (NTSC) (20071014).a78 | `3a2672593a055aa199f99679749bcd4cd516bfbf965cc02877d4deef5fb579fd` | NTSC | PASS | PASS |
| Atari 7800/A/Asteroids Deluxe (PAL) (20071014).a78 | `cdc9c883744fce556ba5bedea64abf93208565a1dfe003218e3f47bb98bf3309` | PAL | PASS | PASS |
| Atari 7800/A/Asteroids Deluxe by Bob DeCrescenzo (V20070627).a78 | `756f5839c22fbe60c51c241fa1b2e018e242ab66c17a04f1b951023eba139ab9` | NTSC | PASS | PASS |
| Atari 7800/A/Asteroids Deluxe by Bob DeCrescenzo (V20070629).a78 | `46b1088a874fa1cfeb2f7403454914dd3ec2f4c6e18ca55936e325c1c70e625d` | NTSC | PASS | PASS |
| Atari 7800/A/Asteroids Deluxe by Bob DeCrescenzo (V20070701).a78 | `4edcb623427139bc18b718753b295b40e913d3c7d5a4ce59656ec37bc943c304` | NTSC | PASS | PASS |
| Atari 7800/A/Asteroids Deluxe by Bob DeCrescenzo (V20070705).a78 | `0adf1d2f6f69f84eb393e7fa884c7ef2b23114652055a08789e97a6ac2143fa4` | NTSC | PASS | PASS |
| Atari 7800/A/Asteroids Deluxe by Bob DeCrescenzo (V20070707).a78 | `afdc3b20a39ed7906c40bd201676c2105e635c3390787bba3e282a9b72e8684a` | NTSC | PASS | PASS |
| Atari 7800/A/Asteroids Deluxe by Bob DeCrescenzo (V20070828).a78 | `a69e28edeab0c0c39f368743cb3634fe5b6332327233d1caccda85b39fe3816d` | NTSC | PASS | PASS |
| Atari 7800/A/Asteroids Deluxe by Bob DeCrescenzo (V20070828older).a78 | `5473824694ad605d4c1c42eaf0e7d7f99abff65dc4c480b5f4caf520a27e56f5` | NTSC | PASS | PASS |
| Atari 7800/A/Asteroids Deluxe by Bob DeCrescenzo (V20070913).a78 | `2565a21f7fcc15d0a8204105d84b3e0fa16c41120e75244e7d25bd68371df4bc` | NTSC | PASS | PASS |
| Atari 7800/A/Asteroids Deluxe by Bob DeCrescenzo (V2007xxxx) [a1].a78 | `f4dc17d9dfda79d5479e065ba69f3ba13814b42fddb6d90323cc83ac610c193f` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/A/Asteroids Deluxe by Bob DeCrescenzo (V2007xxxx) [a2].a78 | `f87d8aa596de4ed5ab45a1b56f2ca5dab1f9dbd086560ea1b2c5af0193c7ad59` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/A/Asteroids Deluxe by Bob DeCrescenzo (V2007xxxx).a78 | `1724679020f9833f34bf2b54e83d62655a33b20a80812d7ebae14bad328f2b1c` | NTSC | PASS | PASS |
| Atari 7800/A/Asteroids Deluxe by Bob DeCrescenzo (V2007xxxxNTSC).a78 | `c7c3526e772f1b914a8250459b6ae0bc08e762588ac9c0148bf13cf491403136` | NTSC | PASS | PASS |
| Atari 7800/A/Asteroids Deluxe by Bob DeCrescenzo (V2007xxxxPAL).a78 | `9f5d6997f4abc21c9032f667afa2d0d5de78247439dd216427347e4a3474a5e5` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/A/Asteroids Deluxe by Bob DeCrescenzo (V_RC2).a78 | `5c7b1d06b7fb9a0e9452a3789f1139692e89fc3f1cfe6f30750a92e064cf9e86` | NTSC | PASS | PASS |
| Atari 7800/A/Asteroids Deluxe by Bob DeCrescenzo (VUnknown).a78 | `47349e4b0fcfc520fe0014ba080ae10340c765b1c1f89918cde18f23fb111356` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/A/Asteroids, 3D (NTSC) (Hack) (20131104).a78 | `7cfe7eef0130a6eadec060646cc75c0a6c84e11f548de1c42f0d09fa1630195e` | NTSC | PASS | PASS |
| Atari 7800/A/Astro Blaster (20140201).a78 | `d3fea135633750053911baa18b1c99b0d4369b98623b69882c42fe93b71dd4bd` | NTSC | PASS | PASS |
| Atari 7800/A/Astro Blaster RC6 (2014-01-18).a78 | `8d8dc6ab1c26d66132dd6213d416b05edf51600db741369dae88e44acdcfb23e` | NTSC | PASS | PASS |
| Atari 7800/A/Astro Blaster RC7 (2014-01-19).a78 | `db41b2ab46cdd36b330774057bd520aea1cb3b5a64e7a3dcec6de7dfe870f708` | NTSC | PASS | PASS |
| Atari 7800/A/Astro Blaster RC8 (2014-01-23).a78 | `69d6aaf3992cfe62f7f6e17454e0d56888b3db23966964b9fb64c37b7840149f` | NTSC | PASS | PASS |
| Atari 7800/A/Astro Blaster RC9 (2014-02-02).a78 | `30f4b1f931666dad9c61fe634e36b60b1a8ec09fe440a393e9f4f33a6aaee10b` | NTSC | PASS | PASS |
| Atari 7800/A/Astro Fighter (20150726).a78 | `6c1bacdb1e9321263836df645c039d742c3197df1bb7aa12a2604d174a6695fd` | NTSC | PASS | PASS |
| Atari 7800/A/Astro Fighter (AstroFighter) (2015.07.26 07.58).a78 | `75dd949cbb710f2562e18421eaca0faaf57098f49749f1b0e29dfbb782cc124b` | NTSC | PASS | PASS |
| Atari 7800/A/Asuka Sky (Picture Demo) (20170126).a78 | `9b98eb16ca5240b0c206cb7f6dac72321bda8f15cc1d37071975aaab8d1ffe5d` | NTSC | PASS | PASS |
| Atari 7800/A/Asuka Surf (Picture Demo) (20170126).a78 | `ee679448fe215f9c879aa24a18a188ec59e7227745b883952f0e51bd73ebbeca` | NTSC | PASS | PASS |
| Atari 7800/A/Atarexp by The Usotsuki (PD).a78 | `cf11b7c36ca7152edcf692b30b7066a5b7b3ca0b63294c1a0fb5725d690c2994` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/A/AtariVox Speech Test (20151021).a78 | `ba06e1f85e0684eb1fe69048f08c21306d29cc182c7183b46af869c2e8682f07` | NTSC | PASS | PASS |
| Atari 7800/A/atarivox speech test utility (avox_speech_test) (2015.10.22 15.03) (avox.bas).a78 | `784982685741f32e3462ad9a1067a864bc65eb19745258ed5a026651e2acfd38` | NTSC | PASS | PASS |
| Atari 7800/A/Atlas 7800 (20111023).a78 | `4e197ca3439a3c0a1e207856600dc16718447d41033b18d201e2b7412cc6f2a7` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/A/Atlas 7800 by Simone Serra (V20111016).a78 | `917f32894d78941241f6293b8a2400ba1b5922e61bcd69e53ea9b8e6fb296c00` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/A/Atlas 7800 by Simone Serra (V20111023).a78 | `26a2a5cc2047b25f0f5e68b4f952092be826deafd329d1efba84d9d84397a76b` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/B/Baby Pac-Man (2013)[a].a78 | `c0eeb62802a85a90b860db70b91ab644e92b216d2838503ff396db6d0c1a5ab8` | NTSC | PASS | PASS |
| Atari 7800/B/Baby Pac-Man (Uki) (Hack) (20140422).a78 | `0c0aaeaaf84a36e78f5c428a332733809510b6d54b2a5d3f8ad5d31bf6596e61` | NTSC | PASS | PASS |
| Atari 7800/B/Baby Pac-Man (Uki) (Hack).a78 | `3045c8f5dfd70971a3230a50b28bf48ed45d493063b19ad690af02e62ef40a44` | NTSC | PASS | PASS |
| Atari 7800/B/Baby Pac-Man by Justin De Lucia (V0.01) (Ms. Pac-Man Hack).a78 | `6daa0e3992c7e1a7d92477ae6fea7de58c2cdf0f3546ebb515e90ccac6290b22` | NTSC | FAIL | PASS |
| Atari 7800/B/Baby Pac-Man by Justin De Lucia (V0.02) (Ms. Pac-Man Hack) [t1] (Fast,Invincible).a78 | `d2ece5c61a4075cbe23ba513f5163df944004e949a1c345b4c229ece9972dcfa` | NTSC | PASS | PASS |
| Atari 7800/B/Baby Pac-Man by Justin De Lucia (V0.02) (Ms. Pac-Man Hack) [t2] (Invincible).a78 | `08de51c4da1a6f769744584b6a2cb801cd0e014ab1c11e12379649d9516d78a1` | NTSC | PASS | PASS |
| Atari 7800/B/Baby Pac-Man by Justin De Lucia (V0.02) (Ms. Pac-Man Hack).a78 | `38abf980bb510f15967327a95b422540d0b4095badfaac0f71616b54a65b914f` | NTSC | FAIL | PASS |
| Atari 7800/B/Baby Pac-Man by Justin De Lucia (Vx.xx) (Ms. Pac-Man Hack) [a1].a78 | `f4a6b28bc51b1d96a3e0dd49f6fd6dbce3d8626960053ade19f55db63b1acb20` | NTSC | FAIL | PASS |
| Atari 7800/B/Baby Pac-Man by Justin De Lucia (Vx.xx) (Ms. Pac-Man Hack) [a2].a78 | `fc83ac0845c3f670cd0b9620df3499fff0217c96be935009232a519760940377` | NTSC | PASS | PASS |
| Atari 7800/B/Baby Pac-Man by Justin De Lucia (Vx.xx) (Ms. Pac-Man Hack).a78 | `53ecf869d1e9c601a859c0393bfe268d2274123b446636aaad08fc020bc6443a` | NTSC | PASS | PASS |
| Atari 7800/B/babypacuki.a78 | `b900415dd828689ee39c6ffca7e82eaa89045c9c8c3298d22be9935a5b4bf186` | NTSC | FAIL | PASS |
| Atari 7800/B/Ballblazer (1987) (Atari-Lucasfilm) (PAL).a78 | `6855c60afef1367963763ec8564f2fb14568221c0bf3d34188dfabed221b393b` | PAL | PASS | PASS |
| Atari 7800/B/Ballblazer (1987) (Atari-Lucasfilm).a78 | `b8cdf27ad3cc1b2e607cef95a2439523a7dd32e2e994c4c3e4bc121f5bb4325d` | NTSC | UNVERIFIED | PASS |
| Atari 7800/B/Ballblazer (NTSC) (Atari-Lucasfilm) (1987).a78 | `1f0723f413fbce642a92dfd049a3c6e0fa254582ae3d33e34bf8f4fe389f54c4` | NTSC | UNVERIFIED | PASS |
| Atari 7800/B/Barnyard Blaster (1988) (Atari) (PAL) [!].a78 | `626014a47fc852ad6c405af7d9cfdd5eb3202db0906822dd678f271b1a3b543e` | PAL | PASS | PASS |
| Atari 7800/B/Barnyard Blaster (1988) (Atari) [!].a78 | `79a7804810b2a961665a23c34543b9351461508ac0de7ac4487ed8bb1562f8a7` | NTSC | PASS | PASS |
| Atari 7800/B/Barnyard Blaster (NTSC) (Atari) (1988).a78 | `4ce8929b007dac55398318b26e3a563b5bcf4a8a791e40205cbd80a8ee9321d2` | NTSC | PASS | PASS |
| Atari 7800/B/Barnyard Blaster (PAL) (Atari) (1988).a78 | `853cb263da938f5db8b1d27c37afef80d0028d74be754aac2cafdd30e305ef7f` | PAL | PASS | PASS |
| Atari 7800/B/Basketbrawl (1990) (Atari) (PAL).a78 | `f940e77b5e4dceeb02d4c5a12382c545b021b46f49103c5908975a5b24eeb83c` | PAL | PASS | PASS |
| Atari 7800/B/Basketbrawl (1990) (Atari).a78 | `3d858b8190cc5a74e0641e5876a57e44276cde0ce2c99a3cd990741c803c5bc0` | NTSC | PASS | PASS |
| Atari 7800/B/Batman (Picture Demo) (20170126).a78 | `98d1a2bd0b44c9030435dcd97981de71b51509fddbf13c0519ebb51e8bc1d428` | NTSC | PASS | PASS |
| Atari 7800/B/Battlezone (NTSC) (20160208).a78 | `e26f9d99f871ed8791356b1086cb7b3c2ebfdbc19760c2cd508c0876f9d91b04` | NTSC | PASS | PASS |
| Atari 7800/B/Battlezone (PAL) (20160208).a78 | `fdf7f0e6b9554611c23ba67cf9af829aeb316f9a0ed58675260bdbc03cf1e715` | PAL | PASS | PASS |
| Atari 7800/B/BattleZone78PAL_20150819.a78 | `581af7c21a8f81fc5b4a1000ff1cafcee24e6bf594cc583cd0bef501dac8c642` | PAL | PASS | PASS |
| Atari 7800/B/Bear Arms (Alpha) (20140523).a78 | `d8a603a947fa25686a07d7313480156b6cc753a4a79cf97ffb43bd2091ad657f` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/B/Beebx (Tempest) by Mark Ball (V1.00).a78 | `de604acfa9b476dfc11c94f2f1e71fbb342bfe3374ea6202a79450d2a67ae8a9` | NTSC | PASS | PASS |
| Atari 7800/B/Beebx (Tempest) by Mark Ball (V1.02).a78 | `5245867b5f0eb1a43f4b5e32e6a17b9f5b87168520de5ff6722ef9c3d3c72746` | NTSC | PASS | PASS |
| Atari 7800/B/Beebx (Tempest) by Mark Ball (V1.03).a78 | `a97b6e85fab48154751b5081dcf8c92b4a378146eb032a9e60cb88e36fddbbac` | NTSC | PASS | PASS |
| Atari 7800/B/Beebx (Tempest) by Mark Ball (V1.04).a78 | `71aa75a71d1cfb7d77a6c2997247e4a1f090336cad84c6db5efc3b1a5a3b856f` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop (Demo) (20070819).a78 | `d2c6b245c72b0cdf756f41083c1a02e31e049a2eb0ac7073e7e7c5ad1f11d160` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop (New Levels) (Hack) (20061225).a78 | `e8dcffdc84e267b28288a2a843147336ec518a7d42aeb5f3f91fabe04ca94ed4` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041019-Rev01).a78 | `9556463278125516e94ed12363a6ebc431bf26acbc447144c206e818900fcd3f` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041019-Rev02).a78 | `0d03cec6d51e1b1d0674a5174565b257ba30fb51291dd598a1dbf1e1b8f2649e` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041020-Rev03).a78 | `ac91bb096e8c3a200c0b2c5c85833d3578039c91e5c7fc5ae6dfb107b91d3b60` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041022-Rev04).a78 | `5b30765de8fa957a8dc924c074e6b076a5cf3d9296d960e64414069ecdf15793` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041026-Rev05) [a1].a78 | `352862887106f0cfc25151d60ec3a97c8b3e6a1b04966cc285e88f6f45654051` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041026-Rev05).a78 | `4b3e07be4b5fa687aeff5584d9161f6682affa11fbd279ccf8462566138d8829` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041028-Rev06).a78 | `60317768fb3dd17fe5390bfa5bc8a642f81ffec7c54bdd49606cc7deed10651a` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041029-Rev07).a78 | `dc96c41c49b4fb4e29d6a0221c6401449df1086fe70db409e066c2eb7b22902c` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041030-Rev08_CC2).a78 | `d9a9cb0258ac798e3755b5efae10f544cbc55e148686bf5afb7ba5ec19ee7d07` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041103-Rev09).a78 | `30d0cfda374b259178cc683fab19342b5432cb63a64c96f1d0090fdb2829f1a3` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041104-Rev10).a78 | `6a6e3d645818e4cd9217ded6fa4ce0e1fe66a9d547cf64b924de02a447d73d0b` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041105-Rev11).a78 | `57a0f4569e4d04cd99913ae084da227d28d98749d0ed2e4596100242331f2264` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041105-Rev12).a78 | `49f07c0f060ceb04fbf6917888de7cccbf439d30aa969162be6237947566cdaf` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041106-Rev13).a78 | `503349575477449c406e325f694d2cb2fc7bdf077406efc03c1177b458de6244` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041109-Rev14).a78 | `769217844a8980eb20eb23d26de47b948e14fa7bfc1088461991eec9c8e06c6a` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041110-Rev15).a78 | `d912868ac2b3dec93fe8c08687b5106cb80525642b53aed3c077771d6d34b411` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041111-Rev16).a78 | `a757464c547fe48033331517c7e87f91c240f64683156136b628c38e917d53fd` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041116-Rev17).a78 | `db11c0aa086e8678e31274be8d9d711aeae9f3288635ca26e5fd8ccf3b3de784` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041117-Rev18).a78 | `ae8fe9c5dee9ef7b77d01da389a011df7bcd26a9541f01a32ba3841fbdd72455` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041119-Rev19).a78 | `f03d760435bd7b08fddc5b22b698a9e9cc5eddf31c4fcce5789945f95a533969` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041119-Rev20).a78 | `3adc5878740298217397eb8813ec11e22f3f5667bdd5c549dc9c3e577a90cd5d` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041123-Rev21).a78 | `e973d1a52656a3370e5124422cb948c51b0c86f0d5f6e48ada9af05286b4ca15` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041130-Rev22).a78 | `f644638bff947ba37bac1588a7f4053ca9b5102ae7ed2e6b10966fa03976fcb3` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041204-Rev23).a78 | `964ca47123eba9b09a77bf60e1ee42b27209c40cfd3137824f75bae1918a3492` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041205-Rev24).a78 | `010fbe7a48cf2ad85687b8318296acd7c17fe18441c56bd1e0bb5c974dfd0d85` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041207-Rev25).a78 | `6596dd8da0d4d99c5e8ebd3760917b78753d94498162f95da607922f3afb1650` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041207-Rev26).a78 | `1c916e502cc3fe7f1202f8c4fdc59fc98bce5bbfc6a72f6be0bf807dbf686b7b` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041209-Rev27).a78 | `02402b8268d7667db7f5a07023430d49d363d175647ea6c22cf5fa30b7cb6efc` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041210-Rev28).a78 | `f18f908a7fc5480c8321107e8910881da281c036d245dea508a4b5a9c0673192` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20041222-Rev29).a78 | `9b1f7ee62c6aa17cbbae1fc459df61cd941c5e6754fd4e6d7b6d9c19cf4370e8` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20050101-Revxx_Nopo).a78 | `bd30c3f883dc0d4453f7d460e4f305e043192817e0f13eaf9e71f2fcf008265b` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20050103-Rev30).a78 | `52f7dfb77dfba65431cd586a7dba1e7bc294b58ec00707159dc4f138f051457f` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20050105-Rev31).a78 | `56c099cf49ee9a3f71f0a16701abe0f7f8bc3a49875befac2983e116427d84a4` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20050105-Rev32).a78 | `e1a7c7ec5e60503f47118b92c8b89d6d2f76edfecae4468c9c1f8fa13732aada` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20050108-Rev33).a78 | `b59db1fadd6f10368c03ef713e92f4086bc11479d8ff88ae90556f7c13e29b02` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20050108-Rev33_POKEY OFF).a78 | `c8a6c724b55f11345a4d120d5ecd06145de7c3c59c46edc2fc838be08bffbd47` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20050108-Rev33_POKEY ON).a78 | `45f0188b151b7509147371ac591e413c1fb97f15f437732cb96f26fbed6a50d0` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20050108-Rev34).a78 | `661beae8a23dac147c42f9b65db61338a1a4bc15753bdd3fe35bb9c9ab92416f` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20050108-Rev34_POKEY OFF).a78 | `2654939a4dacd5257d609f41749673f8568531cdd247057808e04caa0a4eebb9` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20050108-Rev34_POKEY ON).a78 | `94a2ce5050538e5f71336619d92a6d62355865c79f833d40b71f8b0b0c5fce6e` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20050110-Rev35).a78 | `6731a1ce196bfe799304926d27c7328723c8e3bc438723176e252c1cef0de041` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20050110-Rev35_POKEY ON).a78 | `1ce4885a2221f89055414a3f4683ea8cf679dda8cfcb55e7aa51a4ace0b75c21` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20050223-Rev36).a78 | `38465aa28be72f80b27465c430fe5fd1b5bff2d8f8777dd56d07df5359bcf829` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20050223-Rev37).a78 | `772837073c984453d3b539001aa2379384197585a5847c1ff58190958e2561a9` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20050224-Rev38).a78 | `7d8f73718d897a3421e059f4146ba004eafb9d23286ebc4c9638a4efa31d5f29` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20050225-Rev39).a78 | `ce5e19b1320bd5a9b03af5e36a2659a85c6e9783caad8bc933ee27604a59232e` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20050308-Rev40).a78 | `d19b2c13f1dd09ec4fd764aca5ca95cd6680415929553790fd332bc602ec23e6` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20060629_new 2).a78 | `0a9129940828b0a97189bdaeb15a3125966844b899117e30620cc9124c3b809c` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20060703).a78 | `44567ff7c806a3848194ea8bd43c5b2d79349716d7fd529ca7492ca540b57895` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20060704).a78 | `50aab28b715f6d3882495a7c1461770e7f79e14161d729e6d650e47f0cc00ba1` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20060718_final_version).a78 | `c0ce704fb0a9d9dadbb68c8f09e94b21ece758ad7d1166a93c32a6750b58f2bd` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 by Ken Siders (V20061015).a78 | `64b62f22fb89e19b567d01f14096f153adffaa23d995ad6add3025e51c5b054a` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 Demo by Ken Siders (V20060108) [a1].a78 | `8606573ad8ecf29b8fb4c8de9bca0bef6f9334a64a3605a67d06451d588a3a7e` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 Demo by Ken Siders (V20060108).a78 | `95764ba95dfbcf9882d22a2bd18bbd5d5da55cf180130d11c8d727e8265e2950` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 Demo by Ken Siders (V20060629).a78 | `80d56197cb03661230c8d3c7d7c2ee76d691751f6b62234103aea00081295908` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 Demo by Ken Siders (V20060701_new1).a78 | `8f17ca20c42e0075d20ca11c31853f8b08d101d8b93ece7790151d3f1d2bf331` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 Demo by Ken Siders (V20060701_new2).a78 | `f87eb9e76f78a5aa962607c8286e1200451a7da2d669abf5dc2b7d140f805cc1` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 Demo by Ken Siders (V20060702).a78 | `01e48012c14d7cdd2155500a1a782d57f00598db7d0eb05c61d54b60e48ee3c6` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 Demo by Ken Siders (V20060704_new1).a78 | `f024677391fb230c955a346c5245a38982056ddc6802f2b1d9fabf4b4df77341` | NTSC | PASS | PASS |
| Atari 7800/B/Beef Drop 7800 Demo by Ken Siders (V20060704_new2).a78 | `8e51fbf56f9e2a02f6188ce8d399f5cbe1986015654f40266e8ea0dae9527bf2` | NTSC | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V2002xxxx) (Original View).a78 | `90eb610355b7ce12a3602147fc21419e14862571389f1b84ff1e784b5408757d` | NTSC | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20120626).a78 | `6661c0cf02b0b5c885ab93d0ed01f5238a74cbfc795998c413a23954edded488` | NTSC | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20120626_PAL).a78 | `9f6fe22e215a2960463ab8a4e33f89c78b48630f63792c55fe09b29443c7d48f` | PAL | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20120708).a78 | `b85acd0b8b29d316670a94f161dee5521e2fa1455fb7d9885647fc3655cea50c` | NTSC | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20120708_PAL).a78 | `e2a8725340fec83ca399302f30ffbf9bccc0643cf9403e81a2dbe424f0717fcb` | PAL | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20120714).a78 | `25e1f59e7bbea9f3003eb3987477e805f84ab35c90112b1c117bb1b8cf627469` | NTSC | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20120714_PAL).a78 | `cb254dfce4d327707347055092d9b8fac87957dc017a755e9e1e052b6721cfa5` | PAL | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20120922).a78 | `d8a836c973958733ff588ced5c1da20096239b6e37dee299ccf2aab7e6ccb993` | NTSC | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20120922_PAL).a78 | `6e03e41a5a1eebf33e9f2d5529aebc7269a852daac013258785e3f0ef6e7ac10` | PAL | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20120929).a78 | `64a6c4a2cb6797537cbf2eb22aa9aaac22b9734d7d4420b3eb71c92ff2153bba` | NTSC | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20120929_PAL).a78 | `515efc336b1e5a2fa5eb5a552dcd0ff7a5b237efaab25fd95bc3ea131677b095` | PAL | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20130105).a78 | `3e302ddfca87b65123949c221595838f9e94b4374e5c2980eff2da8ba0f462a6` | NTSC | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20130105_PAL).a78 | `16a623f0bb63b9f41c91cb432b012aaf16c1c3b89b97ea97e8b05becd5a5737a` | PAL | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20130113).a78 | `f6a0ec3115f8dca24008f8e6d4230d67f91a055979ce663d40c2f0bb3602b5ee` | NTSC | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20130113_PAL).a78 | `5bdd302a067089de818e82e58bb1aa95ae919237b79e43da282ef5476b73669e` | PAL | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20130120).a78 | `9d60caf038cf7c9c77df52844be2ceabe56372f4a1ef8228fbcbc588c6ba19e3` | NTSC | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20130120_PAL).a78 | `d97a43fdc0a1d0b51d2878f193fbb82a00bb1ac2d9af665e0e7c3a2f37727076` | PAL | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20130123).a78 | `0347857a91f816a1ce575858a793e8acb10bf2bdb2c69c9c09a7243689b33abe` | NTSC | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20130123_PAL).a78 | `e9e76ab9ec2df4c5f5a95ffa2cc114d21d6696a2f3e236cb884088adc1803421` | PAL | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20130131).a78 | `0d4b9fcacd8e9bd5733460c66f5f661e20d1985ce5f5099d1273b87ff19a3efa` | NTSC | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20130131_PAL).a78 | `26761e685e9d15d91f6f4dd01990caf2fda50766a9f56652e554433316761b49` | PAL | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20130201).a78 | `5a7cdb999c4bcaf4357694e325c0cd2b629a63fe4fbc30ec17e8cfdc2ec1741a` | NTSC | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20130201_PAL).a78 | `0243e6d462de6cc81a10aeeec9de132fbef7ef5e50b2e69b9d65302139e8b44a` | PAL | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20130205).a78 | `78148468a74627ec847ffbe43f097e7cbc216548b5a1ab42a786f6c2b387c09c` | NTSC | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20130624RC1).a78 | `4ee5d455aae1848b8902acaf3c080f7e9f2bc650945e3c6902de7a8bcbc18504` | NTSC | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20130624RC1_PAL).a78 | `0235df66ab08af283154d7161b0cb46faf2980e0b6cc971a3012bec0310124b3` | PAL | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20130626_MESS).a78 | `3f2bb42106c06faaf178716d84845b17e7e8d7a9371d212ff27a139602cd6c04` | NTSC | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20130701RC2).a78 | `619aebcefdd257dc984bcc9930e5ee9216778e01cfafc45f1866e976fe80e987` | NTSC | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20130701RC2_PAL).a78 | `218820cada3d37180d1bc10d31a29ad3f066ef9d3c7c209848958bc99330e6fe` | PAL | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20130713RC3).a78 | `0b35f61ab7e767682e424a43f678a4ea8fcb84f623907dc0e36abfc719d80351` | NTSC | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20130713RC3_PAL).a78 | `ec0965d2c7f30511f0ca6492a9565b4f90c8267dc4bd3257eb91475c19c45f30` | PAL | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20130714_PAL).a78 | `c56f4ac1c6e3e9ca3ebe3f4238ed1c4ede54d308f058efeb4f1c915afeba0a93` | PAL | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20130714RC4).a78 | `f638b3edf203b4a6e10e9816c37605f57c1462b788e36358b6ec4ad4c20180db` | NTSC | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20130718RC5).a78 | `07c6f764912e29679e5e5342f8d386b857714f3bbb15c9048b49d87f104a2374` | NTSC | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest by Bob DeCrescenzo (V20130718RC5_PAL).a78 | `d6f4f7f2a1895f11e0fb3899c397982fa36624a116575dd1d2d3e7089c65674b` | PAL | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest NTSC 20131031_RC6_XM.a78 | `33f2bfc77feedee4ccceb293dfb39e90923f9ea3beda86a82603ee00568310a8` | NTSC | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest NTSC 20131101_RC6.a78 | `c64bce5bad28a45dd18a229e01b6e5a879c86c393117988cb7ad3ba527ca35fa` | NTSC | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest NTSC 20151221.a78 | `0b915800e7a095c0256a9a732ab7768364c536e8440440b7eaf0644dc188c053` | NTSC | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest PAL 20131031_RC6_XM.a78 | `6d3bc05d877451f91f3b2a0362d796fa95d46d03b9148f807704115e811fd496` | PAL | PASS | PASS |
| Atari 7800/B/Bentley Bear - Crystal Quest PAL 20131101_RC6.a78 | `9614e9db93a692e2832e76f93d76f557373f226380acfbc04338d94e74d60ea2` | PAL | PASS | PASS |
| Atari 7800/B/Bentley Bear by Bob DeCrescenzo (V20130205_PAL).a78 | `11558f868295c3be5525829b24b2855f9382d2ede4f306e21a0048ced00e2611` | PAL | PASS | PASS |
| Atari 7800/B/Bentley Bear's Crystal Quest (20151220).a78 | `8cc0e7929956f958626e591d142dcda79b16b533bfde19b3dce07e8f135a2891` | NTSC | PASS | PASS |
| Atari 7800/B/Bero Test B&W (2005) (PD).a78 | `4617773562ade06ccbb8a82715fff888addd94e6465fa9fded80948a86966163` | NTSC | UNVERIFIED | PASS |
| Atari 7800/B/Bero Test Color (2005) (PD).a78 | `db79af6c0b42acbf177443979523fd80b9960df22bb8ece88497cd208a9696f6` | NTSC | UNVERIFIED | PASS |
| Atari 7800/B/Bleach Pac (Hack)(2013).a78 | `04a985562e94d66e39f95e8ff2b75c07d97dea884934e987a5bde1dd19366778` | NTSC | PASS | PASS |
| Atari 7800/B/Bleach Pac-Man (Hack) (20160917).a78 | `72020cc296f04cd57342cd78dd64a26f81dedf41d313d31c1dc7831657909af8` | NTSC | PASS | PASS |
| Atari 7800/B/Bleach Pac-Man (Hack).a78 | `29327a970741857b1b473799028a8f36deb46a48e986923defef5a70443cf3da` | NTSC | UNVERIFIED | PASS |
| Atari 7800/B/BlocDrop (20130310).a78 | `385bb216be093a422c68f9083ee0ffc3732607da900dbd6eebe9d87aceeb1f67` | NTSC | PASS | PASS |
| Atari 7800/B/Blocdrop by Ken Siders (V20121126)(PD).a78 | `b332e43e41b66da480a8d6e21b6fe8a8244c168608289b9a2cc7f388cd1fb99a` | NTSC | PASS | PASS |
| Atari 7800/B/Blocdrop by Ken Siders (V20130306) (PD).a78 | `24fa042178deaadc7947da4eb58b1567c894601a991402c14c241748ab651c78` | NTSC | PASS | PASS |
| Atari 7800/B/Blocdrop by Ken Siders (V20130310) (PD).a78 | `eb5f8904b4b0ccbd87f05d73f680888055881f6290effc0710c7d8b30c61d2d9` | NTSC | PASS | PASS |
| Atari 7800/B/bonQ (Demo) (20070616).a78 | `c2d888a018e8a786d12b4d4014e8e79c753b0c2c458ee0a1fe4a1ccdeabf755e` | NTSC | PASS | PASS |
| Atari 7800/B/bonQ by Ken Siders (V20060722).a78 | `12eb5d8cce10c475c7c9a3ec939dd216957b80ef81c7e2c904e7a6308ee21c6e` | NTSC | PASS | PASS |
| Atari 7800/B/bonQ by Ken Siders (V20060812).a78 | `1a7e1638edb57d26b0e74f700cd40a3c9d4efff8f461d80605b6f5f36fbe2b17` | NTSC | PASS | PASS |
| Atari 7800/B/bonQ by Ken Siders (V20060813).a78 | `23ae0bc6d674bfc5fdfe187e6ac2212988fea74ae184e22a5563f3e320098e9f` | NTSC | PASS | PASS |
| Atari 7800/B/bonQ by Ken Siders (V20060815).a78 | `726afd2cd558bd5cc99d5e10b68b9a66dcced4fbb7715390f3b197a5d5370f96` | NTSC | PASS | PASS |
| Atari 7800/B/bonQ by Ken Siders (V20060818).a78 | `967435d36823db79e226108b93e7058337bcfab3272eacc635e3d32846f691d9` | NTSC | PASS | PASS |
| Atari 7800/B/bonQ by Ken Siders (V20060826).a78 | `2a2062a39fbd0c9fe887d57bdf2384a8a02d99d3f7eb84e1faa84c0b49f4e538` | NTSC | PASS | PASS |
| Atari 7800/B/bonQ by Ken Siders (V20061031).a78 | `fca0b78aa6a56bb873988f35b7448dcbdd2436ef528dce78707a725103a31c55` | NTSC | PASS | PASS |
| Atari 7800/B/bonQ by Ken Siders (V20070521).a78 | `96f8849651718e47dfe99a7d9ce5036d914eb05a188b38da662669207fabb283` | NTSC | PASS | PASS |
| Atari 7800/B/bonQ by Ken Siders (V20070616).a78 | `2904f18c5f8392bdd8d91029e20ba140ef40dc1560377e9ea312ad30c6e54da3` | NTSC | PASS | PASS |
| Atari 7800/B/bonQ by Ken Siders (V200xxxxx).a78 | `39fff1a3ed36814100d66d481790bf51976c93aa17fa558e411d4f8e96152a0d` | NTSC | PASS | PASS |
| Atari 7800/B/bonQ Demo by Ken Siders (V20080205).a78 | `38daf7cb839af804a66c3b1c267c21db06899ecc5422e65a54df7ede2c16398c` | NTSC | PASS | PASS |
| Atari 7800/B/Boom (v1_5) (20150526).a78 | `7e92d7790fd622b3d9df521273536b11a2237b86555e598eddb17712ba14a8d3` | NTSC | PASS | PASS |
| Atari 7800/B/boom15.bas.a78 | `56409bd2bb5f876f7ce8d946c3862a559b6e118fac3b20dbe0e0b4dae53d2700` | NTSC | PASS | PASS |
| Atari 7800/B/Bouncing Balls (Demo) (20070330).a78 | `e98475ec1ec1e132f4914894d23be8e57c67782f8e1275d59d6a104b11a9c4e8` | NTSC | PASS | PASS |
| Atari 7800/B/Bouncing Balls Demo 2 by Eric Ball (2007) (PD).a78 | `2913a91221132617381b267cb09689b2b0c07aa004d5693fe0dc0fd2257bdf40` | NTSC | PASS | PASS |
| Atari 7800/B/Bouncing Balls Demo by Eric Ball (2004) (PD) [a1].a78 | `f0e7e60a9f54a50caa5322a9039239980d0c1873862ab08dbc6f8324abd4552e` | NTSC | PASS | PASS |
| Atari 7800/B/Bouncing Balls Demo by Eric Ball (2004) (PD).a78 | `865b972246e5bc256a994c434824cdf276f85efe5e558aac51212f05ded6769a` | NTSC | PASS | PASS |
| Atari 7800/B/Breaker (V20111019).a78 | `a3290d83138ff93988ac58ccb6d33a01d94f7492dcd9efa439c11341fc4a73a9` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/B/Bullet Festival (20150831).a78 | `729f3b0816cde3733890c306a05e9c9e8be1516638db3fc18d936f425b87e8be` | NTSC | PASS | PASS |
| Atari 7800/B/Bullet Festival.a78 | `ad40477c67c5edf89a59eb47a28a28d8b5e0692bad39c23316e5363b5d2ad9a5` | NTSC | PASS | PASS |
| Atari 7800/B/Buttons (Picture Demo) (20170126).a78 | `1a1afb62f3ba7182a8e3da7d005e8d9155506d7979ba3db456c66c76032ebd2d` | NTSC | PASS | PASS |
| Atari 7800/B/BZone78_20150905.a78 | `99d30277a159404dd0d391a301bb6eb0fb6aa2300979b9a5bafe9c77db5d6786` | NTSC | PASS | PASS |
| Atari 7800/C/Capcom Vs SNK (Picture Demo) (20170121).a78 | `4b7c771f393112be0fd38a4d66f7aca423be8239ea92120fb5befe8ec7927ef7` | NTSC | PASS | PASS |
| Atari 7800/C/Castlevania Demo (PD).a78 | `1b8cdb28bbfd3854054e84f49e5fc4396c2094216fef85f69605e9a1a5e5d08f` | NTSC | PASS | PASS |
| Atari 7800/C/Caterpiller (Hack) (20090828).a78 | `c1cfc942a8d0d64f1763259a40912f107ed0f941541d14f5eb6595858ec09bfb` | NTSC | PASS | PASS |
| Atari 7800/C/Caterpiller v2.a78 | `73915e9daf7a5973c1cf424e1c93f486ecf471594b52c1e8cdd88c634d191895` | NTSC | PASS | PASS |
| Atari 7800/C/Centipede (1987) (Atari) (PAL).a78 | `398d1edb9733fad5de9697230e588e0ab4aa48d6eec2bd6f0c9a13ef2b9ea408` | PAL | PASS | PASS |
| Atari 7800/C/Centipede (1987) (Atari).a78 | `50d479e6770cd92a0054ca916d3c46d6279116a3446c28c4f0dd989e4da7e930` | NTSC | PASS | PASS |
| Atari 7800/C/Centipede (NTSC) (Atari) (1987).a78 | `7cfbfb833b6ca1535446f845fe4600b77ba165e06728495d2b6cf43cd4cae885` | NTSC | PASS | PASS |
| Atari 7800/C/Centipede (Tball) (Hack) (20050630).a78 | `a884e65b503fea52195516a3d526065eeb6c9755782119f5800b880468dd675d` | NTSC | PASS | PASS |
| Atari 7800/C/Centipede Frameless (Hack) (20150114).a78 | `e1517f1f5019574b9febd16c57d7475fdfa35a7ca928f8c25795a1cb4f5a119d` | NTSC | UNVERIFIED | PASS |
| Atari 7800/C/Centipede Frameless (v2) (TBall) (Hack) (20150114).a78 | `75e90fd8ded4d88ac7f092901b05075bda278bc3e984ec0ec8d3cf300b8752f6` | NTSC | PASS | PASS |
| Atari 7800/C/Centipede Plus by Blue Azure (Hack) [f1] (PAL).a78 | `1c70965afa8be5766ef84f0e3533d64bc47d622312b5ba5dc95ff3e5b1e9a699` | PAL | PASS | PASS |
| Atari 7800/C/Centipede Plus by Blue Azure (Hack) [t1] (Lives).a78 | `9638bb9aed7ff79b1d8964bbadbcb0f90d963465b7be161dd84710014a9d6807` | NTSC | PASS | PASS |
| Atari 7800/C/Centipede Plus by Blue Azure (Hack) [t1][f1] (Trackball).a78 | `0fa49233bcaa55fadb08476f0c866fc1f4dbb06924ad5b69cc43b19366b51fa4` | NTSC | PASS | PASS |
| Atari 7800/C/Centipede PMI (TBall) (20150927).a78 | `9a5e5714c9af3273d3da076f4a2708f3020177ec3443875a4ded697b817c964f` | NTSC | UNVERIFIED | PASS |
| Atari 7800/C/Centipede PMI by Blue Azure (V20150927) (Hack) (PAL).a78 | `8a75909cc5afe6b6e6eb3f8032a3c506470a0e6ffc03077a9ca7c0dbd06d9293` | NTSC | UNVERIFIED | PASS |
| Atari 7800/C/Centipede PMI by Blue Azure (V20150927) (Hack) [f1] (Trackball).a78 | `b60d32d8a03c247af28886799eb6fae9b53162c2763fe97e3786afe50ab7d2d6` | NTSC | UNVERIFIED | PASS |
| Atari 7800/C/Centipede PMI by Blue Azure (V20150927) (Hack).a78 | `1b220eae077d9cea085c4353985be0cd83802f5f68c202e9bd3b6fe2f4966652` | NTSC | UNVERIFIED | PASS |
| Atari 7800/C/Centipede REV (PAL) (Hack) (20151003).a78 | `0d64df40a7f8ff1f83371ea3a8ed13157a1c71d4064e7f697ce6a7647d16eaf8` | PAL | PASS | PASS |
| Atari 7800/C/Centipede REV (TBall) (Hack) (20151003).a78 | `757819f1a257cc84d953e8c6d0980f2cc0b4b473e927cc92c0a0c921633b086c` | NTSC | PASS | PASS |
| Atari 7800/C/Centipede+ (TBall) (NTSC) (Hack) (20130108).a78 | `de58c114a2849ab8812352fcd43cd7a58dfce4b79a7a4be6a412e1d1e59e212e` | NTSC | PASS | PASS |
| Atari 7800/C/Centipede_Frameless (WIP).a78 | `a27e324e151e8947d399d4440cc96026fef36cec33a956e97004fcdd1a435e94` | NTSC | UNVERIFIED | PASS |
| Atari 7800/C/Centipede_Frameless_tb_v2_(WIP).a78 | `2819efac67cf30c55ee3cab699017f3c37165fb59dbbc7bc90cb3adae1960109` | NTSC | PASS | PASS |
| Atari 7800/C/centipede_ntsc_rev_16k.a78 | `5ccb7dcb505616d6f87a90f0a9c8ad1fa5ad7ad146365776fe2f886161c3cc0c` | NTSC | PASS | PASS |
| Atari 7800/C/centipede_pal_rev_16k.a78 | `96ab70a699be02908e60b367b58865e21e8f1dd1e7b2a322e05b2740957290c8` | PAL | PASS | PASS |
| Atari 7800/C/centipede_tball_rev_16k.a78 | `8494abf9a57219ee016635baf796af393662cf80a5cabca90b00497bc21e2cae` | NTSC | PASS | PASS |
| Atari 7800/C/Champ Pac SJB (2013).a78 | `d2ea9da9366a91ee71256e9fb247c5bc7c2274127b5a10b1d484bc1884b38c33` | NTSC | PASS | PASS |
| Atari 7800/C/ChampPac SJB (Hack) (20130420).a78 | `d2dd801eeab2f084044a3c46d4f84f61d38bd61d4b48312b26efd30d00725c1d` | NTSC | PASS | PASS |
| Atari 7800/C/Chicago Basement (20160914).a78 | `20f2d88091424e7e286537993b532960dd517218660afd1043c773a570d4f645` | NTSC | PASS | PASS |
| Atari 7800/C/chicago.bas.a78 | `8cb018efd00e7f46f638556b30a530f0257c8165469baa30a71ccdd6ea8607ca` | NTSC | PASS | PASS |
| Atari 7800/C/Choplifter (1987) (Atari) (PAL).a78 | `8c8b8e096d9d9fa6ab1365de2f6529ec27492d86b06051bedb7599a7a4603dce` | PAL | PASS | PASS |
| Atari 7800/C/Choplifter (1987) (Atari).a78 | `13ec351a92f80e92028afeeda0d3c138d84471797b2e27556b65c4eb6cf18234` | NTSC | PASS | PASS |
| Atari 7800/C/Choplifter (HUD) (Hack) (20130921).a78 | `7ec44f6a0e7c258eab51ad4fb8ffaa3143f59a25ad5d2b7295c969b70d0eece6` | NTSC | PASS | PASS |
| Atari 7800/C/Choplifter (NTSC) (Atari) (1987).a78 | `7e409d90669a56ddcb1e44eedcaff707f2a99af0b1c3ded80a276e81cc4233e1` | NTSC | PASS | PASS |
| Atari 7800/C/Choplifter (PAL) (Atari) (1987).a78 | `b4ba30a969c7465a0b9d10586954133ef59de18d5d926f3b6347a67484a71b96` | PAL | PASS | PASS |
| Atari 7800/C/Choplifter (Wings) (Hack) (20130921).a78 | `c0f2e2285a75c5ee8f5ba59cbc66df4f732519f0a75ad5029ceb6acb7dc9d320` | NTSC | PASS | PASS |
| Atari 7800/C/Choplifter - Edit (Hack) [a1].a78 | `c29b131a8776b4e48693f87ede4eaf08e3d6fa7f997e3b0ecd4eb11adbae23d2` | NTSC | PASS | PASS |
| Atari 7800/C/Choplifter - Edit (Hack) [a2].a78 | `8599b77907910f38a276eabc31878b2cc8ff7552928a03814c14c3b31bbd4f54` | NTSC | PASS | PASS |
| Atari 7800/C/Choplifter - Edit (Hack).a78 | `23f66f2221775398f4bf6f1245518478a1daf20b9b2e0e15e28c5fc30bfaef0c` | NTSC | PASS | PASS |
| Atari 7800/C/Choplifter - Editv2 (Hack).a78 | `b883629b18be79a910979e824630c65b9c3ac9cf66ef5981a921af3457f7fdec` | NTSC | PASS | PASS |
| Atari 7800/C/Choplifter - Editv3 (Hack).a78 | `6df78521778d50f0164f800203558a0630e388f0d078a6d672eaaf0686995286` | NTSC | PASS | PASS |
| Atari 7800/C/Choplifter - HUD (Hack) [a1].a78 | `44d0776ef70cbf73b4914c5a20ecdb8af8f4dba8c5ced9e43106c332d9842001` | NTSC | PASS | PASS |
| Atari 7800/C/Choplifter - HUD (Hack).a78 | `3f4de71985b3721599b3db75836e391f8920d9975515c9592726a6b60b6a3938` | NTSC | PASS | PASS |
| Atari 7800/C/Choplifter - HUD Green (Hack).a78 | `29491fc1d4fda7972d37cb9bba534f9b30f7931855cd40f3d3a16c4fd902d343` | NTSC | PASS | PASS |
| Atari 7800/C/Choplifter - HUD2 (Hack).a78 | `6b89ef34e13b1d8a993ca8e9763af6129a750de910d55a77f62ea5cfff7f3ab8` | NTSC | PASS | PASS |
| Atari 7800/C/Choplifter - HUD3 (Hack).a78 | `e1df09f4f95ab0274b144de2ef8f27d90f04728841970df6e796be56fd35e631` | NTSC | PASS | PASS |
| Atari 7800/C/Choplifter - Wings (Hack).a78 | `10c8b32cad15fe73cc9504b2f2a4fc35e6f76ecba4e54da40186e122cf74b54b` | NTSC | PASS | PASS |
| Atari 7800/C/Christ 2020 eCard Demo by Mark Ball (PD).a78 | `b645452373062be8b3f845da0efd95da10b49506455bfa2d10aa946c2161a5e2` | NTSC | PASS | PASS |
| Atari 7800/C/Clean Sweep (2016208).a78 | `d84dba6a975eb6fa11fa6901000eaaf99f317569ee60ce6c1e090203602ed825` | NTSC | UNVERIFIED | PASS |
| Atari 7800/C/Clean Sweep (Hack) (20130502).a78 | `500562ed3f42552fe67a97654787bd82f450b4d150ea94369e2ade35a15be194` | NTSC | PASS | PASS |
| Atari 7800/C/Clean Sweep (Vectrex Edition) (Hack) (20151204).a78 | `758c3b396835f7a43060eda3e115977f14344031ec13fc7c84a9ee10bd58b746` | NTSC | FAIL | PASS |
| Atari 7800/C/Clean Sweep - Pac-Man Hack (2013).a78 | `798f9f23b8d4bf6c2ff36b8f7cc996dc37101fb7eee84e5bd67281555aab5390` | NTSC | PASS | PASS |
| Atari 7800/C/CleanSweep_20140602.a78 | `80ef4b23467ecaff83a43d22b50acb30f81d7a1f0de4543b55155c4196d9b3c2` | NTSC | UNVERIFIED | PASS |
| Atari 7800/C/Code1 Example (PD) [a1].a78 | `254cdda3936c989e87991c474497866ca125d1103e0a4b3fb6590920b6e1f422` | NTSC | PASS | PASS |
| Atari 7800/C/Code1 Example (PD).a78 | `1182cc1e346df3d9622664e25077389855eafd9bc1a3017ff6f37b31384e9816` | NTSC | PASS | PASS |
| Atari 7800/C/Color (Demo) (20091107).a78 | `3faf9c3a9d874162f66c2f2c9fe6ce080e9b0d3512389f113f605cc3e1ee9654` | NTSC | PASS | PASS |
| Atari 7800/C/Color Grid (20030527).a78 | `71f0b4ad997facffb2d67e30f492325bdbf7b89ba9ed7c71ed97648fef7ead2d` | NTSC | PASS | PASS |
| Atari 7800/C/Color Grid by Eric Ball (PD) [a1].a78 | `e6773936e1e3ab0783fb46b708eb086e17634edf6fc13f8376463046a9e32f5a` | PAL | PASS | PASS |
| Atari 7800/C/Color Grid by Eric Ball (PD).a78 | `4bb2caaac8c681944dacbeed2cfd34532564aabc094e2ae1ff6df2c87fb2455f` | PAL | PASS | PASS |
| Atari 7800/C/Color Selector Demo (2003) (PD).a78 | `ec604307fb5d8244dd6024265f8323473ec6f87a8d9b19726da69162d0b329d5` | NTSC | PASS | PASS |
| Atari 7800/C/Color01 (V20010804) (PD).a78 | `220b4a07481820fd74121a1136bf0c624d01ee291b5e014fd254ec02097bb9f5` | PAL | PASS | PASS |
| Atari 7800/C/Colour Picker (V1.00_20100113) (PD).a78 | `745dadc4ff49a95405cff599a143098b2b53e475157305bfb8ef2d2cb1dd9f56` | NTSC | PASS | PASS |
| Atari 7800/C/Commando (1988) (Atari) (Prototype 4-29-88).a78 | `c1bfbbddc8104ba759e1a5c5235cdf14fa08e46a18a9bb4ae1e10dc4918e4af6` | NTSC | PASS | PASS |
| Atari 7800/C/Commando (1989) (Atari) (PAL).a78 | `e5339c7adb17cf1f0dbd98ac2f1c4d446de7a62cd70d808ab4a3f955207bc24f` | PAL | UNVERIFIED | UNVERIFIED |
| Atari 7800/C/Commando (1989) (Atari).a78 | `01893e48c349d5d934da0ef92668cb8874e32774194cb212c5d53a3eaff829f6` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/C/Commando (NTSC) (Atari) (1989).a78 | `e48a60c40f4af60b343f8c4d6baa495c58be8708ac83c078dfc3d341856df32b` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/C/Cosmic Cruncher (Hack) (20141220).a78 | `9b459334d16ed9f1b562140ffbe0bf144914585d896cbe6b9d20be93a45d51a9` | NTSC | PASS | PASS |
| Atari 7800/C/cosmiccruncher.a78 | `cd9e9a83199637ebf8b30129511b69ff294c5fc94a9937c16dbc0df0a0244f79` | NTSC | PASS | PASS |
| Atari 7800/C/cosmiccruncher_001.a78 | `09a67512e39c5b7246b5221cdb115613b32ac4dd4f6e3ef9f0d4706c83ae4ce1` | NTSC | PASS | PASS |
| Atari 7800/C/Crack'ed (1988) (Atari) (PAL).a78 | `8e59a968567eac8153534454f8fe86c2e2ea274c920924b330189113375fc10e` | PAL | PASS | PASS |
| Atari 7800/C/Crack'ed (1988) (Atari).a78 | `aad4a328987988879505a368017da5091d523dfa9c34fb802dda0cb993e9f07e` | NTSC | PASS | PASS |
| Atari 7800/C/Crack'ed (NTSC) (Atari) (1988).a78 | `044f1acbebf44c6026d53f1a591e8fd3499bf596194436f408ee840cef689199` | NTSC | PASS | PASS |
| Atari 7800/C/Crack'ed (PAL) (Atari) (1988).a78 | `561e16785f46d6c74bb71e90c6ac4e6f750fdd697eccada29253aa856f4fd26d` | PAL | PASS | PASS |
| Atari 7800/C/Crazy Bricks by Bob DeCrescenzo (V20111029).a78 | `35613778547827af113d9246e233a7f560392ad502675dba04a6b222c95bfd5f` | NTSC | PASS | PASS |
| Atari 7800/C/Crazy Bricks by Bob DeCrescenzo (V20111029PAL).a78 | `bf934b70d86e846bb0fd09fca117ef23c5133bee863473f6182692ad7647fc47` | PAL | PASS | PASS |
| Atari 7800/C/Crazy Bricks by Bob DeCrescenzo (V20111029PAL_RC1).a78 | `37e6204465545cbe348e9272c9533c4868c0566bdc56f32b2664ec5b2777db07` | PAL | PASS | PASS |
| Atari 7800/C/Crazy Bricks by Bob DeCrescenzo (V20111029PAL_RC2).a78 | `506df79878c3213e27fa3884e14bc7dc2de20ff1524df7efdc33725e72c73ea0` | PAL | PASS | PASS |
| Atari 7800/C/Crazy Bricks by Bob DeCrescenzo (V20111029RC1).a78 | `b4899ebfdfdfdbfeb889facce0e890305ab0cf5394ad00d31dba022988b54d44` | NTSC | PASS | PASS |
| Atari 7800/C/Crazy Bricks by Bob DeCrescenzo (V20111029RC2).a78 | `cc3730d58af4afbd4b9ddd4c60aeb8078f3bb4289b90cea87550300c8f07f0d3` | NTSC | PASS | PASS |
| Atari 7800/C/Crazy Bricks by Bob DeCrescenzo (V20111029RC3).a78 | `be29266313af0b094119bbb6624f6ab545649ffd02d5bec1b5acabe346e81708` | NTSC | PASS | PASS |
| Atari 7800/C/Crazy Bricks by Bob DeCrescenzo (V20111030PAL_RC3).a78 | `b5c79070dc0f0714a5fdc01827179b6f71f9ebd0e5a859ee5432cb6f288d0191` | PAL | PASS | PASS |
| Atari 7800/C/Crazy Bricks by Bob DeCrescenzo (V20111031PAL_RC4).a78 | `44ce91a942d39afff51c2a7982ae6b52366ee82076a75756a74427b3cb8d0a46` | PAL | PASS | PASS |
| Atari 7800/C/Crazy Bricks by Bob DeCrescenzo (V20111031RC4).a78 | `74863245807fc48806b3105131b2529c770d8d57d4378e9c3ee6ed26ba8d3f9a` | NTSC | PASS | PASS |
| Atari 7800/C/Crazy Bricks by Bob DeCrescenzo (V20111111).a78 | `0efe7c3f8248cb94ccd8d63940a201758fb74d45a2cdea0c9bff1962d468f86b` | NTSC | PASS | PASS |
| Atari 7800/C/Crazy Bricks by Bob DeCrescenzo (V20111111PAL).a78 | `c85a7e78f3d1a78fba09d35bd41c5932bc6d96673b874440a93617dabc5aad68` | PAL | PASS | PASS |
| Atari 7800/C/Crazy Brix (Joystick) (20160427).a78 | `a82bd76ad4979800a7f1be7c78948e83a5b1cfbf92c560a9e03b7b00dc3ce1ca` | NTSC | PASS | PASS |
| Atari 7800/C/Crazy Brix (Paddle) (20160427).a78 | `fb5e7f77b5cabaad1d5ca3821413825ce83871eead98e45e0121e396ae8fc3d3` | NTSC | PASS | PASS |
| Atari 7800/C/Crazy Brix (SP).a78 | `fdc63c43eb8b7d33da948a90d92e3dc360bcc184c0f37576ffb96e085903d2c1` | NTSC | PASS | PASS |
| Atari 7800/C/Crazy Otto (NTSC) (20100612).a78 | `da2e42e795105b292f7dabf52d220d641fb23397b6f41b5d15b6c087abd38f52` | NTSC | PASS | PASS |
| Atari 7800/C/Crazy Otto (PAL) (20100612).a78 | `209dc01787734cd2a7e8241ce918e52fbebc172c0041c40b1f4770a10aa5fe95` | PAL | PASS | PASS |
| Atari 7800/C/Crazy Otto by Bob DeCrescenzo (Hack) (PAL).a78 | `15e4d4fd24d3f2113ad16f96fbb3ff7ce0ef06a550affe97e0548779992b6e3d` | NTSC | PASS | PASS |
| Atari 7800/C/Crazy Otto by Bob DeCrescenzo (Hack) [a1].a78 | `0b185d5d68b0be215522f95730db847e28f4b2e6280f39740ad9d3984e251b89` | NTSC | PASS | PASS |
| Atari 7800/C/Crazy Otto by Bob DeCrescenzo (Hack).a78 | `8a46bc31462954e401860611dabbef6d1ed7a7db9122a235875aa4d9d93f1308` | NTSC | PASS | PASS |
| Atari 7800/C/CrazyBricks20160428_fixed.a78 | `6f647095c0d3abdc04ed2ea739594e8bf10246a61704ed40853c7c6b8aec2d2b` | NTSC | PASS | PASS |
| Atari 7800/C/Crossbow (1988) (Atari) (PAL) [f1] (CC2).a78 | `fe254f43f00d24b6a97654a00ee7e9c6d85a40f4a62a90bac8fa3a8347b5a1d8` | PAL | PASS | PASS |
| Atari 7800/C/Crossbow (1988) (Atari) (PAL).a78 | `7f52b4aba655fd491489e94eb25e797ec521594b57e58e79d355bbc5d78c007f` | PAL | PASS | PASS |
| Atari 7800/C/Crossbow (1988) (Atari) (Prototype 4-18-88).a78 | `2d883dfbe5a54475a51477aee1483ba5fd5db5fd34024b6efc9094b100b0fa86` | NTSC | PASS | PASS |
| Atari 7800/C/Crossbow (1988) (Atari) [f1] (CC2).a78 | `8923bcdd16ec49ee11c4bfa81d25ba34d21041242f7378ca4bcd3d14a62fe6f7` | NTSC | PASS | PASS |
| Atari 7800/C/Crossbow (1988) (Atari).a78 | `6a21ae250e3bc2de59435b053d7f1ee415921b5987b7743e7d863a645fcbfdee` | NTSC | PASS | PASS |
| Atari 7800/C/Crossbow (NTSC) (Joystick) (Atari) (1988).a78 | `6d02534779ea144f75b3a6bab7f6fcfdd3bae1984284e5dea773d50fcba1ab9d` | NTSC | PASS | PASS |
| Atari 7800/C/Crossbow (NTSC) (Lightgun) (Atari) (1988).a78 | `26d17a38145a9198581eee74938609a93554416b7b573fc95ea5f835a0afc229` | NTSC | PASS | PASS |
| Atari 7800/C/Crossbow (PAL) (Joystick) (Atari) (1988).a78 | `ef24319395941c1bd9cff1da238a174a29b8e528fa16c23f6896756e39813b83` | PAL | PASS | PASS |
| Atari 7800/C/Crossbow (PAL) (Lightgun) (Atari) (1988).a78 | `902e2f51aa5106ee1f3ecbd829da5f5a17d01809194672723d336d0a54b90c82` | PAL | PASS | PASS |
| Atari 7800/C/Cubicle Chaos (20141205).a78 | `0f71e1eee2dc9d4ad3a2ef282c788813fc8714a90b5d887a0a04c45240b5f2bc` | NTSC | PASS | PASS |
| Atari 7800/C/cubicle.bas.a78 | `88a1ba2f14d21239b97b751a86e7efaf2cb7f39fedc1024cda430b67d5eece43` | NTSC | PASS | PASS |
| Atari 7800/C/cubicle_chaos.bas.a78 | `f093da46b7bf5e5895fc480727e6ee074f4210757fa532db4b51cffa1638623f` | NTSC | PASS | PASS |
| Atari 7800/D/Damaged Pac (Hack) (20130422).a78 | `b2e1f433f1f1e446eb087b870e5fa9f24ee6475f5c3552cafaa11d5c3ab72080` | NTSC | PASS | PASS |
| Atari 7800/D/Damaged Pac - Hack (2013).a78 | `30701551597c69d256abf58f2edeff8ec85350ca13cf44c16ac75ca7f78c87a7` | NTSC | PASS | PASS |
| Atari 7800/D/Dark Chambers (1988) (Atari) (PAL).a78 | `ac3fe866e9c223e9761b0493444b9f4e71e7bd1206d9519d6052a6a9d2fe9947` | PAL | PASS | PASS |
| Atari 7800/D/Dark Chambers (1988) (Atari).a78 | `e51b3bbc3572df437685a73d11463c6d5de15002daaa2d07db03c0c551f80429` | NTSC | PASS | PASS |
| Atari 7800/D/Dark Tower (Demo) (20130506).a78 | `fbd34cf9b1ae01b8960334a8251905fd65306a15cb60d7584be31321ae76a633` | NTSC | PASS | PASS |
| Atari 7800/D/DeathMerchant_1.0.a78 | `2c0c98612ba99b97ee2c0b21be444fc5778055b7959a0dd2de07867e41fdbcca` | NTSC | PASS | PASS |
| Atari 7800/D/Defender.a78 | `2337a8f453bf6c0dff5a432d1484de43c21ef5e4e2f8bb863c8cf01e6ef51037` | NTSC | PASS | PASS |
| Atari 7800/D/Defender_20150912.a78 | `e56ef446c21ad020e06235613a37d7e376d75169c5bf1874d76b413bf6d108c5` | NTSC | FAIL | PASS |
| Atari 7800/D/Demox by Mark Ball (PD).a78 | `5f42b6bfa5a45130bef9a160873c6bcb2efceac4111055e0bd1f5effa50a844b` | NTSC | PASS | PASS |
| Atari 7800/D/Desert Falcon (1987) (Atari) (PAL) [t1] (Invincible).a78 | `0257ab810ee3494575c48bae66debf3797af9e2aeb1f9d0a6f28e0db4e4194f3` | PAL | PASS | PASS |
| Atari 7800/D/Desert Falcon (1987) (Atari) (PAL).a78 | `3d1c198a017376dffb6c4caf9f3b2363e029c58d17e4463e8162cfa756337cb3` | PAL | PASS | PASS |
| Atari 7800/D/Desert Falcon (1987) (Atari) [a1][h1] (HSC).a78 | `3819c36c2b4be5c9465f4d2075d99f2b74af0f2b39da04724179ec115e4cb039` | NTSC | UNVERIFIED | PASS |
| Atari 7800/D/Desert Falcon (1987) (Atari) [h1] (HSC).a78 | `9888f6956473beab0648329cf9f4095d1a1821de97ad38523e32b90327e25df2` | NTSC | PASS | PASS |
| Atari 7800/D/Desert Falcon (1987) (Atari) [t1] (Invincible).a78 | `3742f334e03cccc7d3d503d53f3ddbdc0964a83ecf6ea8cc529519f2c216fa3a` | NTSC | UNVERIFIED | PASS |
| Atari 7800/D/Desert Falcon (1987) (Atari).a78 | `63df654f2437b8642fec8249a0a46986f5829cd3a2bd1a078f372048f41134f3` | NTSC | PASS | PASS |
| Atari 7800/D/Desert Falcon (NTSC) (Atari) (1987).a78 | `9ed978fe60785b4ecc2ebda7cf006f266abda5bb9c922104b172653b9eb4a94f` | NTSC | PASS | PASS |
| Atari 7800/D/Desert Falcon (Prototype) (NTSC).a78 | `44e04c3989c9d101787678f6e14644467b3db693f5519fab7521131d29e806d7` | NTSC | PASS | PASS |
| Atari 7800/D/Diagnostic Cartridge ROM by John K Harvey (PD).a78 | `f29f6babc1f79f1bb8bafb885883732d80a710134a6696d994b4792593534401` | PAL | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Diagnostic Test Cartridge (1984) (Atari) (Prototype).a78 | `45efd76ee6d413b2bd0ba58975e6abac27c3fc33a78b5101c79a81c2f39cb6db` | PAL | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Diagnostic Test Cartridge (1984) (Atari) [!].a78 | `38c6f2411d1f968a96fb85aa5202283dd53ac1bdfe27b233af00b7e0303afabf` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Diagnostic Test Cartridge (19xx) (Atari).a78 | `5457f6e05739fbefda6744c8b43a64c35b8d4969a3ab7c8e1db22ca6f891d7ad` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dig Dog (NTSC) (Harp) (Hack) (20130103).a78 | `3f7c2f3a19e4405e6aa74dbb47b7fbdcbd91fccb27e750e750e0ace58df3f807` | NTSC | PASS | PASS |
| Atari 7800/D/Dig Dog (NTSC) (No Harp) (Hack) (20130103).a78 | `fc9ea26838b2afc8bd625959846c07148bca4aaa3346c103aa0027c439a589a1` | NTSC | PASS | PASS |
| Atari 7800/D/Dig Dog (PAL) (Harp) (Hack) (20130103).a78 | `85cf04aa06ae1ce946e2acf86c89b8507fea8eb354bebe9f6fc38fab2908c699` | NTSC | FAIL | PASS |
| Atari 7800/D/Dig Dog (PAL) (No Harp) (Hack) (20130103).a78 | `f83a34d6fb6241dcb8b06b617f847fe5e05239ccd9b3081b40cdffd4361ff990` | NTSC | FAIL | PASS |
| Atari 7800/D/Dig Dug (1987) (Atari) (PAL).a78 | `1600038e8977fe7cd24a1482674f3f5c65c15913f97e81c7bb6f7e6fbde3ece4` | PAL | PASS | PASS |
| Atari 7800/D/Dig Dug (1987) (Atari).a78 | `fe1af5b04e6511964e4a5a5c27f3020357cbd142f67c3dbe3849cf62aec05555` | NTSC | PASS | PASS |
| Atari 7800/D/Dig Dug (NTSC) (Atari) (1987).a78 | `555a5daf6295ca2bd7fee39508d6d0fdb246415ef2062e28c0c8cb6d7b03897f` | NTSC | PASS | PASS |
| Atari 7800/D/dkxm_demo_v12_ntsc.a78 | `b39e044185a7eae6da283d3d380d1458954d097a31aef44927563c8c0728eaf1` | NTSC | PASS | PASS |
| Atari 7800/D/dkxm_demo_v12_pal.a78 | `3e5d9e04b2f56f8602fa73316eb72021cd5406dd63aa7ec78d441a2574b0fdc1` | PAL | PASS | PASS |
| Atari 7800/D/DllTemplate by Bob DeCrescenzo (PD).a78 | `bcc2188457ca1893f286432c2c2ae743dd0e761dfdaddbf0ad3282a25d4b2726` | NTSC | PASS | PASS |
| Atari 7800/D/Donkey Kong (1988) (Atari) (PAL).a78 | `0d864a6b9d5a5cc7cdb03073a58b0c63260dd51cf14fa4f785d6089366d83576` | PAL | PASS | PASS |
| Atari 7800/D/Donkey Kong (1988) (Atari).a78 | `7b1f3eee49e688017fd60a3dff19246e3edb0a2958c15ead7857bfd53e732423` | NTSC | PASS | PASS |
| Atari 7800/D/Donkey Kong (NTSC) (Atari) (1988).a78 | `7724482b2d18d648b017c93436471da5cb522f8e59c1c52dd8751b9f6e0e6b74` | NTSC | PASS | PASS |
| Atari 7800/D/Donkey Kong Jr (1988) (Atari) (PAL).a78 | `01ad9222a482321c9c98644eab957eaa408a9796e91a157973209c369b16072b` | PAL | PASS | PASS |
| Atari 7800/D/Donkey Kong Jr (1988) (Atari).a78 | `81ed1b9398ed9b73e3c201e5413cba165ffa4ad38e6fb06a1695d31d9efbfb88` | NTSC | PASS | PASS |
| Atari 7800/D/Donkey Kong Jr (Graphics Hack) (20140927).a78 | `b2d6f460e712f1a3f1f5307c3645efd5f75cd4288f082cfa7ef23a9f2b51b283` | NTSC | PASS | PASS |
| Atari 7800/D/Donkey Kong Jr (Hack).a78 | `35cd25b136174a158ecce5e971516e862a9c138220f89915e09ca4aa0779c30e` | NTSC | PASS | PASS |
| Atari 7800/D/Donkey Kong Jr (Hack)wip1.a78 | `5d2f66fd53616952ccb0dada203d244db965dc92fe1ea14fabed504af09d3cac` | NTSC | PASS | PASS |
| Atari 7800/D/Donkey Kong Jr (Hack)wip2.a78 | `6afc24dbfef990ede2e6c57d7089c3ffd06b1f405b5450555150090826bbe85b` | NTSC | PASS | PASS |
| Atari 7800/D/Donkey Kong Jr (NTSC) (Atari) (1988).a78 | `25bbe988861a56289ba4cd00885eb2c0d05c381c6df804b0063aa0ac29e8683f` | NTSC | PASS | PASS |
| Atari 7800/D/Donkey Kong PK-XM (Concerto) (Demo) (20161229).a78 | `186bfb16753079b23f9c8f12807733de4e48760b69844861af64ec5c3eeba9da` | NTSC | PASS | PASS |
| Atari 7800/D/Donkey Kong PK-XM (NTSC) (Demo) (v1.2) (20130905).a78 | `c9c773d668334b07f036f4b3fe2abdb997b4bb1f5832ef0255dd84025fa7abe3` | NTSC | PASS | PASS |
| Atari 7800/D/Donkey Kong PK-XM (PAL) (Demo) (v1.2) (20130905).a78 | `114b6e95cc4d5ecb780cf4c12ef1f2d6e5631819edc7059ae6d2361e0e8fd6f8` | PAL | PASS | PASS |
| Atari 7800/D/Donkey Kong with Pokey Sound by tep392 (Hack) [a1].a78 | `9ad8c4a801217cba1a83dcff2014186b6ef7a23fdf788b53134a6dbaf4acc7c4` | NTSC | PASS | PASS |
| Atari 7800/D/Donkey Kong with Pokey Sound by tep392 (Hack) [a2].a78 | `6a80328728b468e7ebf203ae80954673ffd9483b436e710d2948a9c2f14c67f1` | NTSC | PASS | PASS |
| Atari 7800/D/Donkey Kong with Pokey Sound by tep392 (Hack) [a3].a78 | `5f62cb85c0fe33a6612aff0e6bdc3b3460793445d6e285b4a996f98d9a964132` | NTSC | PASS | PASS |
| Atari 7800/D/Donkey Kong with Pokey Sound by tep392 (Hack) [a4].a78 | `6514b7e7c8de01786459ac137e46fa0f658e73246ce1ab26d0df2aa301d76e9e` | NTSC | PASS | PASS |
| Atari 7800/D/Donkey Kong with Pokey Sound by tep392 (Hack) [a5].a78 | `a39ce585d002094a9fa56abdb19b98a16836a6f7f8a0bf827793e0e3a49d3936` | NTSC | PASS | PASS |
| Atari 7800/D/Donkey Kong with Pokey Sound by tep392 (Hack) [a6].a78 | `6bca9ccc3a5850e7aa5dcdb2e7772d7a1a7cf739c8516dc231b894818924cf90` | NTSC | PASS | PASS |
| Atari 7800/D/Donkey Kong with Pokey Sound by tep392 (Hack).a78 | `9708f1938dce6af3f11f2decbcc3f06bee8fccf91a1770e723cc8373036cbb42` | NTSC | PASS | PASS |
| Atari 7800/D/Donkey Kong XM Demo by tep392 (NTSC).a78 | `8b803d4a6afc7a8f1c2c2f230de1ae72aab9de693e4634486f175cc3a0476f7c` | NTSC | PASS | PASS |
| Atari 7800/D/Donkey Kong XM Demo by tep392 (PAL).a78 | `caf808c9b7dc01180e3868d68c5235e26bac04d80586a1f6efa465b95701cde9` | PAL | PASS | PASS |
| Atari 7800/D/Donkey Kong XM Final Demo by tep392 (NTSC).a78 | `248d7fa21c7b431e2c01dc3cc9f66ebf2504dd9a756b2f464e5d09c4c89583c9` | NTSC | PASS | PASS |
| Atari 7800/D/Donkey Kong XM Final Demo by tep392 (PAL).a78 | `e133672c1f4643462b753da4bfd36f9e1b2c1726a82f276d405a653ae9a260a3` | PAL | PASS | PASS |
| Atari 7800/D/Donkey Kong XM Final Demo HSC by tep392 (NTSC).a78 | `5ba45b7c788ed3c24efd5427a31fa4859d3568d01b91159179d626cdf5e36531` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Donkey Kong XM Final Demo HSC by tep392 (PAL).a78 | `be068dad12a127cdfc8a1a3aec35a3079eac5762764c22762e1080b4510bfdcb` | PAL | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Double Buffer Demo (20170415).a78 | `27b55894482fecdb805c190bb6c0d111c20a379a22dac931b5c712654a796c41` | NTSC | PASS | PASS |
| Atari 7800/D/Double Dragon (1989) (Activision) (PAL).a78 | `3ea91ed074b7eaf137aa0959e7d46da450524179d4a1b54d299b3c90b53d8a33` | PAL | PASS | PASS |
| Atari 7800/D/Double Dragon (1989) (Activision) [!].a78 | `df8fbfa588e9808ec8fd458d5683a8c9b5e35b61bb9dbbc17bec55b72759160f` | NTSC | PASS | PASS |
| Atari 7800/D/Double Dragon (Blue).a78 | `53c09a53ccc786201c2d4ec5ea9c10e3ddc8760a7beae4ad3d123daa58251841` | NTSC | PASS | PASS |
| Atari 7800/D/Double Dragon (Graphics Demo) (20170121).a78 | `564917437a9dfba333cc68a032812612d311c3be7c1863aa5b5292dfaaa64b63` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Double Dragon (NTSC) (Activision) (1989).a78 | `b2ce71ba14ef4ef7ef4aa738b6837a8b9397bcbb5ff44838bb96f06fdf7bcca2` | NTSC | PASS | PASS |
| Atari 7800/D/Double Dragon (RC4).a78 | `32ac39b12348455795138d1359bfd29ad689129b3daf00dab8c3c5e57bb3c85e` | NTSC | PASS | PASS |
| Atari 7800/D/Double Dragon (RC5).a78 | `f1fc175c9abb2c38446466302083367627b1701834ffe0c91b123d9f438203eb` | NTSC | PASS | PASS |
| Atari 7800/D/Double Dragon (RC6).a78 | `df82ac393e05d8187e0d3a0d543cfa3525d6fd9c9f6e7ab5af8229d1470b7fbb` | NTSC | PASS | PASS |
| Atari 7800/D/Double Dragon (RC7).a78 | `7762db3f9b298fd6b66dfa0a5f38e60af6aa922ceb5c5a0333f51a3e14e4b5d7` | NTSC | PASS | PASS |
| Atari 7800/D/Double Dragon (RC7b) (20170616).a78 | `52dc022232de55bbb1a47d5ffeca5d61e0636ac249283e4f06603b15a9c8902a` | NTSC | PASS | PASS |
| Atari 7800/D/Double Dragon (RC7b).a78 | `47a7df5567021e279c7c86c37f2d26897eb2ce5afd4478f0a12a3420bf46c0e8` | NTSC | PASS | PASS |
| Atari 7800/D/Double Dragon (Red).a78 | `12723e624287d965049803ca93d0d37c0757e9b5335c457ab8dc32d8ae6ad7a2` | NTSC | PASS | PASS |
| Atari 7800/D/Double Dragon (Sprite Test 2) (Hack) (20140922).a78 | `abcb425aba853c8d0fbf921cb6676c388645c535b72dd736cceeff50433dcb82` | NTSC | PASS | PASS |
| Atari 7800/D/Double Dragon (Sprite-Color Hack).a78 | `370dd92d1fcbbdbb1588e935a74eeb45f2d8764b142a659b7eb16c4d778af1c4` | NTSC | FAIL | PASS |
| Atari 7800/D/Double Dragon (Sprite-Color Hack)RC1.a78 | `3c5815c89733a9a5473ac2553ecdd249fb389eb7e8f7cd00ba5a7df81498eb68` | NTSC | PASS | PASS |
| Atari 7800/D/Double Dragon (Sprite-Color Hack)RC2.a78 | `129445c1100017e933be74a2d7f14d013cdb4984a6f0101b2b76a1e60d0bdb31` | NTSC | PASS | PASS |
| Atari 7800/D/Double Dragon (Sprite-Color Hack)RC3.a78 | `69d0723cea1048bb1dd7823572f7cc6d91107cb26b415fc9bb1673461dc45659` | NTSC | PASS | PASS |
| Atari 7800/D/Double Dragon (Sprite-Color Hack)v2.a78 | `9c13a8d03b9d17aa5b9944ae051966262156dafa809a758f1fe788b4ea13f879` | NTSC | PASS | PASS |
| Atari 7800/D/Double Dragon (Title Picture Demo) (20170121).a78 | `60b28f2f6f4794aabb94fa4c0241f3712202c68a69489795f45861dc2ca9fc03` | NTSC | PASS | PASS |
| Atari 7800/D/Double Dragon (USA).a78 | `96e8b97b078d94c94d942746316567228563a4929ec7236721470954df1d6201` | NTSC | PASS | PASS |
| Atari 7800/D/Double Dragon (Walking Demo) (20170130).a78 | `831e980db01f098d7e0a606e8df78ae1ff4f385d5d1cbc35e1c8037ef91420b5` | NTSC | PASS | PASS |
| Atari 7800/D/Draker Quest (Beta 4) (20150727).a78 | `46218bdc72fc75e67b02d8cc4f7bc5eac842c0fbd84e41646eadb905736d8491` | NTSC | PASS | PASS |
| Atari 7800/D/Draker Quest Alpha Test5 (PD).a78 | `1d65a9c981343182161600099a92eba3e630c46c136b42e82ba33142f4cdf32e` | NTSC | PASS | PASS |
| Atari 7800/D/Draker Quest II (20170619).a78 | `abdefb97496ed9634687e8b1ecee9bbf859b1c957acfa3c7e1bfe33192027f7b` | NTSC | PASS | PASS |
| Atari 7800/D/Dual Pac-Man (Hack) (20050902).a78 | `9cb46ae1b0b8dc149f3947d9d69d7029c1d660d3ab3a53f93b7749ea0e1aa5e7` | NTSC | PASS | PASS |
| Atari 7800/D/Dual Pac-Man by Bob DeCrescenzo (V.1) (2005) (PD).a78 | `fa83b6380011f96ad3e786e1d516b85b3d91006e7f9e7f1dbfc0ca5198c4e55c` | NTSC | PASS | PASS |
| Atari 7800/D/Dual Pac-Man by Bob DeCrescenzo (V.2) (2005) (PD).a78 | `c79573c602755eb7564a92678404c58b182d4926e3a0506bfb80d81dc565ff25` | NTSC | PASS | PASS |
| Atari 7800/D/Dual Pac-Man by Bob DeCrescenzo (V.3) (2005) (PD).a78 | `c30aeef191035bad1b973c68f107dc639097179e68651689d78cc3772134cb5c` | NTSC | PASS | PASS |
| Atari 7800/D/Dungeon Stalker (20151022).a78 | `1322698be7d76acec3004a2c36c69cc35dd31af7f23d6840b6192f793ac865c3` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.157).a78 | `0d261ee6e85b430dc146ebfeb76bce0b6f851b9ce44f0e406709f943d6bbcc24` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.158).a78 | `52e6b4ef1a6ed957c9cfa2eee632ea0bee6c2501dd891fe56caead1c3c2294a3` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.159).a78 | `577a96078f03dcec7a4d083026f85a214d064d37ab7ebc0ffea0c5e58085a895` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.160).a78 | `431225cb863df087f39f525f11c235b644538f6a3ec15f442943999c0b49b728` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.161).a78 | `89132eab22c0cf366140ae0755a2202ba80d6bc3dfacfcb9b10ea8667fce0ff0` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.162).a78 | `ae750ab9a79cd20df093fc1c20e0372c66ff4f07789adef17c8e7fca9ca14e44` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.163).a78 | `3ee430ecbc620d1e01e63d86c459da09077deeb557a8e20be33cfc6af4ca1c84` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.164).a78 | `b0290fc9d818c33895198b698e4637d17e09cee527e6da4a28992e134c70439b` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.166).a78 | `624e85bf9dc354cb79b8495fb860530b8fa39b92994de8c79fa97abaf1b0c7a2` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.167).a78 | `7d4c79f234c824e21d4d466ba74591d8a7169bf49fcf35a382d867155cabdd05` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.168).a78 | `d6762af66a7848952f06c3cb45ca0a775c20d63f0794072bc2b28c84d1d6fe23` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.169).a78 | `ed103542a0c784cb96cece8c495f2c869be1f0702c3095aa0b3287d03095e595` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.172).a78 | `25aff50b00227ba4f02d2bbbaa85ab68eb7d6a2c67330b852a6d0b85fe62f026` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.173).a78 | `a020c31acbc88b4d4c027baa0752ecb75b35997c1f441d2c9ebf270e15d2c16d` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.174).a78 | `4b9a0c52d5c4c7d35b613efa6f1bf3854fdf2a25d46322048acf499d124a76da` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.175).a78 | `3b1cc9a4e35b31fe6b0132501d61cad9e089c27ae13fbfb8e4ebab3ad7287ebf` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.176).a78 | `d9925768675e13ca80756428e7f9bda90618c5758e3f8a054d91b56eaa5f4e80` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.177).a78 | `0265776b58f91a280ce50f735e94429807cf7bbff9987afcd33efb8f0b5d1e84` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.178).a78 | `8a5953239af26f0b7fb5d20f67e425c444c9c106cbc4c3b92eb01840f5037251` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.179).a78 | `21d4def37e94051e0b9b08d677ad9f84f139b69d278c8d0bcf88b8ce83487c2a` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.180).a78 | `d08d2ecbe8e67ca000a91d92c14cd9043d08d263e9a99bf1387f6ec8b6107a50` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.181).a78 | `d22a62e6cdf972265d3fa200dba48b2f41cfd4087fe898328a6362f40812e424` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.182).a78 | `756cb68d97189fa41f528e8e5c25af14e15faab3857e0c614a186e43894057c5` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.183).a78 | `9b9a7f669ba13b89f68c5e18c3d25b3ffac03eadf0fbde7bfa2d15b1c46ec76a` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.184).a78 | `4c04876ea7954a0477cfef59bc170587083ed9d28829e737d268b29e5cf80b79` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.185).a78 | `11ea77e0b868793d7c32a3d31a402d56a06838117922ac139e94a2d1e8b24336` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.186).a78 | `e9225bb4eed7aaea30e96f85ff43ca207c5f364ad09f4cdb8b0002490d885f90` | NTSC (unknown header) | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.187).a78 | `68b7fd634c66302317429ab846fd7a16fc320b3c8303eb5c756cc8005bb92277` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.188).a78 | `3443da56b5f57469cd0c8f8a20a0e05185f7f06ba835ea4bc48e58365982c2bf` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.189).a78 | `f7f10a6a1e42bba4e7561a127b9062c69c420b104c98bef7f018cd81e3410fdb` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.192).a78 | `8dab5a6cb5fa566c0f92f7d132b34f466cb1f6aac020baeea607ef439b66ae13` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.194).a78 | `cb1c31ede1fa6d242aea23ccde72beb3761776b2b4a4d05ba394459aefc3430c` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.195).a78 | `2a00bcd3e9cd16d34c43d8872852e097089a65598f831928e2cfd1ed6736493a` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.196).a78 | `5270e732e76aded977495fb5ea7023ebac2163c9e4ff75fb9c20315ca95bafff` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.197).a78 | `76f808e23b71bef78977101b63f49b541c640ffbe4c76d32f3e2f5083a547f48` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.198).a78 | `e6f5ea73cf89b5e24bff4a92daabf857cafe559693667ed232639e83c10a9864` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.199).a78 | `5c8dbe2ca21e0b44bacdf073a4527d622ebb9dd1d6878efeb5ffef1b5d82d656` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.201).a78 | `5527c02d569ee698d96df955c9bcd5f5ddf6a0060f63e92b20a0648711a56520` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.202).a78 | `6fec39e7b7e549735d11a11ba07d9d36455887bfec131fad8b8a4c4211303946` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.203).a78 | `28e17ff472fd7375f42522cc28bbab8f91e0f8dd6557cfb4efaa93480f69a57c` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.204).a78 | `562c7e1e2503aa49b25acd1df4ffb1c87047378b1fbd6e1ff0ce66ce11f16a39` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.207).a78 | `f06e22729dc45e71264b24eff3fc058478d6e45b7f06443435f626ab96cfbdbf` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.208).a78 | `610ce41c98b3e6f9745d99bc04cb8d3c3c345a9a98b6230b9945f157b5c63f89` | NTSC (unknown header) | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.209).a78 | `540bfb226fe7f24b300d47c33d298f2424c5e2b768eb7ed5c53c47055f9abac3` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.210).a78 | `0531567fdd65564e1f7c8af9dba8bba70c2ebbb2e92af11caac44baccac5a8ce` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.211).a78 | `b357a697d25b6770225ea2674723d9d48c87268593f701c2217ebf9749f0aeb1` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.212).a78 | `e80a458ca1565bb98ef6f00a3bf6a9ee5d8da9544958630b3a15c305e83072bc` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.213).a78 | `222e2407bffe77b21df5a69a9b6b12773807ffb05de491cd2c4f1cf2d9b609b5` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.214).a78 | `e8d6906b6c68a4eaddb0fab55c3a52d8ee0f3374647b0fb8799039cf8f7638e1` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.215).a78 | `8f44b16e4143ce81f7746a45d11c2a4cc32f3f6d2180e17b51b3c8cf3a942768` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.216).a78 | `1d2b698e138a23d280573ee945c3314538b2dd545f8b1e20ca81798e986ebecc` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.218).a78 | `7a5cee52bff7274fc500f92f9dec6bf7bbae6d9883df1118a24cfc997ffc52a5` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.220).a78 | `94e71dcc69d140dd7a0d5ae5a7fcb37dd45c686e8fada02bf59aaf79b16e9f0b` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.221).a78 | `3502f82e55a2c38e75f4b255b62f86cc5c7900f2a9a4009ba6ec927098619166` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.222).a78 | `4db63129caed01db61178a875e7271f25332b4814a79e991efa1a70b954d5d97` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.223).a78 | `c99f8e9db53ed0d0831d024b065cc386c61260279fc2e35b3d873a848e752eed` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.224).a78 | `21f963cb20d8ec3615968f631353f88bbc4b8c1d7844163d7f085df6db0e0be8` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.226).a78 | `f0e087c314652a0251899ec15adec02059ba49e9452d4f9eb71390da9f87a4b2` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.227).a78 | `5fbd1175251c41a44419ca985e5462b6b97276a9cfb44b3866386a5e611a4248` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.228).a78 | `c282fe39cbdf3ef1123afe8289b829fa8c4cd002a8c20ce25e552e73ebd387be` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.229).a78 | `283c53dbfeee808dfbc2af68f10f3f6324bb0e04a8089011b0b57b92ee1a3c25` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.230).a78 | `cf1df0981053b9e041e888e485f2f060a5012d9a217d57bcdd445e4459a8662c` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker (version 1.231).a78 | `9b590268f726553084e9b873390414be0fbb247b156f6237d30eb8c31fbf32d4` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/Dungeon Stalker - a new Atari 7800 Game (DS_Old_Versions) (2015.07.22 08.09) (DungeonStalker_1.190).a78 | `655b0d632dc8f9f0c125131440ff1ae29344dd06a606606705d6db822fe1a734` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/DungeonStalker_1.232.a78 | `0eec443ec4e00140fbc36aaa4d552c26a89642f6815f7ffe6c9cceeec93b2eaf` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/DungeonStalker_Final.a78 | `af6d84f373229db93048018dd06e723bf24b8a51a5d893f8ba28369785f82f2e` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/DungeonStalker_v1.243.a78 | `00a0bb5f22af5c7e0a27e63bcafc679912d5c1f1704ceb8217eef66222aaaf0a` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/D/DungeonStalker_v1.245.a78 | `28f440e14d1c47c0e7acf95888048c576be1b79e5cd7d087d0299841ef00dcbd` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/E/Enterprise (Picture Demo) (20170126).a78 | `0065e4fe19dbd679e0cbee3b6f8a5b7aade190f71873843277e9a12d38fe1126` | NTSC | PASS | PASS |
| Atari 7800/E/ET Book Cart (Demo) (20150524).a78 | `e50b7b3a7186f934182063c973d80d91ad9d59a6c25186ba0ded0351b7cd18f9` | NTSC | PASS | PASS |
| Atari 7800/E/etbook.bas.a78 | `f6a24ea3835cc277d13f62e6b14f3fd831e4370bd09dda28634f80cc7b2d155b` | NTSC | PASS | PASS |
| Atari 7800/E/Expensive Planetarium 7800 by Eric Ball (V20070308).a78 | `f5676d4167018da1d25318e7b6f68c204b6b4333349bd39abb8a1c57ccdb0a09` | NTSC | PASS | PASS |
| Atari 7800/E/Expensive Planetarium 7800 by Eric Ball (V20070309).a78 | `0be30b69a3fc975e9e9a88c85a620a1a64ba9c1fb22fe96b0738ce52d4ced592` | NTSC | PASS | PASS |
| Atari 7800/E/Expensive Planetarium 7800 by Eric Ball (V20070315).a78 | `b62b29c2f62cb1006836c696228cd0417dd0476f7e31ce54e5c53ed50616aa5b` | NTSC | PASS | PASS |
| Atari 7800/F/F-18 Hornet (1988) (Absolute) (PAL).a78 | `48af02f1c1af8f77bb98c2669ab4428bca818cc778b0191b865799c6987e8b48` | PAL | PASS | PASS |
| Atari 7800/F/F-18 Hornet (1988) (Absolute) [!].a78 | `15beaf34e1ea8659954e64911b02562d35e7d2b002a4247208f05ef8dfb5eb49` | NTSC | PASS | PASS |
| Atari 7800/F/F-18 Hornet (1988) (Absolute) [b1].a78 | `5a372c6850febac8b86bc0f7f38e8cf422f48ea59e3d03ec851ac66919a4c957` | NTSC | PASS | PASS |
| Atari 7800/F/F-18 Hornet (1988) (Absolute) [b2].a78 | `4aadc34da1d584c7a86cd8f1095416e01956b7a709db72dc3a323f4f9e9355ca` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/F/F-18 Hornet (NTSC) (Absolute) (1988).a78 | `93565c0df393035ed9ca575e9474e2ff4c672ebfb265675d2b60b90278d62b58` | NTSC | PASS | PASS |
| Atari 7800/F/F-18 Hornet (PAL) (Absolute) (1988).a78 | `cf8fbe57cfcbe395f806da53b0c4a4a4810df920be5a15452f19118aa55f57b7` | PAL | PASS | PASS |
| Atari 7800/F/F-18 Hornet (USA).a78 | `3faf47ba31d06ccd0bedb2fe84cd596824a828afabdf4e67d304f73cbe1a336a` | NTSC | PASS | PASS |
| Atari 7800/F/FailSafe (2010)(NTSC).a78 | `05c6e78a565dfd1fabd5d8053f36f71212351e9928a1a898b0967950cd3766a0` | NTSC | PASS | PASS |
| Atari 7800/F/FailSafe (2010)(PAl).a78 | `e4fae748820a605110734c48f455a43429b5501f2fb4087939bb4242fb1454e9` | PAL | PASS | PASS |
| Atari 7800/F/FailSafe (NTSC) (20100227).a78 | `532df1e8bc6adc4c7ac5410b1a343031eb3261ad84ebc260f61f8bf45a539adf` | NTSC | PASS | PASS |
| Atari 7800/F/FailSafe (PAL) (20100227).a78 | `314e48c36c59aadda0b9d3db6492a8148669fc003c43c8559ee3c2d78a94b89d` | PAL | PASS | PASS |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20091129).a78 | `0520b40a060ea8791231c45638caa923892fb9333d42e48d529c3660dba410fa` | NTSC | PASS | PASS |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20091202).a78 | `e44a2e1c681b5b7d5ef40e717cce56a50e8e81ef9da7c45c03f96a663c4f7d4c` | NTSC | PASS | PASS |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20091206_NTSC).a78 | `d08a0ca68d41b84cad9e64329583f250df0bfe13358e5c5d177d68a840127e7f` | NTSC | PASS | PASS |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20091206_PAL).a78 | `5b2f5ef189101f623a12102a3e35466d22a19f9984d5c0c46d814f495c4ebf78` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20091207_RC1_NTSC).a78 | `5d33ee440f6b66d7adb0c651acc46237a799c67b2a21632260afc344dd99d98d` | NTSC | PASS | PASS |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20091207_RC1_PAL).a78 | `514e373cfacc0ffb1bd74d6b231a505c16e28b762565b0c085b5f45ee9a35b35` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20091209_RC2_NTSC).a78 | `b140f73cc284887ef0fa30405b60e519ed381fee62ecfc485aed5b67423c63c2` | NTSC | PASS | PASS |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20091209_RC2_PAL).a78 | `f7038dd35f635fa457f78931fdaaf2c0c8b72a53cb62f4eb4887852b9b2163bb` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20091209_RC3_NTSC).a78 | `8cfe3832ab26c8c52a76d4b6685145230bdf62a5d9689e2dc487d4eb2e41b023` | NTSC | PASS | PASS |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20091209_RC3_PAL).a78 | `e7555654c195a98c81a488cc83a8b9233474e20e2576af6f215fb6b590aca5b0` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20091212_RC4_NTSC).a78 | `0b8cc71357c08c4c725f3707f61038eca747576f7bad847b1f17380f0dfd54b3` | NTSC | PASS | PASS |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20091212_RC4_PAL).a78 | `63d5a56e125db1af11364d3801a4a505f9b1039ad782daccbdb7531e5022e393` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20091212_RC5_NTSC).a78 | `8d5f4a5af8a6aa940b2a85b8af5521e8394bb7cf00d0cabe4118f1a28871f675` | NTSC | PASS | PASS |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20091212_RC5_PAL).a78 | `396c4a6f8f56193954fbb9f464657cd566a526574750edf559934ea769752d0e` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20091221_RC6_NTSC).a78 | `d342af2cd170c804162ad06cdf36d307220f7bf2d053f4db7d9146ff1cb0c7f7` | NTSC | PASS | PASS |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20091221_RC6_PAL).a78 | `8c2edb8f19d8a82e299313c00cf8cb9a261a6fff60d0ea41e6d1e6fc8edde99b` | PAL | PASS | PASS |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20091226_RC7_NTSC).a78 | `8c1217198bb9343b4180bca30566b27b85add2cabba1eeb9fdcde8504abc48b8` | NTSC | PASS | PASS |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20091226_RC7_PAL).a78 | `9d751ea012597ed8761ac935730cc18a2bda47ebb758fa42d861705cd738c497` | PAL | PASS | PASS |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20091226_RC8_NTSC).a78 | `421a2792b3e5b09d44fc3957f547daae44f64242ac0dedf4e1ae1dcdd9948db0` | NTSC | PASS | PASS |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20091226_RC8_PAL).a78 | `35794592416d1b9b3f98d7f95be63e117c413420327e665d2aa919bcdc0ad581` | PAL | PASS | PASS |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20100106_RC10_NTSC).a78 | `655ab988b5e1f05b99a50f6d34810fc7394ff73c466d6c40646161ea111d5dcb` | NTSC | PASS | PASS |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20100106_RC10_PAL).a78 | `1636994a7495eeea327076f6b101f15b92d3304061ca40f7032dd55b8bb4123d` | PAL | PASS | PASS |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20100110_RC11_NTSC).a78 | `76848320738748e06193b12c1c2de31a65a18dab22c201f3c9b64726ce4a6be8` | NTSC | PASS | PASS |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20100110_RC11_PAL).a78 | `3e8c7bde567e0b3d15c618ec7458cf8589ae7c43f66d5246fd539adce03cf55e` | PAL | PASS | PASS |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20100110_RC9_NTSC).a78 | `2b5a14263ea4d2ec64554727a94c5caab31a2da5b0369882c7d6a4e3928cf709` | NTSC | PASS | PASS |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20100110_RC9_PAL).a78 | `4ce4e506d5eb53464e963515cb18b748c8da50da674e2a70c53523bced5a5243` | PAL | PASS | PASS |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20100214_NTSC).a78 | `26c809265449112595b293e88b69af7eebb38db23933f7c53dc8b4d45f085018` | NTSC | PASS | PASS |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20100214_PAL).a78 | `242b37363dec2a7e9f5bcccaeb230c199b9f5a74b35e1d3df1c9a9f560290db4` | PAL | PASS | PASS |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20100216_NTSC).a78 | `8329887fadf29837e8dd319958780d3b877ff30cefdcf4b9118e874bd04ddc70` | NTSC | PASS | PASS |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20100216_PAL).a78 | `63e43fab2394cf367005699d8c0dadf55f651d62a2977adc473a1a0df33c570f` | PAL | PASS | PASS |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20100226_NTSC).a78 | `3db06032fb01587c873d088245e573031d582188d91ae45fdad324d48e6fb168` | NTSC | PASS | PASS |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (V20100226_PAL).a78 | `b401f3d190eb2673339381abc96ae5527c7f3ddb0a9103dd3a28226478b9c197` | PAL | PASS | PASS |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (VUnknown_NTSC).a78 | `e1be90b80fd6c8c9e26a7db14a569a4b8f81f3e03bead7609177090102444a86` | NTSC | PASS | PASS |
| Atari 7800/F/FailSafe by Bob DeCrescenzo (VUnknown_PAL).a78 | `b02bc8ee94e551fddb9fbb261b981c6f9be984606de94eac1a61f4d7e073949a` | PAL | PASS | PASS |
| Atari 7800/F/Falling (Demo) (20091107).a78 | `1f4154c5a780c04e05500d0f9b87ed9db75cf815d42f9c567c76f0ffc2cffcda` | NTSC | PASS | PASS |
| Atari 7800/F/Falling Demo (V20020721) (PD).a78 | `3a24cb20d5f5bfe64a1a64c6422cc26236467f9ae7f71d37a7f53ba75dfcb28f` | PAL | PASS | PASS |
| Atari 7800/F/FASTeroids (NTSC) (Hack) (20131202).a78 | `a1348ed43d62e31313134098cf79b2818b1d1e2d5474a3e5fd376d1c86d7783f` | NTSC | PASS | PASS |
| Atari 7800/F/Fasteroids 16K (NTSC)(2013).a78 | `ffc6a1bca6cb7891a9d7a35507f6cae2e102c3a937d993102af19958cf50fd90` | NTSC | PASS | PASS |
| Atari 7800/F/Fat Axl (20160613).a78 | `9790d8a916965c102e776a68adf2389702e1fa5bde13b1013bfb723da5944c70` | NTSC | PASS | PASS |
| Atari 7800/F/Fatal Run (1990) (Atari) (PAL).a78 | `4b96b213912c4faecf63ed397aa5b48ff67e013101208224c7f83ea56a7e0096` | PAL | PASS | PASS |
| Atari 7800/F/Fatal Run (1990) (Atari).a78 | `34d70c57a1a3994d31e41cc895498aa27eda52236d06f9c8d0280355da72639e` | NTSC | PASS | PASS |
| Atari 7800/F/Fatal Run (Graphics Hack) (RC1) (20140927).a78 | `b3de58888079cbe4906cf9693e859edb1c3dd9825a53d80bc30f79d891077b3a` | NTSC | PASS | PASS |
| Atari 7800/F/Fatal Run (NTSC) (Atari) (1990).a78 | `f0d3d20162761cd67a24759acbcbf597b22c992489ce52636c78c7aaef153d87` | NTSC | PASS | PASS |
| Atari 7800/F/Fatal Run (PAL) (Atari) (1990).a78 | `2efa8887b2ef2ed2399ca0b0b950d219a4d8f9961a54f5ab925bcd7d84df1058` | PAL | PASS | PASS |
| Atari 7800/F/Field Hockey (Hack) (20140122).a78 | `fdfcb1274ee126a2618cc006214b67ddf9387751f16c21ca44832e6301f4a62a` | NTSC | PASS | PASS |
| Atari 7800/F/Fight Night (1988) (Atari) (PAL).a78 | `f2ab952881b5773c0f1d7eeb4b2c9fb12717baaa057c671d59739f4fbbf9ab4a` | PAL | PASS | PASS |
| Atari 7800/F/Fight Night (1988) (Atari).a78 | `15d3b4249f783a21180b99cdaaad583f6c578a98313e69f27a259c7bfd494f1b` | NTSC | PASS | PASS |
| Atari 7800/F/fighter.bas 20160817.a78 | `631d4b4153bf44a8240e6647fd30003229e8f5670174b5259a860df4d8369732` | NTSC | PASS | PASS |
| Atari 7800/F/Flappy Bird (Beta) (20141221).a78 | `31cfb14eedc973ae7c1c9068a1093f9130fccc74018cfa04a3c2d148c2d88084` | NTSC | PASS | PASS |
| Atari 7800/F/Flappy Bird (flappy) (2014.12.21 15.05) (flappy_beta).a78 | `3d889c90a565be1f4ce74c43c6b361d0da778b3611506bfde9a31f39dc83b5aa` | NTSC | PASS | PASS |
| Atari 7800/F/Food Fight (1987) (Atari) (PAL).a78 | `258d37a9eb7b8cb54dbc227f21fcfc8e4ec9d73b2a47de961ff5d5f99d3297c1` | PAL | PASS | PASS |
| Atari 7800/F/Food Fight (1987) (Atari) (Prototype).a78 | `5e1d0a8d42bd3c03bb7acb3f577af61789e2ad0e7306d14d008278696d4b12a2` | NTSC | PASS | PASS |
| Atari 7800/F/Food Fight (1987) (Atari).a78 | `8a7473422b1c8a8fcf72d192f266ce92542d113c894744d048b88c807a10e9f6` | NTSC | PASS | PASS |
| Atari 7800/F/Food Fight (NTSC) (Atari) (1987).a78 | `76e8d50c4996ca7614696f5c6df1a47e4cfb93326672ce9f58780d7034dfafb7` | NTSC | PASS | PASS |
| Atari 7800/F/Food Fight X (Hack).a78 | `85694fe8d2d2a8dadcfe9aad5dc1c27e15d1b91dd7bcfa2aaefdc284d45b9b92` | NTSC | PASS | PASS |
| Atari 7800/F/Food Fight X (NTSC) (Hack) (20160724).a78 | `1a849300b395659d122523095bc06b0f50a41b62b7c9be82dc94360a48cf38dc` | NTSC | PASS | PASS |
| Atari 7800/F/Food Fight X (V_PAL) (Hack).a78 | `a0a506a6560613899d7c51184c5a6582dfbbb15fbd842b59dd02cf9135f2ca46` | PAL | PASS | PASS |
| Atari 7800/F/FOODFIGHT_X_6F28_(fixed).a78 | `b2f0d6cca721bfd9c8275bcf6ada8313694a22e2f267620cee47a4988862ce66` | NTSC | PASS | PASS |
| Atari 7800/F/Frenzy (w-Berzerk) (20131217).a78 | `964701f54d155a1ce5ed4de116f176b14c97092f6a8c31e3ce78e35d4dd7ea84` | NTSC | PASS | PASS |
| Atari 7800/F/Frenzy by Bob DeCrescenzo (V20130810).a78 | `54504ba0f362c4bb1b992a1e2403b96d8cbbf7a27b638c91c0863dee41ad84c8` | NTSC | PASS | PASS |
| Atari 7800/F/Frenzy by Bob DeCrescenzo (V20130818).a78 | `336878e061718afa12c0e2adc4ba4fd0bcc7abbea2a06abf95d80cb42a995620` | NTSC | PASS | PASS |
| Atari 7800/F/Frenzy by Bob DeCrescenzo (V20130821).a78 | `5f54df0e98bc34e8b0d10297229f6dd27085376879d120db64522273a5ea4bab` | NTSC | PASS | PASS |
| Atari 7800/F/Frenzy by Bob DeCrescenzo (V20130901).a78 | `434ba027d11349536c359b6d05a3fc376848115787fe8f37aca0c59863f87f3a` | NTSC | PASS | PASS |
| Atari 7800/F/Frenzy by Bob DeCrescenzo (V20130904).a78 | `7701a42ef8b52a373e1d7031c25f925fb845a605242c9d5b83479f0bae220e5d` | NTSC | PASS | PASS |
| Atari 7800/F/Frenzy by Bob DeCrescenzo (V20130923RC1).a78 | `2ffa9f398b8b7e50903110588d7f9ce4f1141b191c393cace52434e7087c6258` | NTSC | PASS | PASS |
| Atari 7800/F/Frenzy by Bob DeCrescenzo (V20130927RC2).a78 | `3d60edddc6c29b9d97efdf1c465da1f83dc5123c61d5eee3d55b0970bcc0b1f9` | NTSC | PASS | PASS |
| Atari 7800/F/Frenzy by Bob DeCrescenzo (V20130927RC3).a78 | `78c1b3782ac04823af0ed9af8901d4d30bdcaac869b6413cf65b4887cb97a066` | NTSC | PASS | PASS |
| Atari 7800/F/Frenzy by Bob DeCrescenzo (V20130928RC4).a78 | `70c0604e1e09ec500b3f3f1f440cb05c17f7414a8f617ef00509b8f32a94e7e4` | NTSC | PASS | PASS |
| Atari 7800/F/Frenzy by Bob DeCrescenzo (V20130929RC5).a78 | `b9a9bab198552999a76ec282da82f142284814c70666adf21eb793dd20faa6f7` | NTSC | PASS | PASS |
| Atari 7800/F/Frenzy by Bob DeCrescenzo (V20131217final).a78 | `e3f67f3a9ddb2e00034e696c46d4ef037dc1647a27b0d4021e57d17ed713c6d3` | NTSC | PASS | PASS |
| Atari 7800/F/Frenzy by Bob DeCrescenzo (V2013xxxx).a78 | `c4b98146774176d5687eb873312ac74c150f68f7cfb3deb8db9e78388b6305be` | NTSC | PASS | PASS |
| Atari 7800/F/Frogger (Demo) (20091107).a78 | `8bbda7e74e505babc6fc097ba8fdfc2463e6304494f5caccab736c4b28d970fc` | NTSC | PASS | PASS |
| Atari 7800/F/Frogger (V20030101_nosound).a78 | `d2f9492ef03060c3623da07b956d59462013f44983315dfe3fb3ffa09a12f291` | PAL | UNVERIFIED | UNVERIFIED |
| Atari 7800/F/Frogger by Matthias Luedtke (V20050713) (PD).a78 | `d1dbdcea66647bf304e61a1defade888e47c84cfc2d0f7c75c5d2ae56058c74f` | NTSC | PASS | PASS |
| Atari 7800/F/Frogger by Matthias Luedtke (V20061002_TIA) (PD).a78 | `9596637a1cfcb80b25f015a2d13ce91b2ee8cbf29aaf10d3b37233e281915d37` | NTSC | PASS | PASS |
| Atari 7800/F/Frogger by Matthias Luedtke (V20061126_POKEY) (PD).a78 | `df6da632c4793560782e6db692e9026c85f11166c2c66f11567844a2ea0aa0f0` | NTSC | PASS | PASS |
| Atari 7800/F/Frogger by Matthias Luedtke (V20070606) (PD).a78 | `838f94721b3bb287a369dcca2e649604bebeaffe1d2f5739a657af2daa1b7f62` | NTSC | PASS | PASS |
| Atari 7800/F/Frogger Demo by Matthias Luedtke (V20050504) (PD).a78 | `59208216dd15001b4420e78e1e8ac0967a27103131a2851899f6eaaeaa567506` | NTSC | PASS | PASS |
| Atari 7800/F/Frogger Demo by Matthias Luedtke (V20050505) (PD).a78 | `db93d06d1f549c976a7c468b3c00c1a088fde61efb2ecbe054d16f1224dd2305` | NTSC | PASS | PASS |
| Atari 7800/F/Frogger Demo by Matthias Luedtke (V20050524) (PD).a78 | `f6e0e39b9f30e46d35d732851c0f84c3a7d1d0d27c5fbbbff0b18f6fff99f414` | NTSC | PASS | PASS |
| Atari 7800/F/Frogger Demo by Matthias Luedtke (V20050813) (PD).a78 | `3421c048af721cad22344455f4b4c1e7eb0c3cdaf88188034be81f280aaa6ad4` | NTSC | PASS | PASS |
| Atari 7800/F/Frogger Demo by Matthias Luedtke (V20051003) (PD).a78 | `46893b37c59f5774e24dc1bb0d1798dc4b0114afbcb075b8e0a1a63ca9e9c9ce` | NTSC | PASS | PASS |
| Atari 7800/F/Frogger Demo by Matthias Luedtke (V20051008) (PD) [a1].a78 | `f37ea277f0e34b3822f587328d585fba1c1dfd4c8800aa2862f39a41fbb6efdb` | NTSC | PASS | PASS |
| Atari 7800/F/Frogger Demo by Matthias Luedtke (V20051008) (PD).a78 | `619126287bcd23a3f547581535db1e1740179475c1b66e00b5489834e3ce1021` | NTSC | PASS | PASS |
| Atari 7800/F/Frogger Demo by Matthias Luedtke (V2005xxxx) (PD).a78 | `b7d6d10ab15ab59426604bf351f74dd161e46757e492e037be4c6ee8b0fd4bb8` | NTSC | PASS | PASS |
| Atari 7800/F/Froggie (20130616).a78 | `0812f0ed5e3c8b552751c7a2a55ea079bb296f29cbfdefae4d2d39af2b86bd97` | NTSC | PASS | PASS |
| Atari 7800/F/Froggie by Matthias Luedtke (V20060417) (PD).a78 | `87d7bc124f0613cb14a27dd2bd9da6ad64c2d2dc68f5177cf2857f05e862304f` | NTSC | PASS | PASS |
| Atari 7800/F/Froggie by Matthias Luedtke (V20060417older) (PD).a78 | `675575563c07093c69f5c58b4690bdccebf0623323b379f3c1a2266e6069dc0e` | NTSC | PASS | PASS |
| Atari 7800/F/Froggie by Matthias Luedtke (V20060604) (PD).a78 | `5a1a94a7472554adcc2cec254e4f34951105b5a7f579d220a11182230bd18d1e` | NTSC | PASS | PASS |
| Atari 7800/F/Froggie by Matthias Luedtke (V20061126_TIA) (PD).a78 | `d9a3ff0226e2787500f8ded502d493b9c6ccec8d9a8dfb7f80b5065c2e58ec62` | NTSC | PASS | PASS |
| Atari 7800/F/Froggie by Matthias Luedtke (V20061231_POKEY) (PD).a78 | `7fed73fbf80bb3ae3560bbe49ff713fa49bf0da9c1cb329839e26d8dd4148de0` | NTSC | PASS | PASS |
| Atari 7800/F/Froggie by Matthias Luedtke (V20070107) (PD).a78 | `4d84c26cbfd86875aa348556cac920f37fdc7288c23ccb5601d608f838574d04` | NTSC | PASS | PASS |
| Atari 7800/F/froggie_ntsc_final.a78 | `59c05d38aaa3a0c72befd5105d3f23e20d843b15c0f224776ac253abed5853d4` | NTSC | PASS | PASS |
| Atari 7800/F/Frogus (20170706).a78 | `de0bd5dc3fcf7afb4a2804a9ba99c81b4460534e82ee5e5358f3a4458a75c039` | NTSC | PASS | PASS |
| Atari 7800/F/Fuzzipede (NTSC) (Hack) (20150919).a78 | `eb2f47bcf04c4d7a9af4f2a7d6980e5f1b3b9967daed5d52b299e8417f73b1d8` | NTSC | PASS | PASS |
| Atari 7800/F/Fuzzipede_NTSC_32K.a78 | `b353b181474ebf2f91ee51fe2faec93cfd634c54f07cc797757106309183cd04` | NTSC | PASS | PASS |
| Atari 7800/F/Fuzzipede_NTSC_NBA_32K.a78 | `8ce48aa47eb16f48248cc2d04fe592390911543200654ee613cc40395bfbdc3b` | NTSC | PASS | PASS |
| Atari 7800/G/G2F Slideshow (Demo) (v1_00F) (20100206).a78 | `0f23492e2f20f120bc4490b4f2d9364515a50ecade523e4ddef0969020842fad` | NTSC | PASS | PASS |
| Atari 7800/G/G2FSlideshow (V1.00_100602) (PD).a78 | `f74569af1ff876a2b80cffdcaa97a00b3f76c7a9747a558e190ed3d876c4f427` | NTSC | PASS | PASS |
| Atari 7800/G/Galaga (1984) (Atari) (Prototype).a78 | `1d3edbcf6b87a28d14649aa9860ab2575aac758b35ab0fcf2e2ab51416487191` | NTSC | PASS | PASS |
| Atari 7800/G/Galaga (1987) (Atari) (PAL) [t1] (14 Lives by Blue Azure).a78 | `04215b5f2fa80f8b52f0987105231d1b4d03c418f5ac3182f46747d2bbbe8f58` | PAL | PASS | PASS |
| Atari 7800/G/Galaga (1987) (Atari) (PAL).a78 | `996e83ea8ca3fb648261251070b5408126315dffecc892d50d6129dbccfca969` | PAL | PASS | PASS |
| Atari 7800/G/Galaga (1987) (Atari) [t1] (14 Lives by Blue Azure).a78 | `cf29eea71c1fed3b7ceceee85b2045a50df2c0e2e79dd9921d6d7d93a40c244c` | NTSC | PASS | PASS |
| Atari 7800/G/Galaga (1987) (Atari) [t1] (Fast Fire+14 Lives by Blue Azure).a78 | `e54a4d1bae299132bf529c5c338d8a4478c75a154454f3211fb592f6f96177c9` | NTSC | PASS | PASS |
| Atari 7800/G/Galaga (1987) (Atari) [t1] (Infinite Play by Blue Azure).a78 | `e586d4515f0f3e15a9546fe913f55a0ff80071080ee7dc311f30c6bc74117a7d` | NTSC | PASS | PASS |
| Atari 7800/G/Galaga (1987) (Atari).a78 | `34e0876a14e07796dadfd97e29935b98ab1edec12883f85af6fa57fee3576fcc` | NTSC | PASS | PASS |
| Atari 7800/G/Galaga (Graphics Hack) (20130320).a78 | `8d44f40fd5f4aaf04b3cb0ace2941e4cade791f0589cb5fb88a9358a6f8a2fe3` | NTSC | PASS | PASS |
| Atari 7800/G/Galaga (NTSC) (Atari) (1987).a78 | `6e2dde38b223dd08958ad7fb37934bd0ec6dc9b5515753a0a5f551a95a7dbd56` | NTSC | PASS | PASS |
| Atari 7800/G/Galaga - Ship Edit by KevinMO3 (Hack).a78 | `6d2bceed548e5a4f274683fe8c7b0a925caa0fc0a3576406e1899da162e1d173` | NTSC | PASS | PASS |
| Atari 7800/G/Galaga Demo (PD).a78 | `c6bff459378604c176cd917efeefd8dee125b900943467c2fa9d06c3a57fe185` | NTSC | PASS | PASS |
| Atari 7800/G/Gato (1987) (Atari) (Prototype) [a1].a78 | `6ad1176e7e9dbe1fad5fc301a6de11cf7c5f9c52bdd4d3d00625540d390f71e6` | NTSC | PASS | PASS |
| Atari 7800/G/Gato (1987) (Atari) (Prototype) [a2].a78 | `b9610eff7c47a1bc3f17043a100bd1360f8b1f4460795e462450fbddfcade71a` | NTSC | UNVERIFIED | PASS |
| Atari 7800/G/Gato (1987) (Atari) (Prototype).a78 | `4d9d3b92f6538c0e3f67d451f5e4fa878eafd2eef0ca4b2449e10db850b6cc6f` | NTSC | PASS | PASS |
| Atari 7800/G/Gato (1987) (Atari) (Prototype-B-Nov) (Unsigned).a78 | `a236ac50c37e359a7c6bccda91afb969031049c170d8c2b74720e86c3ec0a89c` | NTSC | UNVERIFIED | PASS |
| Atari 7800/G/Gato (1987) (Atari) (Prototype-B-Nov).a78 | `3e7f519a45a3fae91248cf7a9bb35f3fb98e9e058274b27293b6148f8bc12086` | NTSC | PASS | PASS |
| Atari 7800/G/Gato (1987) (Atari) (Prototype-Dec) (Unsigned).a78 | `ed639887418403b75ee47b456ab5b9c894aaa2bbc02e268ce0b6b9e83853b988` | NTSC | UNVERIFIED | PASS |
| Atari 7800/G/Gato (1987) (Atari) (Prototype-Dec).a78 | `09214363e8c7aa5151a481a80531b78d87c5c876831ecd939f4103559a44b835` | NTSC | PASS | PASS |
| Atari 7800/G/Gato (1987) (Atari) (Prototype-Jul27).a78 | `6db8dc09c14e4d77dfd1c02ec55c47ba65c8764cc2895610ddb3011beaa5cb77` | NTSC | PASS | PASS |
| Atari 7800/G/Gato (1987) (Atari) (Prototype-Jun11).a78 | `2fa35930bef0844e33dbd5c065297a2779c9e9494866f829f7942b3a78bfcf8e` | NTSC | PASS | PASS |
| Atari 7800/G/Gato (1987) (Atari) (Prototype-Jun23).a78 | `f39181d76218a035cbcd805894e00bbd897936dc79bced97b871ce043b0b49fd` | NTSC | PASS | PASS |
| Atari 7800/G/Gato (1987) (Atari) (Prototype-Nov).a78 | `44f3b2940782bf25409e4553e6e55fcb534f0a263c9b7bb3364d438d4e9a1e99` | NTSC | PASS | PASS |
| Atari 7800/G/Gato (1988) (Atari) (Prototype-Jan).a78 | `042dcae9bb0cb2270fbbdaf2f9f75027872b2a9dc57c3a3f665bd0af7f4d3600` | NTSC | PASS | PASS |
| Atari 7800/G/GATO (198x) (Atari) (Prototype) (Alt 1).a78 | `cc24e472041670df767756bec0ed064d4395b395e3556bd7baae459a062a9f9a` | NTSC | PASS | PASS |
| Atari 7800/G/GATO (198x) (Atari) (Prototype) (Alt 2).a78 | `a644dd3304fdaec3ee50b97fd5a0c4fb334713ced2ea5af525d54a0b83d611a3` | NTSC | UNVERIFIED | PASS |
| Atari 7800/G/GATO (198x) (Atari) (Prototype).a78 | `7e0a4b902a5b6e00d7b38c0b49c963ab9c040fb5aa7bc318c881ed24f579799e` | NTSC | PASS | PASS |
| Atari 7800/G/Get Lost! (20130202).a78 | `4c8115aa2b0ec54ab2218e9602a188f2e9ee87b30e4c01fba0b51a5984882097` | NTSC | PASS | PASS |
| Atari 7800/G/Get Lost! by John K. Harvey (V20120629).a78 | `c45cd57f8f895aef3dd0e077029dc7ecad1b8ac021c6ea536482a24ed35f485e` | NTSC | PASS | PASS |
| Atari 7800/G/Get Lost! by John K. Harvey (V20130126).a78 | `6d6447e150ee0e67410b32653e162cccd12abbb52c9411c2e473ea16e27cfc98` | NTSC | PASS | PASS |
| Atari 7800/G/Get Lost! by John K. Harvey (V20130127).a78 | `ec0cc8036cc5708351e7bcd36db430c736a4aec5bb8c42ca77f39eee828f1076` | NTSC | PASS | PASS |
| Atari 7800/G/Get Lost! by John K. Harvey (V20130202).a78 | `fdb2fc65104627910afb68d07dbe90694572e12202311fc5333817c3e1d35d60` | NTSC | PASS | PASS |
| Atari 7800/G/Get Lost! by John K. Harvey (V20130202_newer).a78 | `088f7319a199c7419b849aca3961ccc2655e15ddf4619b326b8b07fca43e9714` | NTSC | PASS | PASS |
| Atari 7800/G/Ghosts Revenge (Hack) (20130501).a78 | `f7a5353e3ac485d442eaa7aa945eb6950bcb900ba1461ad83dd6611d66a00f8f` | NTSC | PASS | PASS |
| Atari 7800/G/Ghosts Revenge - Pac-Man Hack (2013).a78 | `372e0b4a0069e6c8699be7cbe4358dec4449adbe3bf3719801bfb1d94635ae9b` | NTSC | PASS | PASS |
| Atari 7800/G/Gobbler (Hack) (20130501).a78 | `ef8883870c5ac177381ae7faeb4471f8ec2e8b93501cb76e2dd1f7e1428dff7d` | NTSC | PASS | PASS |
| Atari 7800/G/Gobbler - Pac-Man Hack (2013).a78 | `48238097c293fdbbcfb9ef36c073651c226ed9a740d5fb8551b1d69f25e18cf8` | NTSC | PASS | PASS |
| Atari 7800/G/Gorf (20091213).a78 | `b295c228999b1e77db6ee6d681865ed5c55da4d647bc70be35c461def523507b` | NTSC | PASS | PASS |
| Atari 7800/G/Gorf by Steve Scavone (PD).a78 | `8bbe1000ef3c6827b2ddcf008c957a1d50c94d841727d47325eaadb5c2123fc9` | NTSC | PASS | PASS |
| Atari 7800/G/Graphics Modes Test (20100914).a78 | `6f437850a3606ddea4748f6a2add23ac73c08a32e2383da9785a47974815b487` | NTSC | UNVERIFIED | PASS |
| Atari 7800/G/Graze (20160730).a78 | `e986ac63207b5226943e60669cdfc73c4f288399b038a5145ad59d950239972f` | NTSC | PASS | PASS |
| Atari 7800/G/graze_2015-07-26.bas.a78 | `b8dd08dac00784abeddbec32a674524e19b4160acd881b13a9a656104a970f7c` | NTSC | PASS | PASS |
| Atari 7800/G/graze_2015-11-01.bas.a78 | `bccff444ab0e77cf695aa2ded1fc1e15c12b92ab050a744044caf14d7f4a8470` | NTSC | PASS | PASS |
| Atari 7800/G/Griffey The Dog (Ms. Pac-Man Hack) [t1] (Fast).a78 | `777e169a63e69a4835f49d34e242f69987398398779f2f9964a288a234457520` | NTSC | FAIL | PASS |
| Atari 7800/G/Griffey The Dog (Ms. Pac-Man Hack).a78 | `583fbeb9597f7c8eac1f2731d697ad6beb9a00916e9e7a9b7a175c383d9af440` | NTSC | FAIL | PASS |
| Atari 7800/H/Hallo (POKEY Music Demo) (20130612).a78 | `f7ccabe4c97bbdbb85eb02a80c61518892bdf35048c6f0fd4820c72ab2fb0550` | NTSC | FAIL | UNVERIFIED |
| Atari 7800/H/Halloween Griffey The Dog (Ms. Pac-Man Hack).a78 | `a9972824201d12497a595fe58456ebe9fa861eea25c82499b6297559003461d8` | NTSC | FAIL | PASS |
| Atari 7800/H/Hangly-Man (Hack) (20050531).a78 | `15eb3e9008937d3fc9147870991fea236288792954d19d60c5d4687034099cac` | NTSC | PASS | PASS |
| Atari 7800/H/Hangly-Man by Bob DeCrescenzo (V20050530).a78 | `b4099bccae0813bf1fa302884156b12562accb01e8a2b83caa03388b05e51f3c` | NTSC | PASS | PASS |
| Atari 7800/H/Hangly-Man by Bob DeCrescenzo (V20050531).a78 | `212cd8fd64568f4a4fa1501e2a4234406b53d6dff263600cd6ddb16b21a69e44` | NTSC | PASS | PASS |
| Atari 7800/H/Hangly-Man by Bob DeCrescenzo (V20050531_HSC_FIX).a78 | `50ec6d3b2cbc2c5b98145d8923db893e803aac29cfdd4b1eb6825fcae400f974` | NTSC | PASS | PASS |
| Atari 7800/H/Happy Halloween (Demo) (20071031).a78 | `21ab77d1931aee32a98e328beccced69d1ef605a0a9f2fde99075ed44c645117` | NTSC | PASS | PASS |
| Atari 7800/H/Happy Halloween (No Year) (Demo) (20120812).a78 | `f8b5cfd45fd3efe29e0bd3739ca369fe73889f56249fcf17bfbb63fc68f02b76` | NTSC | PASS | PASS |
| Atari 7800/H/Happy Halloween 7800 by Walter Lauer (V20120809) [h1] (No Date).a78 | `a6fce0e4a48c62e18b599dce9ea9186cf82564d9224aec40255c05acbe216194` | NTSC | PASS | PASS |
| Atari 7800/H/Happy Halloween 7800 by Walter Lauer (Vfinal) (PD).a78 | `88d80043bce1b649b4f7f908e549f18eb5641ff574e9c1c48ba513919edea165` | NTSC | PASS | PASS |
| Atari 7800/H/Harry's Hen House by Mark Ball (V1.03_20099414).a78 | `fc3b67a66e439d0dc68ec3b8462492de858c96e22f866f557ff31e721bb71e28` | NTSC | PASS | PASS |
| Atari 7800/H/Harry's Hen House by Mark Ball (V1.04_20090415).a78 | `e9c134cbf6e61e983eba7b299346364b59ff8e861960d9990662e1b571def053` | NTSC | PASS | PASS |
| Atari 7800/H/Harry's Hen House by Mark Ball (V1.06_20100116).a78 | `0c990bebbcad42dbe4fe7ce39451031eb3ae450d1e938b9ad94690fc3ed4fe3a` | NTSC | PASS | PASS |
| Atari 7800/H/Harry's Hen House by Mark Ball (V1.07_20100117).a78 | `cac615c7db5c4472d307d11fe469630f72b8ad1997b609dbb094ae0e3ebefe5c` | NTSC | PASS | PASS |
| Atari 7800/H/Hat Trick (1987) (Atari) (PAL).a78 | `be871bc20c12b5e0787864047a7a2bc7ff7d7e9625d946bfa06a26f172992707` | PAL | PASS | PASS |
| Atari 7800/H/Hat Trick (1987) (Atari).a78 | `70c6c15ef8f6b7553a9e0510865e8f1efc685976b2bab3b4c51765f2d3c9df8b` | NTSC | PASS | PASS |
| Atari 7800/H/Hat Trick (NTSC) (Atari) (1987).a78 | `10bfdc017c163f6d87ba9b84d0f4ae8d26d9b93fed5ab8fdfc61ac0b0bbecaee` | NTSC | PASS | PASS |
| Atari 7800/H/Haunted Demo (PD).a78 | `01959087c950fa626c1955395d2c2bed08d7ef4ef595b49326041958f78eadc6` | NTSC | UNVERIFIED | PASS |
| Atari 7800/H/Hearty Manslapper (20161129).a78 | `ed543ac02c79a77900166400768c0ec325577bf92f5a523ded4439cdf6c9d299` | NTSC | PASS | PASS |
| Atari 7800/H/Hello World (Demo) (20091107).a78 | `1c74e87304dfd09036bd6118dd405b18189f922a979220a9ef99bbba7f3fb9a2` | NTSC | PASS | PASS |
| Atari 7800/H/Hello World (V20010525) (PD).a78 | `00bc9bbdec65d250bf530d610f0fd5d7782c4ba0a5913f37636cffaa6ce9bec4` | PAL | PASS | PASS |
| Atari 7800/H/Hockey (Hack) (20140122).a78 | `33eb8e8a2ea23c6d74e1e87f9ee048e8944d4a098c51f9d1c6162fabdf1e690f` | NTSC | PASS | PASS |
| Atari 7800/H/Hollywood Brawler (20160811).a78 | `caaf916fb1ef9204af4a53cc304bee2a88b9f51797a295307b0c0e1662fff610` | NTSC | PASS | PASS |
| Atari 7800/H/How to Create Custom 7800 Pacman Hacks! (Ms. Pac-Man After Dark (WIP)) (2015.09.03 19.42).a78 | `2c6514706a4f7cb0d7add672369a7edd16f8a0fbe90e91769d475387d9de2281` | NTSC | FAIL | PASS |
| Atari 7800/H/How to Create Custom 7800 Pacman Hacks! (Ms. Pac-Man After Dark v4 (WIP)) (2015.09.04 18.51).a78 | `0a50ca156532c874cab2fce054aa0d572348042c3ca76638fd0769c2c91de6f4` | NTSC | FAIL | PASS |
| Atari 7800/H/How to Create Custom 7800 Pacman Hacks! (Ms. Pac-Man After Dark Xtreme (WIP)) (2015.09.06 06.54).a78 | `9e25ac8b8c8d504f40f14f3bf9bb6d461d883d0c7d119fbd7c9e135bdf05e1b1` | NTSC | FAIL | PASS |
| Atari 7800/H/How to Create Custom 7800 Pacman Hacks! (Ms. Pac-Man VCS (WIP)) (2015.09.01 19.55).a78 | `b2b6e379d10d9ae846038cdde538e1d1008440a1458a86c199ad0a4c8b9eb912` | NTSC | FAIL | PASS |
| Atari 7800/H/How to Create Custom 7800 Pacman Hacks! (Ms. Pac-Man Vector (small dots) (WIP)) (2015.09.05 16.15).a78 | `3e5354a40f84f5e13fcca2fbff26379c7943d1aab0a3c43370187c9ebbde1b0e` | NTSC | FAIL | PASS |
| Atari 7800/H/How to Create Custom 7800 Pacman Hacks! (Ms. Pac-Man Vector (standard dots) (WIP)) (2015.09.05 16.15).a78 | `ed7058d33393fd397c3c41ec2a5f72994556b79fce3d0fbef30c6608a16ddfc1` | NTSC | FAIL | PASS |
| Atari 7800/H/How to Create Custom 7800 Pacman Hacks! (MsPacTwn) (2015.05.11 18.55).a78 | `b99bdc9a5e54dd07515d62736bc13a8c82196c5e2ae84d230f3734f54f1107bf` | NTSC | PASS | PASS |
| Atari 7800/H/How to Create Custom 7800 Pacman Hacks! (MsPacTwn) (2015.05.18 18.44).a78 | `0cef9d5ffba662589501a4b15b6565be1132b959a512b736a342b7c63271d089` | NTSC | PASS | PASS |
| Atari 7800/H/How to Create Custom 7800 Pacman Hacks! (MsPacTwn) (2015.05.22 08.25).a78 | `ad009ca748078cbed04591472d6c142416000c0a6e5f101b47d4cd985d0f5c74` | NTSC | PASS | PASS |
| Atari 7800/H/How to Create Custom 7800 Pacman Hacks! (MsPacTwn) (2015.05.22 15.04).a78 | `f75fde5b7bca002e19eb08c8c0a4a92fad982b6fd8b2bddd44efd20f6a40bf6b` | NTSC | PASS | PASS |
| Atari 7800/H/How to Create Custom 7800 Pacman Hacks! (MsPacTwn) (2015.05.22 18.16).a78 | `8a1967bcbf1c0b7ce68ce850e5cedd8974039d4983d85f47246e265cbd9df39e` | NTSC | PASS | PASS |
| Atari 7800/H/Humantron (Robotron - 2084 Hack)(2013).a78 | `6e4dc32f05c3297a1f7a8ce576f3f378233c171fe15bb06e40639f9fca671243` | NTSC | PASS | PASS |
| Atari 7800/H/HunterS (Picture Demo) (20170121).a78 | `134c61a1261deca6991cec1fa43b0a13158d437699593264e98d3659ef97c775` | NTSC | PASS | PASS |
| Atari 7800/I/I Cat - Dig Dug Invincible Hack w Harpoon (2013)(NTSC).a78 | `6163fd3d4e7227cd243b59c5ff68eecb98b66e894a3209ac2760d87f3f733e4e` | NTSC | PASS | PASS |
| Atari 7800/I/I Cat - Dig Dug Invincible Hack w Harpoon (2013)(PAL).a78 | `7d191f28452ef086be9897dba31f48655d30500ba557420a128d4d49238800c3` | NTSC | FAIL | PASS |
| Atari 7800/I/I Cat - Dig Dug Invincible Hack w-o Harpoon (2013)(NTSC).a78 | `c9e32af032479d1fb894c4beb5ff33311a701ee78dbf5e5715ee7aa5014137be` | NTSC | UNVERIFIED | PASS |
| Atari 7800/I/I Cat - Dig Dug Invincible Hack w-o Harpoon (2013)(PAL).a78 | `62f90a50bb2f8c5f6e6b9afaa5d7729e2fcb6949edf266c2252db5c92ff7a535` | NTSC | FAIL | PASS |
| Atari 7800/I/i_Cat (NTSC) (Harp) (Hack) (20130124).a78 | `b9b2768ad33294ed4de80eac7735a2012d82bcf7a78f5284b8cfb4f2890d64a6` | NTSC | PASS | PASS |
| Atari 7800/I/i_Cat (NTSC) (No Harp) (Hack) (20130124).a78 | `c023aebaf2de9900400ffaf69140edb3814bc7c382f977eb6fe85472d17abe9c` | NTSC | PASS | PASS |
| Atari 7800/I/i_Cat (PAL) (Harp) (Hack) (20130124).a78 | `c31750e6f03a73f866b766485e5e17f302513b278ae1758cf37b78b4ed55bc97` | PAL | PASS | PASS |
| Atari 7800/I/i_Cat (PAL) (No Harp) (Hack) (20130124).a78 | `b773917303c8263de9f93e0f3f8e7129b87e287b4d5b5a9b1c93cce72e986a97` | PAL | PASS | PASS |
| Atari 7800/I/Ikari Warriors (1989) (Atari) (PAL).a78 | `bf01c7da23159debde6101a0d4b7ee4b4b9a1a1ec134333f042c091ece917825` | PAL | PASS | PASS |
| Atari 7800/I/Ikari Warriors (1989) (Atari).a78 | `689af3b37afcb16a4f8f41112e10e1ab445e8196b1635349aebdb629c0d914cf` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission (1987) (Atari) (PAL).a78 | `8182464098af1a2595beecbea342d266fa025cd6f3832767cd52a0d42a1c8abf` | PAL | PASS | PASS |
| Atari 7800/I/Impossible Mission (1987) (Atari) [!].a78 | `b39424a901065f8e141b8d52e4f03265288b38c28af0cfca11341d041fa2ae70` | PAL | PASS | PASS |
| Atari 7800/I/Impossible Mission (1987) (Atari) [a1].a78 | `8a5a33b1e6656e2c67ac82d274eab343483fb0617edca3c62aa21b0a35479f4e` | PAL | PASS | PASS |
| Atari 7800/I/Impossible Mission (1987) (Atari) [f1] (NTSC).a78 | `cbc4d52eb147d8fc43f5a2cf881e683eb5e72c1396b9317b01db7e59cb602e1e` | NTSC | UNVERIFIED | PASS |
| Atari 7800/I/Impossible Mission (1987) (Atari) [f1].a78 | `5f6eed07841c66e3878a0a9d11899799a757677ff91bde563f0b362ce4acccfd` | PAL | PASS | PASS |
| Atari 7800/I/Impossible Mission (Blue Graphics Hack) (20160905).a78 | `aa9027cac4739d22257ee3672bcd336d66b8db116f74b8e40f63cf319c6b57cd` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission (C64 Graphics Hack) (20160905).a78 | `3d8be862d9689ca1c1d4071dc1f572560e45a42b647857046413db5b2f2c8d27` | NTSC | UNVERIFIED | PASS |
| Atari 7800/I/Impossible Mission (Green Graphics Hack) (20160905).a78 | `10c58a9b9c1635121fdda6ab9e7606bbc6a94dbe4a47a44509b8cb3ebf5bd70b` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission (New Graphics - C64).a78 | `d80accbb6920f20fcec5e8b39b3d0e021a6fd1744c343f720ee068bfcbe01d8e` | NTSC | UNVERIFIED | PASS |
| Atari 7800/I/Impossible Mission (New Graphics - GREEN).a78 | `fc8e94eff06ae6576535438964e72e46cb0766cc70c4f837c695f074eba5fdd2` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission (New Graphics - RED).a78 | `c218ca1c3af3d03bf7465405cd9d63b2302381d7f2bfa256bc4dd5fabddf516c` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission (New Graphics).a78 | `d697b1e9b5c994040e9a3e3a9639b55e0f51d08e61744adbd176853dc355defa` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission (NTSC) (Atari) (1987).a78 | `4a943ed2bfa103fd360d9cb2ed5a3c9928c37779c8011fff0c99be4c86cf75a6` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission (PAL) (Atari) (1987).a78 | `a8449d6230a5cf23bd977f7476c1bdea550939f84c472d30b07f8276e3183ffa` | PAL | PASS | PASS |
| Atari 7800/I/Impossible Mission (Red Graphics Hack) (20160905).a78 | `ee4e4df0302c038eba2d3636e612b2d0e781a5dbc3565bf2de9b5a52003a8247` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission (USA).a78 | `b104f2eabc3853a44c06dded01a42f4e3a53bb54c578c065ad75f3e9f1b9ffec` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission - Blue (Hack).a78 | `c82ce57a0e73f0945a74dbff5648a2d91e0ab64f72d9e7b3db4f1b6d1128a899` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission - C64 (Hack).a78 | `5abfd5b43f1e03537e0ea4e091132620e87069cb9f42fed419501c4510dda531` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission - Eyes Blue (Hack).a78 | `b9f33f34a3d8e1be6f85cbae59ade7db1be6a88b9385865f9e820b7d86fee347` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission - Eyes Green (Hack).a78 | `f4b947f6f9473a22a2fc8b44492a2d90b0e285ca66c33a19dde574afd24c2e4f` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission - Eyes Red (Hack).a78 | `05eb6d205fa5eed8a9ffd9425d0dc09047dbbef084bc18c55055ded08b7903d8` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission - Fixed New PDA (Hack).a78 | `8f40bccbb3a2d5737e2048e262e37fdcb506c16fe8d94b13be205fb3a09000c7` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission - Fixed New PDA - Alt Head (Hack).a78 | `bf13a5754d3de8e304f8904864ee301bfe3fbc56bd47d5b449eafc7015d02c0f` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission - Green (Hack).a78 | `6174952a6d6fb80d1ee278bc2b4e22b41cd662775b6872ef6f1d68b7110ca628` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission - More Hair (Hack).a78 | `8e80ba467b8bad8159d99ce4064385f51ec04f2643ceee617d74655eeb380e01` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission - More Hair - Small Chest (Hack).a78 | `022e478da90c88ba3eff5f37cf6bffdc07602fb8385fe57652fbfcb10001063f` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission - New Blue (Hack).a78 | `a14e89876c37de77f9549cf58ab3422829848da449a962c10acb3542df35b57b` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission - New Green (Hack).a78 | `ec3d5035477dc4fbf934072c73ef0111c03341f39da21d6c433dc9391b2268c0` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission - New Red (Hack).a78 | `48549ef98a128a2318cf92207a85e1c1c5607e04de455a9f68841d17a3868d5d` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission - New Win Blue (Hack) [a1].a78 | `235b6d56979658737807b140a5748bfc54af7cfa58f3ed1e08a05f882c1a3ef9` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission - New Win Blue (Hack).a78 | `e1d16d82999bd52cbe839067602db99ab8e1ae14de3d6155720907a2ba44d281` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission - New Win Green (Hack) [a1].a78 | `d193316e31c9faa060a2aa11652423df4dee97e193f6d2cfa1ab67b8d3f51a8b` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission - New Win Green (Hack).a78 | `40e34fe50fef86c2a109c8f002fd4b811ce32f7f3e2fb58119191910b9c9691f` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission - New Win Red (Hack) [a1].a78 | `c43eceda8c9c9daaf1ea8cda5dd59200950b5b745125a24637edecafdc2c79e2` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission - New Win Red (Hack).a78 | `e51ae47c724dd352d4b06c8f855dfc84ada543e9296e00575df9a005a4589ce2` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission - Red (Hack).a78 | `2052005c4f139fb8da024785e0447f42835ee99c8151dbc37559884e23b8fb99` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission - Small Chest (Hack).a78 | `1ed8ca85a62ef0410381a04b9b396b8a2531cfa7e2d9fa3f183c15901a833da6` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission - Stance Edit (Hack).a78 | `32dfabfb411f68de995321dcd2b0814061f315e121f1cacb27a7ad5f1bef0532` | NTSC | UNVERIFIED | PASS |
| Atari 7800/I/Impossible Mission - Win New (Hack).a78 | `42c411ee41160a51f126488282875b40ccf5751edafb80107da538197086bfb3` | NTSC | PASS | PASS |
| Atari 7800/I/Impossible Mission - Win New - Alt Head (Hack).a78 | `fffd4bdd3d4345b7199638d994a4233ffabed25c02894bec2a7365c6090b3ebd` | NTSC | PASS | PASS |
| Atari 7800/I/Inky (Hack) (20150530).a78 | `2dca66793e79414ea90472d81818f8ac09facc43d713d66706e10e7dcf0e8e21` | NTSC | FAIL | PASS |
| Atari 7800/I/International Karate Plus Demo (PD).a78 | `f724943c29b8ea6bc5b11d1552272b60d8b9dcd7ca1fb5d8683509693e7379bc` | NTSC | PASS | PASS |
| Atari 7800/I/Invisible Pac-Man (Hack).a78 | `e19abed5cf8266b42a551aaf905a4ad0120e6ebb8848c60aba4c9676db29808d` | NTSC | FAIL | PASS |
| Atari 7800/J/Java Ms. Pac-Man by Justin De Lucia (Hack) [a1].a78 | `05befa33a69227990670ac7bb62660f20d1a0416a3fcbcc341c4a719c698856d` | NTSC | PASS | PASS |
| Atari 7800/J/Java Ms. Pac-Man by Justin De Lucia (Hack).a78 | `9076560a64771839a1759c3bec13c4aae651a32cdb135458472ff57eba903642` | NTSC | FAIL | PASS |
| Atari 7800/J/Jinks (1989) (Atari) (PAL).a78 | `b80422d92a5272dd44a900650eb4e22fdf189628a94d9a5c7a33b30923d4ed3c` | PAL | PASS | PASS |
| Atari 7800/J/Jinks (1989) (Atari).a78 | `879877e88a71805c19a8ee84a33d3d2b1725952e2a50232391b2d650715bad12` | NTSC | PASS | PASS |
| Atari 7800/J/Jinks (NTSC) (Atari) (1989).a78 | `43a0eaf584be6ac325b7afd518872d3486ee5acf5e96e9cc81958d34b1ce02cb` | NTSC | PASS | PASS |
| Atari 7800/J/Jinks (PAL) (Atari) (1989).a78 | `8bb5062fa944679aa316f0c0e31a205bba28489fe3a815cd4024182f652a6e1c` | PAL | PASS | PASS |
| Atari 7800/J/Joust (1987) (Atari) (PAL).a78 | `7452f690a2098ebbfab523bae018562d2ed5ee9400f1c46b81581bd824cd914a` | PAL | PASS | PASS |
| Atari 7800/J/Joust (1987) (Atari).a78 | `4d935cad590587055bb784bff748ded4b6a10b3ac8dad83f0f7f15cc0f148ea5` | NTSC | PASS | PASS |
| Atari 7800/J/Joust (NTSC) (Atari) (1987).a78 | `ebddf47b2522f98275123ec19ae84a0b50b8bebbd4022257ed2cffd72885a459` | NTSC | PASS | PASS |
| Atari 7800/J/Joust X (Hack) (PAL).a78 | `b9f1b16bd62c1aaae0f25003170a66d0a1615edbfea8e7f10d1d2ebd248ab999` | PAL | PASS | PASS |
| Atari 7800/J/Joust X (Hack).a78 | `7fa3fe73a4701f97f7b470802abb45e85ffcb932621cdbdbbe607f71d2ffd843` | NTSC | PASS | PASS |
| Atari 7800/J/Jr Ms Pac (Hack) (20090705).a78 | `c0ef36eaada6f20e0c1b6eeea48d5edb56837c242163e74b7bd58e7c5fd0a03a` | NTSC | PASS | PASS |
| Atari 7800/J/Jr Pac-Man [NTSC] (20120924).a78 | `caaf0bedc7456e05466988cbbd1bb1b18d09c8425e76ceea4cb411db93c6bcc5` | NTSC | PASS | PASS |
| Atari 7800/J/Jr. Pac-Man 7800 by Bob DeCrescenzo (V20090401).a78 | `84ea2224df79742f164aaefad510ac7c450f9e85e6e080f73c94b3baf1911252` | NTSC | PASS | PASS |
| Atari 7800/J/Jr. Pac-Man 7800 by Bob DeCrescenzo (V20090411RC1).a78 | `2f65b6e241351f7083de8328a331a5f7de919e0fca440a29d323a56ba67fc8e4` | NTSC | PASS | PASS |
| Atari 7800/J/Jr. Pac-Man 7800 by Bob DeCrescenzo (V20090412RC2).a78 | `3dd0dc5bc20e853833f1f61e5f2b25f1e4d86e26c5910d4931a2489372ae8d53` | NTSC | PASS | PASS |
| Atari 7800/J/Jr. Pac-Man 7800 by Bob DeCrescenzo (V20090415RC3).a78 | `2474110c915c26398ac145994cc1b599e7bc964703e71e38c46be7ebc8323e0d` | NTSC | PASS | PASS |
| Atari 7800/J/Jr. Pac-Man 7800 by Bob DeCrescenzo (V20090416RC4).a78 | `d1e1c3b6d96cda84a2dbb291239c6f6b37214a1af2b1a254c5e62f832fba4992` | NTSC | PASS | PASS |
| Atari 7800/J/Jr. Pac-Man 7800 by Bob DeCrescenzo (V20090417).a78 | `5e42f5c27b56ab0eae6ef28bcb5c360ff922b93bb0b7654fbf29e57503425fb0` | NTSC | PASS | PASS |
| Atari 7800/J/Jr. Pac-Man 7800 by Bob DeCrescenzo (V20090417RC5).a78 | `3cf47aee1271066d248753fa71bafe16081b07ac50ea313033f0de93963e90ec` | NTSC | PASS | PASS |
| Atari 7800/J/Jr. Pac-Man 7800 by Bob DeCrescenzo (V20090419RC7).a78 | `aedafb9e01f33e13ae2730ed411c1c0c883623fbf9ed2ebac571806a43be2458` | NTSC | PASS | PASS |
| Atari 7800/J/Jr. Pac-Man 7800 by Bob DeCrescenzo (V20090501).a78 | `8e1e691023987975e2cd08e0b2d7fcea39066b33733847047eebf374acbf0a88` | NTSC | PASS | PASS |
| Atari 7800/J/Jr. Pac-Man 7800 by Bob DeCrescenzo (V20090924).a78 | `5e93421bd879c3745c0c53463fae21819d2d8fe7d57cf283b4895073810d2003` | NTSC | PASS | PASS |
| Atari 7800/J/Jr. Pac-Man 7800 by Bob DeCrescenzo (V200xxxxx) [a1].a78 | `aa3b3d7081f4b1664cf77b5ab7ec2a6d68f891f210774f1801063a633878ca9a` | NTSC | PASS | PASS |
| Atari 7800/J/Jr. Pac-Man 7800 by Bob DeCrescenzo (V200xxxxx) [a2].a78 | `3212a819caf9d3fc95bdd9d8b7a88b999a49d465f9a0bb5a6ca91e99bdfef263` | NTSC | PASS | PASS |
| Atari 7800/J/Jr. Pac-Man 7800 by Bob DeCrescenzo (V200xxxxx) [a3].a78 | `21de7ea99895d5f2d51d41989f8c33e236289778fb286c555b48fa1cde26839e` | NTSC | PASS | PASS |
| Atari 7800/J/Jr. Pac-Man 7800 by Bob DeCrescenzo (V200xxxxx) [a4].a78 | `fbf0d5e1e88531abaac3511c566b08ea4de3ee650bd5cf4025d8b090d48df812` | NTSC | PASS | PASS |
| Atari 7800/J/Jr. Pac-Man 7800 by Bob DeCrescenzo (V200xxxxx) [t1] (Fast).a78 | `d73fe4c93db20e193b7e04a01d5b559081ae4f015720e8720c61ff1552be0bd9` | NTSC | PASS | PASS |
| Atari 7800/J/Jr. Pac-Man 7800 by Bob DeCrescenzo (V20120924PAL).a78 | `8de752ba5e91c32b32fba3d3e6bb6d953c389c779291ead57f7c655cdd9426fa` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/J/Jr. Pac-Man 7800 by Bob DeCrescenzo (V20190401update).a78 | `72ba6be6830b652fbfca926897159ea15a1f86b525f635e9ec9d54ff22fe0266` | NTSC | PASS | PASS |
| Atari 7800/J/Jr. Pac-Man 7800 by Bob DeCrescenzo (VWIP8).a78 | `79504b70032b2ab87aadc7ba4e50fcc1efaa75669a520072c4149eed48eca0fc` | NTSC | PASS | PASS |
| Atari 7800/K/Karateka (1987) (Atari) (PAL).a78 | `402413356f60a0da10d0992a6a6ee81d69203567f3b436b1b53f564000eb80e7` | PAL | UNVERIFIED | UNVERIFIED |
| Atari 7800/K/Karateka (1987) (Atari).a78 | `8d1d463559d295dd6e7dc27d369f5a45f9d8d9b7ab84ad12bde7c26696353ecc` | NTSC | PASS | PASS |
| Atari 7800/K/Karateka (NTSC) (Atari) (1987).a78 | `af79a9778be86a931f2325b4515fdb1a30deb63a8e6a4b4e0241700053517d20` | NTSC | PASS | PASS |
| Atari 7800/K/Karateka (PAL) (Atari) (1987).a78 | `5ef7de2ff005218e9b73a2d7011610837ad48c4fb81ad44f9ac2899999d6175a` | PAL | UNVERIFIED | UNVERIFIED |
| Atari 7800/K/KC Munchkin (20140408).a78 | `d46992fb6a6a1b7a6c3fe01757b7ce9f5e3fcc67e3269db3a046fa9220c56738` | NTSC | PASS | PASS |
| Atari 7800/K/KC Munchkin (Alt Movement) (20170409).a78 | `8b81718c08e5f292c24648a021c02bdd86f1549a266d0c7fdfa83b265a4bf712` | NTSC | PASS | PASS |
| Atari 7800/K/KDEMO by Ken Siders (V20021013) (PD).a78 | `eea20f62be525288c4622ace39cf5a38e8b2f72266b64ac9100c3c4cd69c580e` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/K/Kessel Attack (Hack) (20080904).a78 | `4d9bc39ea9cc0c3b83fc799e912181b9dabe58a40c7be6464f5732ac92cb14d3` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/K/Klax (1992) (Atari) (Prototype) [a1].a78 | `b6562724626c66a24ee53bfdcb58970585b079f07334cdfa9be3cea2ace4a646` | NTSC | FAIL | UNVERIFIED |
| Atari 7800/K/Klax (1992) (Atari) (Prototype) [f1].a78 | `1e38ade22af6f48be99796643c373e02c3739cdec8c8ba2ec3b8e254a2257344` | NTSC | PASS | PASS |
| Atari 7800/K/Klax (1992) (Atari) (Prototype).a78 | `79c8310317755b76fad69c9120e70152537249a0c76efda0b466a40ec4d25222` | NTSC | PASS | PASS |
| Atari 7800/K/Klax (19xx)(Atari)(NTSC)(Prototype)(Fixed).a78 | `1ebfc92abd592853d3d861a853e37e951ffbfab71c527f410a15a1520ded2716` | NTSC | PASS | PASS |
| Atari 7800/K/Klax - Impossible Level 1 (Hack).a78 | `315a641e080553e9e053e10edc770cb02b39fd4038e76f592531b20f20bdd51b` | NTSC | PASS | PASS |
| Atari 7800/K/Klax - Impossible Level 2 (Hack).a78 | `d5b5a13075ba6d46e1f1c847d17a6a8aab55d17d4f31ec74a34191366a4dcb91` | NTSC | PASS | PASS |
| Atari 7800/K/Klax - Impossible Level 3 (Hack).a78 | `ece06540d6b75a746d30ba3fda5748115f03d1f75cf1e1692f731f662aa5f656` | NTSC | PASS | PASS |
| Atari 7800/K/knight_rider.bas20130222.a78 | `8fddaf907d38b9624be1deb25aeb939701708af8bfb61ee191a8605f8eee1c93` | NTSC | PASS | PASS |
| Atari 7800/K/knight_rider.bas20160214.a78 | `a87a1eadf60de84d9a75d9bab93b0b0a89831973508e305566cf98d53d74a8ef` | NTSC | PASS | PASS |
| Atari 7800/K/knight_rider.bas20160216.a78 | `15e62aeda647b89323116135564f5f9c474f5a1da5cb8d9ec35dbdefd001936d` | NTSC | PASS | PASS |
| Atari 7800/K/knight_rider.bas20160223.a78 | `28e68d13bbf87b488992ac38cc5ec07efbe8671c797cdf4a33746db38362d491` | NTSC | PASS | PASS |
| Atari 7800/K/knight_rider.bas20160229.a78 | `515a2b2fd860737481ee14ed3fdc320112e92f8a8f01caebc05b7ea548a98c4c` | NTSC | PASS | PASS |
| Atari 7800/K/knight_rider.bas20160301.a78 | `f99d6a3846dac276527efb5894552f3b71dbc662468e9f128b8e9b174497edfa` | NTSC | PASS | PASS |
| Atari 7800/K/knight_rider.bas20160306.a78 | `3bf35a3d95fe3ee5a8fdd6df3636a9a0d4949655f3674710357097154b4c6e4b` | NTSC | PASS | PASS |
| Atari 7800/K/knight_rider.bas20160313.a78 | `7884297c5e4811faac2cf3839db7aa5b888603d03b15ce398ee4b71e8b511d87` | NTSC | PASS | PASS |
| Atari 7800/K/knight_rider.bas20160314.a78 | `0ac3df2326276cbd0eb97b3d2b3215719c1e38228db6682ef80b03b9f76126be` | NTSC | PASS | PASS |
| Atari 7800/K/knight_rider.bas20160318.a78 | `e337499c896602cc36d5dc1a0d41c23eda10ec2e94afa39c034c174f8da77602` | NTSC | PASS | PASS |
| Atari 7800/K/Kung Fu Master (1989) (Absolute) (PAL).a78 | `f5651bbb0db03708efb7c32ab1245b3a114d22030dad66e46f3036fb92dc0593` | PAL | PASS | PASS |
| Atari 7800/K/Kung Fu Master (1989) (Absolute) [!].a78 | `5dcd515e48cce6d8f46ae46efd129bb9ff0b64780162c7851e0df0e75c0f4309` | NTSC | PASS | PASS |
| Atari 7800/K/Kung-Fu Master (Graphics Hack) (RC2) (20160905).a78 | `e80ba60bfefc197e9854a0b61441e2b0bd7883437badeed99542368f8255057d` | NTSC | PASS | PASS |
| Atari 7800/K/Kung-Fu Master (RC2).a78 | `999d359e5275b2f144d000b3092e33f8b1115839bbe1e28f4dfc9b5e13dd7107` | NTSC | PASS | PASS |
| Atari 7800/K/Kung-Fu Master (V20130113) (Hack).a78 | `9a9679c0a15a6886a6aae1d424979eacb5e6812204dc67135fceb983297121d0` | NTSC | PASS | PASS |
| Atari 7800/K/Kung-Fu Master (V20130116) (Hack).a78 | `ee86cb9415a471deebb3835c20d085fa920b045be0c00809b9b14efc2ee06e0e` | NTSC | PASS | PASS |
| Atari 7800/K/Kung-Fu Master (V20130622) (Hack).a78 | `c8431d54f7d0745d5bd6fde2cfb7e06ee3ed42644d45676551343c144bc0dfc4` | NTSC | PASS | PASS |
| Atari 7800/K/Kung-Fu Master - Edited (Hack).a78 | `48d75f9309bc4344ef6ddde330fe3f687ee177a979270d173f666951f1c99fe6` | NTSC | PASS | PASS |
| Atari 7800/K/Kung-Fu Master - New Sprites (Hack).a78 | `bff2d8f6d4016b4d11b9384efa4a25d984838d2090f2424552ec23e4ee79c315` | NTSC | PASS | PASS |
| Atari 7800/L/Ladders 2 Demo (V20091123) (PD).a78 | `f7080eb132cd53a49109dc49b10cacfa3d807d7cd784305dcdafb2322eb7613a` | PAL | PASS | PASS |
| Atari 7800/L/Ladders 3 Demo (V20091123) (PD).a78 | `456c8e8d29a06ea2247b708a1fb4b561b354d848b0b828bdb254d9f65c06038e` | PAL | PASS | PASS |
| Atari 7800/L/Ladders Demo (V20091121) (PD).a78 | `05e08ed42e424ebc7c6b6c666f6b846c03b3f7855524da5dd6249e500e7d8ae2` | PAL | PASS | PASS |
| Atari 7800/L/Le Siti (NTSC) (Hack) (20150919).a78 | `6d6a18e947fdf9b13676d7485fd7943cbc3da12b4036142bc2a9cbb2e086e9d4` | NTSC | PASS | PASS |
| Atari 7800/L/Le Siti (PAL) (Hack) (20150919).a78 | `3681e65036eaccb5b739a17cbc1f1b33f6e89c26c219d1d536cc3620de546246` | PAL | PASS | PASS |
| Atari 7800/L/Le_Siti_NTSC_09132015_32K.a78 | `4d1c2cfcc47819c7d4c4f6b11626107d33768e4675ca8909ecbb96618e4051f1` | NTSC | PASS | PASS |
| Atari 7800/L/Le_Siti_PAL_09132015_32K.a78 | `d175a2e7da5a1b567412cf270d62cdfe41c1cc2b8ec147080a565482a9c7eee8` | NTSC (unknown header) | FAIL | PASS |
| Atari 7800/L/Lores Kernel Test 7800 (PD).a78 | `644c731cf8a5723688ce5b51c0d9e7c43d4df1920927a55ba9d31f01d48ecbfd` | NTSC | UNVERIFIED | PASS |
| Atari 7800/M/Mario Bros (Mario Right Hack) (v11).a78 | `34628ed75c7b4b361af4f155e690ff3660ef3344bc51c0b847ed59cca5082005` | NTSC | PASS | PASS |
| Atari 7800/M/Mario Bros (NTSC) (Atari) (1988).a78 | `2ef0ce1dab114f223896746f5c0c7a8130eae2fcdf12b0f05416d4442e32788d` | NTSC | PASS | PASS |
| Atari 7800/M/Mario Bros (Sprite Hack v4) (20160306).a78 | `a4ef91d1fbb23249e009ce9b37f7d4eeb5ed4050f26f37ec30c939d1df5d7e85` | NTSC | PASS | PASS |
| Atari 7800/M/Mario Bros - Game Over (Sound Demo) (20140418).a78 | `92df142c9652bb66fe631f8daa032bf8efbbd4d694139d82ae0a3ce4f392d0c9` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/Mario Bros - Level Start (Sound Demo) (20140418).a78 | `261a4af3079387bdf2002a2a07f4c59039e39c595b249921f01aef2775f70e6c` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/Mario Bros - Shell Creeper Intro (Sound Demo) (20140418).a78 | `ccec55d9d8f4359e3e6aa42b7855ea82594415239532d18f9a4b1f6243bd8198` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/Mario Bros - Title (Sound Demo) (20140418).a78 | `d3f3cb06e7bfeaf92b3584d66dc02e0a2fbcef48051b75e0f7a3f444ae226e62` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/Mario Bros 256 (NTSC) (Hack) (20131217).a78 | `7cf0d337d328fcc3b9efa12a8cbe22dd1122d7d650ebe6e81db8b84ef1b3c6e9` | NTSC | PASS | PASS |
| Atari 7800/M/Mario Bros 98 (NTSC) (Hack) (20131217).a78 | `ff6c0ee4a2eefd2e582aa3ada5f40b221e32443cb253134becedb681da0b5c02` | NTSC | PASS | PASS |
| Atari 7800/M/Mario Brothers (1988) (Atari) (PAL).a78 | `26ff7f0f5762a637ed4a583cff63f9fbc3922feae7aa54d1d33113f5fd64da4f` | PAL | PASS | PASS |
| Atari 7800/M/Mario Brothers (1988) (Atari).a78 | `5e2c64287856dfc79102e5fbfd4ec6bd98db271ddcc8e39767da865e82870be4` | NTSC | PASS | PASS |
| Atari 7800/M/mario-coinbonus.a78 | `2357e1d119470ef7f450c486ffa07975e3d0736aeb678e362a34a55067c87701` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-coincount.a78 | `be1577758f22397ed0cbbcb62679175f0ed3b8bd5cb67d2c523e3c217e45e4d1` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-coindrop.a78 | `b43256ecd390011989f24e018a3d68e1c41ed2281e53a646260dbd8e02f08e5c` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-coingrab.a78 | `2a9a6eeaa5711ce5bea079028a780a60d0a257c88bb30c67c5677ae383d898bb` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-cointimer.a78 | `0f47599ad539bb64930fe6b0668d33ea03b700ebcc60a2282ba8b91684dacf09` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-crabdrop.a78 | `5eb1107bc29fdf98220f88253af4a17593ebc621e22dc99076ef53e79bd0b077` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-death.a78 | `d07b58c9b1ff9ca0d971e8916b186bd10df44a67ea31a517af50835ac091eca9` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-extralife.a78 | `bc053caa787efbfe36c3680bf31dc03996943211285fb2f3dd020517181e2670` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-fireball-vanish.a78 | `715a4ad0221db5cf3a1f821eeba4c79b613856722877c446eca1cabfc45fd3f5` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-fireball.a78 | `70b803171c35476acb18c9dbbb85e97eb531b1657f01a0243ebd06d5cfc8aaa0` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-flipenemy.a78 | `9f31d5352ea655bef19073c19e74498fee01a2fb5f3a362910481adc80a88048` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-flydrop.a78 | `a9f0704a8b86722ea3a2fd8d3cb55d6906c55dcea68b3fe3fdcdd3205d185c28` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-gameover.a78 | `037c3ded2bfa57d6e2d498209c4032583d9edf3075cd1f47f88cb5a8e50ed3a2` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-hitenemy.a78 | `7e7ab8a5bf7d7ed6acd063942a7b6b79a747c6aa7ca929bf1c192e2f2108215e` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-icefreeze.a78 | `d0666eff6e75bc241efb441d4df5ccafd6c6bdba5a208439b8fd0102b278286b` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-icicledrop.a78 | `2589e76baea1dd28b8b77b93794f8768296a593ff9440b818f36f7e0dfb7cb10` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-jump.a78 | `77671ce95d61d3d8456b5449a471ae768f5a7f764ec65d9e12e7133e6b4d4265` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-kick.a78 | `08baeea733086f9e38b3a8792af36fa676b46ace2a00b144c155cbc8d0fa4cf8` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-kickfinal.a78 | `4a1b1ed1c2823148889982fcfba075269e9e02df8a55e2c64b29940beaa2c82a` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-levelstart.a78 | `6e9adf8a662cd42fa82d6ee0b96e2a28c5d8edc1dc6f1d4a3b94f817a03aa5c6` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-liferestart.a78 | `a2e7d3405e926563e92a28b564a4b03bb60e0fc4e178b272d9259f081846665c` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-powblock.a78 | `e58e50c09b63ee646ea8d78349b63600a2711b5c9b4e02742598100f055aa60e` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-second-intermission.a78 | `27f3c1f9a0826c86c1aafef54350d21dfc8260187514804dc750e44fd73d3cb4` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-shellcreeper-intro.a78 | `b3fc036febef001a3dc72db2f8add9e06f3555a9556cbe2eaee128eca829087f` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-slipice-emerge.a78 | `3161c9bc3c06bb7454a652063c274953dbe0a3a8531e1a19bdbad31385f35415` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-splash.a78 | `1c20c63154b20b7c2eeeb00dca2ae4b28d27e6e9165a28b030da7cc81b200b3a` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-stop.a78 | `466d511c3cbc3f08f830e3191f7ce1f58fd52bc772d85a5435c5c2f4c0cec0dd` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-title.a78 | `dacf9a1c36a9ab18abc12ee3d6635b0272308bd329df804d234f138b31e6ddf8` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-turtle-drop.a78 | `8172b630f9396854355fb4664145fb083e4334e12051e55f17f48ebd5ac9e179` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-walk1.a78 | `b31fd75c46cfa10b73920bd92188b8b20afde5f3c6e827caeed3b64bf6caeee5` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/mario-walk2.a78 | `24ca98777df58706417350cf0ad67182a94f99894fbc083c20aa061e530a953f` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/Mariobros_7800_Arcade.a78 | `ee29e25349196e1a9b505be1570d57e579bafc5a0146209d7cd383173f1aae0a` | NTSC | PASS | PASS |
| Atari 7800/M/Mastersoft Munch (Hack) (20130420).a78 | `3130ce6433e1b61823f6a141a424330c36700bc834223a9cfffa137f71d9e962` | NTSC | PASS | PASS |
| Atari 7800/M/Mastersoft Munch - Pac-Man Hack (2013).a78 | `e4e307fc224a0f0d79d2fc5203ac4be86e750b867da3b8ad1cb3c6a376ed6296` | NTSC | PASS | PASS |
| Atari 7800/M/Mat Mania Challenge (1989) (Atari) (PAL).a78 | `2517da952a700730bb0c5e187d27982743a520ab899623ce769f5be76973ee56` | PAL | PASS | PASS |
| Atari 7800/M/Mat Mania Challenge (1989) (Atari).a78 | `f3f12e4feec0fcf6129da83fdd787d3acd08dcd71d6261f7aca59161da303dc7` | NTSC | PASS | PASS |
| Atari 7800/M/Mean 18 Golf (1988) (Atari) (PAL).a78 | `05edbbb09a7bfb7117b5851cccab5d02b4cb7c68779a3c735d6df50b034e2eff` | PAL | PASS | PASS |
| Atari 7800/M/Mean 18 Golf (1988) (Atari) [!].a78 | `5c19afff97b64aec947e40753b1e629037ff660b98588ac8251fbdb8f22c4f0d` | NTSC | PASS | PASS |
| Atari 7800/M/Meltdown (1990) (Atari) (PAL).a78 | `4d9a8ee9cce22494f4a53969720520c5880da4322f7abc29c19e5f4a09a08c1f` | PAL | PASS | PASS |
| Atari 7800/M/Meltdown (1990) (Atari).a78 | `c368c0682b2030480d9b713244b4ab96d650571d779c2d0e7d6dcd99c48c7fd4` | NTSC | PASS | PASS |
| Atari 7800/M/Meltdown (NTSC) (Atari) (1990).a78 | `8f9f673af952bafe77d30849bd7eba51b0f899148f936d3995f42edf6fdc62ba` | NTSC | PASS | PASS |
| Atari 7800/M/Meltdown (PAL) (Atari) (1990).a78 | `8d031e1eb8af86f0ad2e2cff07685ccc0f3befdc93123c3e3713ec8db0c66671` | PAL | PASS | PASS |
| Atari 7800/M/Merry Christmas 2012 e-card (v1_10F) (20121227).a78 | `37560495044d3e478fb0bf269bab1e6cad5df05ba225a931a826b2d13e4fc035` | NTSC | PASS | PASS |
| Atari 7800/M/Mestor and Polax (Pac-Man Hack).a78 | `0486aa0f4bfe649d168b050deb5452c0a6753e79a6902fa88dbc20e33fa85ab6` | NTSC | PASS | PASS |
| Atari 7800/M/Meteor Bath (RC2) (NTSC) (Hack) (20131213).a78 | `1563d6ac7a4f3a3a9c31975a99e309277fb11d6d8fe668ead55feeb15622303d` | NTSC | PASS | PASS |
| Atari 7800/M/Meteor Bath rc2 16K (2013-12-12).a78 | `b7d8ce25c41f6e7461c9d79e0566372081e3c5ada9681d59445c86a1b4aceaad` | NTSC | PASS | PASS |
| Atari 7800/M/Meteor Shower (NTSC) (20120218).a78 | `252c943de28607bdb51fd9e84e6ae43c0b637aeadb9ddbecea240af55fc2e286` | NTSC | PASS | PASS |
| Atari 7800/M/Meteor Shower (PAL) (20120218).a78 | `47473ef812d4e94a9491882084895251bafc6276ac7c7c8089dc668e4c6126ae` | PAL | PASS | PASS |
| Atari 7800/M/Meteor Shower by Bob DeCrescenzo (V2001xxxx).a78 | `1050e1793ce93ae4e0edc1334b2373b9ea797015fc5f5d9085fbd008de6f81dc` | NTSC | PASS | PASS |
| Atari 7800/M/Meteor Shower by Bob DeCrescenzo (V20110520).a78 | `d471c881ce833ac7eefb621d45a7ea1d464a8173888e5fc235e92420cb583d98` | NTSC | PASS | PASS |
| Atari 7800/M/Meteor Shower by Bob DeCrescenzo (V20110521).a78 | `c428176ebe9c86a4443f4ad081f2f46ae6e6a0da0e3870d0d8f6e47d62b7e063` | NTSC | PASS | PASS |
| Atari 7800/M/Meteor Shower by Bob DeCrescenzo (V20110522).a78 | `bc9c7e054522b49fe55055488455f7347b66faa703f430600c79e3ef020c554e` | NTSC | PASS | PASS |
| Atari 7800/M/Meteor Shower by Bob DeCrescenzo (V20110522_PAL).a78 | `a0a36ce5fb5286d47581bb18982e603039d281dfe06064546047038512ce2d91` | PAL | PASS | PASS |
| Atari 7800/M/Meteor Shower by Bob DeCrescenzo (V20110523).a78 | `ed15747fd5633572a0fd97737d92efffb8e6994da20fbb3f2e07fa93c4ec4ac9` | NTSC | PASS | PASS |
| Atari 7800/M/Meteor Shower by Bob DeCrescenzo (V20110523_PAL).a78 | `8924b9afd0d5fd0dd83f87d7f438e63a5eb731ce73a42a0957de1f336d9442f3` | PAL | PASS | PASS |
| Atari 7800/M/Meteor Shower by Bob DeCrescenzo (V20110524).a78 | `a8154c3d6305c0107905d1169f9e27b61a5fb1542e65afb54be99df5b70857c0` | NTSC | PASS | PASS |
| Atari 7800/M/Meteor Shower by Bob DeCrescenzo (V20110524_PAL).a78 | `e30ada7c761e60df5e49d0a881378c18e359f1f1ea7d0c4e717d1ead423a7d48` | PAL | PASS | PASS |
| Atari 7800/M/Meteor Shower by Bob DeCrescenzo (V20110525).a78 | `0284c205946e9d1db74e0338185910a1a066864a514aa200a296251289ecfcb4` | NTSC | PASS | PASS |
| Atari 7800/M/Meteor Shower by Bob DeCrescenzo (V20110525_PAL).a78 | `1fed8a3aa54687c723e982d7224932a76345969867f76cf18878aadc3d585b72` | PAL | PASS | PASS |
| Atari 7800/M/Meteor Shower by Bob DeCrescenzo (V20110527_final).a78 | `ed3c8a88ea4177f3b88f1a757875ae71351e9949ba3179840d1207889a99a0b5` | NTSC | PASS | PASS |
| Atari 7800/M/Meteor Shower by Bob DeCrescenzo (V20110527_final_PAL).a78 | `f4e5947fbc1f75d0c136aa829dcb2e7ccd9ed00dc49b6371abb134baa1847676` | PAL | PASS | PASS |
| Atari 7800/M/Meteor Shower by Bob DeCrescenzo (V2011xxxx_PAL).a78 | `453cad34688ff323400a318a76a2082b6d04534a9a1f06717232221d7eeaf15e` | PAL | PASS | PASS |
| Atari 7800/M/Midnight Mutants (1990) (Atari) (PAL).a78 | `8dc7d08eeea9e7a3d5f4fa6f39f77e90f92437bb3ea702bffae63687ea3c787a` | PAL | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/Midnight Mutants (1990) (Atari) (Prototype).a78 | `c9c4f5eb03f46d1fa6597da059cc771502ab27c75fe6035f64c51e4b5bc3fd75` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/Midnight Mutants (1990) (Atari).a78 | `471479b0521d120c0f899c61510b028b4717dd1b09796defa3fef0d3bb4c59d8` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/Midnight Mutants (NTSC) (Atari) (1990).a78 | `ad395b75bedaeb5334073b4464a4e6ee75a003ac0bc452f32a6d9461bcc6fe14` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/Midnight Mutants (PAL) (Atari) (1990).a78 | `091e076bcf44d99e2a7c2d0c328b778d5ce3bdc8669e4ce9ed5a71542f0644a2` | PAL | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/Millipede (NTSC) (Hack) (20150405).a78 | `603d3e6a70db0a601ed12d2b6e1336b8013eaecc15531d54295830a16808b688` | NTSC | PASS | PASS |
| Atari 7800/M/Millipede (TBall) (NTSC) (Hack) (20150405).a78 | `a8d886c161906b9c54e75a9a5a5e221839acaac598b181bbc39aff57683f1973` | NTSC | PASS | PASS |
| Atari 7800/M/Millipede_NTSC_32K.a78 | `95778dd8fb34013c31f243a5bed03f256b2d535fa645cde54cf4cb4bae173fb0` | NTSC | PASS | PASS |
| Atari 7800/M/Minipede (NTSC) (Hack) (20150808).a78 | `6fb01a01be643500a38f6be0ddf66f7e40e7bed726da76af745d4a0b70932f83` | NTSC | PASS | PASS |
| Atari 7800/M/Minipede (PAL) (Hack) (20150808).a78 | `8d9312a5ad326ac0c2b5e27ed6f3c5f63f766016ef3374970a95c31dd6bb4d71` | PAL | PASS | PASS |
| Atari 7800/M/Minipede (TBall) (Hack) (20150808).a78 | `d5775079e3ee4fe5b39d2a11c64207df432e1f94e91ee036eee52486edfe8db7` | NTSC | PASS | PASS |
| Atari 7800/M/Minipede_EZR_NTSC_16K.a78 | `b7b9663ba0d94557a2343d71570e3cd38e135721a1f6cdc34adf4a4462b36cbd` | NTSC | PASS | PASS |
| Atari 7800/M/Minipede_EZR_PAL_16K.a78 | `45bbdf9b25d69198ed3f3ecaf9e78ae0f9d0933c007a3b97feba948ee5b89511` | PAL | PASS | PASS |
| Atari 7800/M/Minipede_EZR_TBALL_16K.a78 | `d43fbf3d476419bf761baa707e993957c94786bb8180c0bff082d40e87a623db` | NTSC | PASS | PASS |
| Atari 7800/M/Miss Pac Attack by Bob DeCrescenzo (Final Version for HSC) (Hack).a78 | `fbcf3c0957aee293de3df6c9ff87160afba96b7a27441ec47afe6de14007baba` | NTSC | PASS | PASS |
| Atari 7800/M/Miss Pac Attack by Bob DeCrescenzo (Final Version) (Hack).a78 | `9f4fdb7b8f912652832de57d2b984cdc9a608cc1bbfcf11d1761a67d6f1d2b78` | NTSC | PASS | PASS |
| Atari 7800/M/Miss Pac Attack by Bob DeCrescenzo (Hack) [t1] (Fast).a78 | `d45205795ae6b7df808095029f344af9664fca6abe36effd6fc0edabacc5ade9` | NTSC | PASS | PASS |
| Atari 7800/M/Miss Pac Attack by Bob DeCrescenzo (V20050527) (Hack).a78 | `51f5a2045b56008eec1b5f449bdd4b763552057261c4f9d8eb419a0416e5748a` | NTSC | PASS | PASS |
| Atari 7800/M/Miss Pac Attack by Bob DeCrescenzo (V20050527_new) (Hack).a78 | `015d0bdc09c1c1a9ad99216138f062fc3edb831c7b4a3aab5a1f018b01d5f8be` | NTSC | PASS | PASS |
| Atari 7800/M/Miss Pac Attack by Bob DeCrescenzo (V20050927) (Hack) [t1] (Fast).a78 | `36e208072b04f3a5b539b8a85bd695a1daec69b1cc6e6d46f0dbc3a896fbb083` | NTSC | PASS | PASS |
| Atari 7800/M/Missing in Action (Prototype-NTSC) (TNT Games).a78 | `6dbc6b00454da4f229e9a8b7252ae16ae37df5f306cdf00ac3ce2eaa37dce43c` | NTSC | PASS | PASS |
| Atari 7800/M/Mister Purple Pants (Demo) (20091107).a78 | `58f29a0d9cfc1dd02065d6fd6ddc11c6790e8d588859a5e390ac1dcd284dc3af` | NTSC | PASS | PASS |
| Atari 7800/M/Moon Crest B (NTSC) (Hack) (20131125).a78 | `981b2f3bd93ce660107cf2cfc7dce7ca3788dedde17dfa2231948143dabb3814` | NTSC | PASS | PASS |
| Atari 7800/M/Moon Crest B (PAL) (Hack) (20131125).a78 | `019989118f891e8d975f80ed644cfae4a243003c4d14c72302c2ec0f27526619` | PAL | PASS | PASS |
| Atari 7800/M/Moon Cresta (NTSC) (20111113).a78 | `c313b54962ac5aa284f8237fc502506156ac3bb4c7a5f0f98c39ca84dd6eef5b` | NTSC | PASS | PASS |
| Atari 7800/M/Moon Cresta (PAL) (20111113).a78 | `e0074eacb000f402790a735540298562f3c24a092a019a7242003d376b108328` | PAL | PASS | PASS |
| Atari 7800/M/Moon Cresta by Bob DeCrescenzo (V20110726).a78 | `655778c9c6daf9d99ed1fb1d6580999a275d2a802d1dd5f5c2947490fb5b6c07` | NTSC | UNVERIFIED | PASS |
| Atari 7800/M/Moon Cresta by Bob DeCrescenzo (V20110827).a78 | `3913f8980bcf4813490a0a5331637c4ab1b289a96ffa5ce4ccb3f3faf7a07c0f` | NTSC | UNVERIFIED | PASS |
| Atari 7800/M/Moon Cresta by Bob DeCrescenzo (V20110903).a78 | `edf3227fa26ff97f3577c970cc954690e4d98a47f602ae8eb2e6646a8459d08a` | NTSC | UNVERIFIED | PASS |
| Atari 7800/M/Moon Cresta by Bob DeCrescenzo (V20110903_PAL).a78 | `b7a10aad455e984fdaaf6749be794deb360231eb6d554ef7cf9ac87e547fb3e0` | PAL | PASS | PASS |
| Atari 7800/M/Moon Cresta by Bob DeCrescenzo (V20110910).a78 | `4abd1a086b8ea067dec31eebfbb6eb179677a67d78399ebbe3bd3706f8337229` | NTSC | PASS | PASS |
| Atari 7800/M/Moon Cresta by Bob DeCrescenzo (V20110910_PAL).a78 | `8b2012c2c8e79cc13e58e4a9a48d00db8799b4a163fcaeb0c6d0979beb2b4ff6` | PAL | PASS | PASS |
| Atari 7800/M/Moon Cresta by Bob DeCrescenzo (V20110914).a78 | `5598fc389d2a146429e980f2a8c9ee2fefb12692c862ef3cde52ca54d36a4ade` | NTSC | PASS | PASS |
| Atari 7800/M/Moon Cresta by Bob DeCrescenzo (V20110914_PAL).a78 | `67c6dbf833e95759763857a3b1b0b90846da69747edb8d5328a24526ee0fae12` | PAL | PASS | PASS |
| Atari 7800/M/Moon Cresta by Bob DeCrescenzo (V20111006).a78 | `d137e62c1ce9bc04e9b75c83a4a2826a17c06f44cdc878ea0f0c19f39e6b0f6a` | NTSC | PASS | PASS |
| Atari 7800/M/Moon Cresta by Bob DeCrescenzo (V20111006_PAL).a78 | `e5a4eb1bbe7c3367894b71339fb1fd64d86ec3d5a5ba495001f545c43d8ba1e5` | PAL | PASS | PASS |
| Atari 7800/M/Moon Cresta by Bob DeCrescenzo (V20111006updated).a78 | `015d8aa832a906a62bd8618909e983704e2742bf7d8aed868e95596aa26a40dc` | NTSC | PASS | PASS |
| Atari 7800/M/Moon Cresta by Bob DeCrescenzo (V20111010RC1).a78 | `fb48c30df84acb083bfdaed1495749f9b9b38961941283a84203406e9d709c58` | NTSC | PASS | PASS |
| Atari 7800/M/Moon Cresta by Bob DeCrescenzo (V20111010RC1_PAL).a78 | `0ed68f7354547dd48277598e1ff8d47f56f69a771f3c706a377c4a6e911c4d57` | PAL | PASS | PASS |
| Atari 7800/M/Moon Cresta by Bob DeCrescenzo (V20111010RC3).a78 | `e41b4f763ad6cd844a6c3342979b320bfe89bc375133a53b84562e0052daaf4f` | NTSC | PASS | PASS |
| Atari 7800/M/Moon Cresta by Bob DeCrescenzo (V20111010RC3_PAL).a78 | `133990a17d08d27913ff17744b71fe2600f8d985e355f48471d53189eefbd39b` | PAL | PASS | PASS |
| Atari 7800/M/Moon Cresta by Bob DeCrescenzo (V20111011RC4).a78 | `273a431e8df09101a21c9e6e4b38c8ffd2fe334770e9d6f64cc605ccf629f22c` | NTSC | PASS | PASS |
| Atari 7800/M/Moon Cresta by Bob DeCrescenzo (V20111011RC4_PAL).a78 | `775810cb060b474567618c1103ec12cdba3903367ad05e2f61b604a8c8fed50d` | PAL | PASS | PASS |
| Atari 7800/M/Moon Cresta by Bob DeCrescenzo (V20111115).a78 | `3a3362940cc44777d373518a6a890fc84c3827fbc798545617826ce9bb7ab52d` | NTSC | PASS | PASS |
| Atari 7800/M/Moon Cresta by Bob DeCrescenzo (V20111115_PAL).a78 | `c748cde7307ba0c09d0806d756a31b525a6080ea8c98a72dbb26990ca613ec88` | PAL | PASS | PASS |
| Atari 7800/M/Mooncrest B 32K (NTSC)(2013).a78 | `45cf4d1922de5155678613dd2608181d1fd8b747cd3dacb4aad7f4df69541f33` | NTSC | PASS | PASS |
| Atari 7800/M/Mooncrest B 32K (PAL)(2013).a78 | `cfc35c3e336799d04a181c746d0a5986051044d97362ac43ff0760cb67b78f3e` | PAL | PASS | PASS |
| Atari 7800/M/More Beef Drop (Hack) (20060901).a78 | `2ba49a6f812e8ec897d9d0c5048c65db484ae67235e2589cb296c1996c687da2` | NTSC | PASS | PASS |
| Atari 7800/M/More Beef Drop (Hack).a78 | `ed52a2937d88bf097fc963cbd95fe3f6e80d1a50fdc0d73030c0f5b158478e89` | NTSC | PASS | PASS |
| Atari 7800/M/Motor Psycho (1990) (Atari) (PAL).a78 | `0fefef0e43ff4c78ab692bf0200c7579907735bdec6a97ae638370f9509b431b` | PAL | PASS | PASS |
| Atari 7800/M/Motor Psycho (1990) (Atari).a78 | `6aebeb9a53e8b40a0941bea3f1d5af34c9370b1a15c88d7bc971f529d434182d` | NTSC | PASS | PASS |
| Atari 7800/M/Motor Psycho (PAL) (Atari) (1990).a78 | `d1e72da6ef1cdf2c0a4ce348b395f545b31bc8f78ae674d9af601769ae681382` | PAL | PASS | PASS |
| Atari 7800/M/Mr Pac NES (Hack) (20130427).a78 | `7c646314eb5dd7b4a0be6bedca560c63f0bb611a3e58b3fc9b711fb4175d0675` | NTSC | PASS | PASS |
| Atari 7800/M/Mr Pac-Man NES - Pac-Man Hack (2013).a78 | `5cca06e709d7c0ded1b0473e38f20f7dc6050117213f3120194a82519063ff6a` | NTSC | PASS | PASS |
| Atari 7800/M/Ms Fruit-Man (Hack) (20130422).a78 | `00338834ea2e5b4911b525bf3e83db81cd60775856886872addbe9377fcaeb5f` | NTSC | PASS | PASS |
| Atari 7800/M/Ms Fruit-Man - Hack (2013).a78 | `911ff8a746ee8651b0557063da9da092d43e1d9b45d4a21b368b593e0f9c231d` | NTSC | PASS | PASS |
| Atari 7800/M/Ms Pac-Attack (Hack) (20050531).a78 | `bbcc3eb5ab596e53bbf4cd5555f5256444416b530e1188a88c3a2e65e39b061f` | NTSC | PASS | PASS |
| Atari 7800/M/Ms Pac-Man (Fast Hack) (20060304).a78 | `b67dd3a996e886b4442eed93a485585adf587359c5533c3af6a3c553c6b52d8d` | NTSC | PASS | PASS |
| Atari 7800/M/Ms Pac-Man (Graphics Hack) (20150220).a78 | `8c36b1449abce414d7b68650f0c0b953d7da15af525b2005b54b98fc8c76f463` | NTSC | FAIL | PASS |
| Atari 7800/M/Ms Pac-Man (Hack) (20090501).a78 | `3699184e030d254cfe6b083ba69fa6cb7c9f0b624bd25ace27afdbe08bce6135` | NTSC | PASS | PASS |
| Atari 7800/M/Ms Pac-Man (Inv_Fast) (NTSC) (Hack) (20130128).a78 | `b29e2b4bfa48af2ab9f26bb6f5803a11ae4ae8189c3a55fbd15545284f73fe79` | NTSC | PASS | PASS |
| Atari 7800/M/Ms Pac-Man (NTSC) (Atari) (1987).a78 | `5553077bef4b76e9e71b68cbc35a3c77d5d0ac15b7904b056255c948d29f9c7e` | NTSC | PASS | PASS |
| Atari 7800/M/Ms Pac-Man 320 (Inv_Fast) (NTSC) (Hack) (20130128).a78 | `aa64e3a8b62d2e62ff0bfbdc4b415fabead829a1bd647959609120060dbe1945` | NTSC | PASS | PASS |
| Atari 7800/M/Ms Pac-Man 320 (Invincible) (NTSC) (Hack) (20130128).a78 | `c8f16ad871f8a85ee31a35e593300f647f3428e2f5d99d268b0491a955385702` | NTSC | PASS | PASS |
| Atari 7800/M/Ms Pac-Man 320 (NTSC) (20110808).a78 | `942b169792f7c32dd0e59e68e138be726f5b2f15c96ce60de1b19d6be9a700b1` | NTSC | PASS | PASS |
| Atari 7800/M/Ms Pac-Man 320 (PAL) (20110808).a78 | `668f84d33559c48950a60af7be764ff7a74c68d0a2bc02df2e2192ef77e4bc1e` | PAL | PASS | PASS |
| Atari 7800/M/Ms Pac-Man 320 (Sound Updates) (NTSC) (20161101).a78 | `9f1260f05b20ad38477b216034ad6bace8c3707a6e62a1b842a85e6d14678b28` | NTSC | PASS | PASS |
| Atari 7800/M/Ms Pac-Man 320 (Sound Updates) (PAL) (20161101).a78 | `3fa0d0a331e15eda306897fe1779cf16f1559e8855d5f514a140d605479f1609` | PAL | PASS | PASS |
| Atari 7800/M/Ms Pac-Man After Dark (v4) (Hack) (20150904).a78 | `737cbd689ad6b861a3440e0d7479d00d66770e628e6abdb8a2a297db80a84465` | NTSC | FAIL | PASS |
| Atari 7800/M/Ms Pac-Man After Dark Xtreme (Hack) (20150906).a78 | `0d129a140716f47f79b516698fb8ef02915a9c33e325f4d6f32c5ec3e693c5c7` | NTSC | FAIL | PASS |
| Atari 7800/M/Ms Pac-Man Twin (20160208).a78 | `46c2dce096fd83c7d7d6a4ca85220dcd7314e50c1047d7a412b13a14a8045cf1` | NTSC | PASS | PASS |
| Atari 7800/M/Ms Pac-Man VCS (Hack) (20150901).a78 | `f32fa154879bcece7cea27b74bb4347012578f92befe39b83b538cd45f97aefd` | NTSC | FAIL | PASS |
| Atari 7800/M/Ms Pac-Man Vector (Small dots) (Hack) (20150905).a78 | `87bcb5f745d4e628c5d6b58144cc2350e3e177d52b6a49a28fd53ced72daa143` | NTSC | FAIL | PASS |
| Atari 7800/M/Ms Pac-Man Vector (Standard dots) (Hack) (20150905).a78 | `5746424e6af45974087f8bd7e8ee01ccb71cb17c956bc2a1847353c2e052ecb2` | NTSC | FAIL | PASS |
| Atari 7800/M/Ms. Fruit-Man by Justin De Lucia (Ms. Pac-Man Hack).a78 | `e846503dad5756e30def2a4f854f144fb43576e16d2406506e56107e4b16e6ca` | NTSC | FAIL | PASS |
| Atari 7800/M/Ms. Pac-Man  (beta).a78 | `d2b863d51acecbb03c386d6a4bb57d4913691c7a5add97339dcd87b1a8f8f2c2` | NTSC | FAIL | PASS |
| Atari 7800/M/Ms. Pac-Man (1987) (Atari) (PAL) [t1] (Invincible).a78 | `a2f8b1428ade41badc939ac2307c150bbc815eac02848d75697a36e0e1165bff` | PAL | PASS | PASS |
| Atari 7800/M/Ms. Pac-Man (1987) (Atari) (PAL) [t2] (Fast,Invincible).a78 | `0ca74468d832d128e1cce7c02971c72d367e06074a8e814f797d4838bc62c2d5` | PAL | PASS | PASS |
| Atari 7800/M/Ms. Pac-Man (1987) (Atari) (PAL).a78 | `c925ddc89011f000a9b24939d9c26322b53b3dae9ccc7e7a9277a5bc2ec36550` | PAL | PASS | PASS |
| Atari 7800/M/Ms. Pac-Man (1987) (Atari) (Prototype).a78 | `ddc0d07fba2e3f1e1a24da7c5d5ea1d45c32c32e195766002fd00b45c54f61a0` | NTSC | PASS | PASS |
| Atari 7800/M/Ms. Pac-Man (1987) (Atari) [h1].a78 | `4fc6c6b2a8317e348206a471d1d6b1530a038a5d15f7599659b03fcec4bc9bfe` | NTSC | PASS | PASS |
| Atari 7800/M/Ms. Pac-Man (1987) (Atari) [t1] (Invincible).a78 | `5a5f952fe1b6b3852e5d183c2548f117e7b89a31856590fabb05b00940834cf9` | NTSC | PASS | PASS |
| Atari 7800/M/Ms. Pac-Man (1987) (Atari) [t2] (Fast,Invincible).a78 | `b40fd83379b449564f1744345ceb59b059b281b1001573505f4df437296a5916` | NTSC | PASS | PASS |
| Atari 7800/M/Ms. Pac-Man (1987) (Atari).a78 | `3fc870ef82a7c7c43a61f493ab3a3ca84300a26e75d1e71e50c7961ec0c7d652` | NTSC | PASS | PASS |
| Atari 7800/M/Ms. Pac-Man 2600 WIP (Hack).a78 | `8ed4b1d8453d3da05191ccc6140e74231ebd212b437833d0ce08ce52ae47fe26` | NTSC | FAIL | UNVERIFIED |
| Atari 7800/M/Ms. Pac-Man 320Mode (Hack) (PAL).a78 | `a2275e2bdf0f90068abfc38a62ab598510a76d94975e1599a7bcf65d53ee1f7d` | PAL | PASS | PASS |
| Atari 7800/M/Ms. Pac-Man 320Mode (Hack).a78 | `e482583510b586809b130aefed176bf1ce417542602cbf5186bae78d0ecbae76` | NTSC | PASS | PASS |
| Atari 7800/M/Ms. Pac-Man 320Mode+Pokey (Hack) [t1] (Fast,Invincible).a78 | `d18d823c6ae55985078f51e8ae47cb466461ddb7384daf9d51c52db9effe6f1d` | NTSC | PASS | PASS |
| Atari 7800/M/Ms. Pac-Man 320Mode+Pokey (Hack) [t1] (Invincible).a78 | `2cdcebae1d5b72edd86cc093e84e64a887961a02ffc8563e1ab7eee2319cdaca` | NTSC | PASS | PASS |
| Atari 7800/M/Ms. Pac-Man 320Mode+Pokey (Hack).a78 | `dbd212a3a605d615f316cd0987909003159ed4df2f509bbd6c1b5a0e2371113a` | NTSC | PASS | PASS |
| Atari 7800/M/Ms. Pac-Man After Dark (WIP1).a78 | `fdd59f65c26f2a24cbb718d6eb77896a833977870165fae0e9981700ca2bcc5c` | NTSC | FAIL | PASS |
| Atari 7800/M/Ms. Pac-Man by Bob DeCrescenzo (Arcade Graphics) (Hack).a78 | `945849fa6798784c0caa0d3f9b8e1cb556b1e8724d8c178700b04ef4f0c0f9b3` | NTSC | PASS | PASS |
| Atari 7800/M/Ms. Pac-Man by Bob DeCrescenzo (Arcade Graphics+bugfix) (Hack).a78 | `cf9f4df2b33af1e0b95a2897f22abc586f7f1718a57916608dc8c6d3688b6ccc` | NTSC | PASS | PASS |
| Atari 7800/M/Ms. Pac-Man by Bob DeCrescenzo (V20090421) (Hack).a78 | `3b2ce991c49a89a89391811c7a602a312a37021369bec80a8f23dad98b4d225c` | NTSC | PASS | PASS |
| Atari 7800/M/Ms. Pac-Man by Bob DeCrescenzo (V20090427) (Hack).a78 | `1abc751c1731fc811d971dbda41d88b8ab4c4bfef36e3f26ca3000e328bab143` | NTSC | PASS | PASS |
| Atari 7800/M/Ms. Pac-Man by Bob DeCrescenzo (V20090428) (Hack).a78 | `ee874cf6acb0fd9953a84a54de0074d44f662f97236452f5c64c01bd4a3de153` | NTSC | PASS | PASS |
| Atari 7800/M/Ms. Pac-Man by Bob DeCrescenzo (V20090429) (Hack).a78 | `a855055ab3c8361e2fb692abcd973364ebe4ab8432a54d70467ec17f55ef4c89` | NTSC | PASS | PASS |
| Atari 7800/M/Ms. Pac-Man by Bob DeCrescenzo (V20090501) (Hack).a78 | `353b85339a18c293e3f432435cc36bad6ee75a08a089b30b794f5025fb5ae109` | NTSC | PASS | PASS |
| Atari 7800/M/MsPacTwin WIP.a78 | `3450a87e7799d2ef8530a7ea49218973f263a554db90f3411fc56fba65b954f6` | NTSC | PASS | PASS |
| Atari 7800/M/Multi-Lock On (20140311).a78 | `8f6950ffd4719e5fb47b0e0c7b09853b0608e7cebc335c3513d786c0944ed12e` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/Multi-Sprite (Sample) (20140318).a78 | `f80d6fa627cb21391b3c405d7890936bdee206a3d51c6ce4a0c73160283eb036` | NTSC | PASS | PASS |
| Atari 7800/M/Multilockon (Proper MESS Header).a78 | `e8314a9d1d002c31a70509bc49ce99523ec76adb3f1698cfe2c813a04f09e6ec` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/M/Munchman Texas (2013).a78 | `88bec1b9e6342eec9fca88320351a4bdc8e09d6a0edb62f0d62f2a2613d53296` | NTSC | PASS | PASS |
| Atari 7800/M/Munchman Texas (Hack) (20130507).a78 | `8b3f4e07e2046b364e588f3e0a96a221a08dd63d0e642e743c952638144a79ca` | NTSC | PASS | PASS |
| Atari 7800/M/Munchman Texas (Multi-level) (Hack) (20130507).a78 | `9c16de0f0e6f85dbebabe21a3ea0ee2a6644fe47ee3d4beabef8a894f957962e` | NTSC | PASS | PASS |
| Atari 7800/M/Munchman Texas Multi Level (2013).a78 | `f0d9209bb5fbb2d877afb8941650ffda0553f2727c48009e4e3584d6f8ebcb64` | NTSC | PASS | PASS |
| Atari 7800/N/New Ms. Pac-Man by Bob DeCrescenzo (New Ghost Graphics) (Hack).a78 | `3596c0622df280e6bb160b97253927892aa7f0f5ac95258890a20f76db41ad1b` | NTSC | PASS | PASS |
| Atari 7800/N/newpro.bas.a78 | `829388682672bb31a1758b8b42b882e4ee99afd99db22fbba3219ad4be95f393` | NTSC | PASS | PASS |
| Atari 7800/N/Ninja Golf (1990) (Atari) (PAL).a78 | `0c121e649234f3bcfb549298d43b68ba85e14d6683a7ed937003ebfad8574e56` | PAL | PASS | PASS |
| Atari 7800/N/Ninja Golf (1990) (Atari).a78 | `777a07cd747ae44d6215e1839c1281e47f1169880469cf16fbc1faed2ea02f08` | NTSC | PASS | PASS |
| Atari 7800/N/Ninja Golf (NTSC) (Atari) (1990).a78 | `90e1feed961e0a1aeb9e4356cd97a9b45e13f9563a924dc3d479e6a987f0526d` | NTSC | PASS | PASS |
| Atari 7800/N/Ninja Golf (PAL) (Atari) (1990).a78 | `bcb078af7708a21b8e8fc7e01ce22242b8daa4d03d618c8c50c83d75bedd3b52` | PAL | PASS | PASS |
| Atari 7800/N/NTSC Encryption Backdoor Test (2000) (PD).a78 | `4ff8405e0c7d2ce37c1d055132b2c73d3f7419a19f1d873fb5306ecc9c5e9e18` | NTSC | PASS | PASS |
| Atari 7800/N/Nyan Cat 7800 by Moerder (PD).a78 | `127da8ca0079368f0eaa347b56a19cd37de7927fc97f89067614fa6d95e8e214` | NTSC | PASS | PASS |
| Atari 7800/N/NYAN7800.a78 | `b817c3fb65e8ef3abd846c7a735c79b2c3f0afb0e19a6b3251029c1d76107b03` | NTSC | PASS | PASS |
| Atari 7800/O/office_SE.bas.a78 | `eb7248f2a051f696db0be88fe42a7524adce93c41bf5af66cc4b9e4b2fe8de03` | NTSC | PASS | PASS |
| Atari 7800/O/Omega Race Ship (Demo) (20150927).a78 | `1d8cdc549899d6b245583acf5fc895edeb9a9a6796020b6a8c0dd21708a217a1` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/O/One-on-One Basketball (1987) (Atari) (PAL).a78 | `82ec2d51998b6037c5f78127b9b467fd05d87dd9e2c20092a514cfb843bfa22c` | PAL | PASS | PASS |
| Atari 7800/O/One-on-One Basketball (1987) (Atari).a78 | `204fa2c77981f803c6ed3564d82d6eb29a4fc83d36f43ab612ee213a6a2779e4` | NTSC | PASS | PASS |
| Atari 7800/O/One-on-One Basketball (NTSC) (Atari) (1987).a78 | `075fc43c0750f5a7442a7e5994d31e571c33b81e7e8ccfa630d73de996f5de2f` | NTSC | PASS | PASS |
| Atari 7800/P/Pac III (NES) - Pac-Man Hack (2013).a78 | `1f63e28016edf2af58c3e55f14ca7e6e7b45f148649a8103cdfac5c51947e0f1` | NTSC | PASS | PASS |
| Atari 7800/P/Pac Jr (Hack) (20130422).a78 | `f2e740d69130ca4bab8b005e1b587db1774854b4714f52da317acaeb983213fe` | NTSC | PASS | PASS |
| Atari 7800/P/Pac JR - Hack (2013).a78 | `d5e7a1c0dea49a7cc3cc43cdad01f86cc9c3e3e03fb8f44ef877b5462d0bc43e` | NTSC | PASS | PASS |
| Atari 7800/P/Pac Nestor (Hack) (20060920).a78 | `c898a05b1608110f05ab327cb46ef1f7e69ead27c0ec21d9141e4b33bab5cd38` | NTSC | FAIL | PASS |
| Atari 7800/P/Pac Nestor (Ms. Pac-Man Hack).a78 | `7c3072697eb997343bc6fe8a5ed55a301de73c442ed9dcb3a2509eb4554f532b` | NTSC | FAIL | PASS |
| Atari 7800/P/Pac Pollux (Hack) (20060305).a78 | `61d394d97af477ff272dc43e23d44d829a4b9bde22d5baf8069779a836b2b9e5` | NTSC | PASS | PASS |
| Atari 7800/P/Pac Vic20 Maze - Pac-Man Hack (2013).a78 | `d764bcef9448912afca785aeb8255486cf565981ce06ca5b4efb1784a7621831` | NTSC | PASS | PASS |
| Atari 7800/P/Pac Vs - Pac-Man Hack (2013).a78 | `b3654fcf703dc09e129aaca99e7506aa56554c462bc7607456fee384254c59fd` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Handheld-Lynx by Justin De Lucia (Hack).a78 | `a3a4bb4e2e3ad2aadc2bfb360e07e4a95a3f2be6e27cb59b96c31c618cb8d460` | NTSC | FAIL | PASS |
| Atari 7800/P/Pac-Jason by Walter Lauer (Hack) [a1].a78 | `d426bc9a4a4214ca00eb4d67ec64047942a271df9c34d75afb51ac818144ba38` | NTSC | FAIL | PASS |
| Atari 7800/P/Pac-Jason by Walter Lauer (Hack).a78 | `a273dce58cef6c882881b53d5f47aad1285301d13c76b4ed7624b1e9427d13a7` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Maine (Hack) (20130420).a78 | `6bedc66a74eb0bb6027788bfa39e41af1044150a244dee6991d59cd3ca9570d9` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Maine by Justin De Lucia (Ms. Pac-Man Hack).a78 | `7e4bf758766e07e3a3b5dcfae587ae3ec4e88df94864e5a6a38ed17562759b9b` | NTSC | FAIL | PASS |
| Atari 7800/P/Pac-Man (Atari 2600 Homage Hack) (20100812).a78 | `d1d229977930684ecc459e78918ddd013861a0204bada0caa49dd3de6c2fc34e` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man (Hack) (20050530).a78 | `092efca9b0bbaf6a861a08e5a39e0cde66ebfb2144c849346de6c4e203fe7348` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man (Handheld Hack)(2013).a78 | `2298a93e7e55114dc061a5b79d5ae725cd24e4d10cae7ca4c04241f8e9f6c7ee` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man (Intellivision Maze) (Hack) (20130422).a78 | `b06f42516ab969ef335824115af73f41bcd968a7ea20c76ec226a775fbc43953` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man (Pac-Maine Hack)(2013).a78 | `91404ed48880245ca206fe56006ad1eba9e2448fd01ad7247b6940cd69e38d97` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man (PC DOS 88 Hack)(2013).a78 | `15ab30ef980f220556dfba9ceb8292f807ee60fd71c1e08889d3e0f0d7a67fd9` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man (Specman Hack)(2013).a78 | `d6c0f7c71a25c2e634fc5f368bbd6490b51a154f1ebfa4d590007bb0881986cb` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man (Titanman Hack)(2013).a78 | `0aa914a9449133f69e8b7dc3640a1a44e7c93ac5e084df339309b27758a68ea2` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man (Vic-20 Maze) (Hack) (20130422).a78 | `cd1612e5d4bdad1742d8b0ec14e83806c03fee0ff51016cce1244cb6dc9c9aa2` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man (YM Sound Test) (v14) (20140825).a78 | `cc55c7682883bac6aecf2b493fd7862e4e1ef35c9d6f6f8ab7988dd3a2d1091a` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/P/Pac-Man 320 (NTSC) (20110810).a78 | `ae958da34f1d89910402675fc8d7972701ec964e72f3626dd84085d0e2097d6d` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man 320 (PAL) (20110810).a78 | `7a2ce5701f15b94b4fc65b9861b1f3156302f4c9e324e790af9bc30e64fdf614` | PAL | PASS | PASS |
| Atari 7800/P/Pac-Man 7800 by Bob DeCrescenzo (V0.1signed).a78 | `e35c242eda9c6e05edee881b7d09ce0ee2a97cc513db96bf1589cabc8fd20416` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man 7800 by Bob DeCrescenzo (V0.2).a78 | `395643b4c598dd6685e9b9c41da8c087574dc7b396c488efcae92473382c2a44` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man 7800 by Bob DeCrescenzo (V0.3).a78 | `9ca586ce14711709b838650afaec05cd1d9f87b08ed5b0764ef1ab9675933425` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man 7800 by Bob DeCrescenzo (V0.4).a78 | `9030e9f5c87549f8f695796b0416555080242c15e5ce81b514d071e5e870c73e` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man 7800 by Bob DeCrescenzo (V0.5).a78 | `36cbbb989de73a7f3c61ec09bdc5a7c8ffa1813d58b7db12fdfe0f7186e4b8cc` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man 7800 by Bob DeCrescenzo (V0.6).a78 | `083272fc8d6c5f161f9f4807f6db1b23a5913c08b4fe54127f4dd9f4022a538f` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man 7800 by Bob DeCrescenzo (V0.7).a78 | `4c4956cc2cbda3477b0376e326d68b7d3ac6d7a261cd0562b8720bfc52a727eb` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man 7800 by Bob DeCrescenzo (V0.7dot delay test).a78 | `d9b52ed20c033fe24b95a2bccacc13720db7759d8d7a085b2180daf26d6b3da6` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man 7800 by Bob DeCrescenzo (V0.8).a78 | `860e0c99ca18f5247fa46a3a5c3f840d3824f776893ba3fab7d8919d9621830b` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man 7800 by Bob DeCrescenzo (V0.9).a78 | `d4c0e91c12ad9e6e229be9115e24d8e18006377e60459389cd3f902acf0847af` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man 7800 by Bob DeCrescenzo (V1.0).a78 | `d638f740b670e0fb767a76a10ab96bb8271191e8e4c4cf45497a1a47cdaa2eb8` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man 7800 by Bob DeCrescenzo (V1.0a).a78 | `f691b2b89dee8414e710841dca27959acdf48b1f5afd69bfec67b13aef21a40e` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man 7800 by Bob DeCrescenzo (Vx.x) [t1] (Fast).a78 | `06947ecc801001c3237f86f70f583e7eb4b9031ffa5630e4e4faffe72a74805e` | NTSC | FAIL | PASS |
| Atari 7800/P/Pac-Man Arcade by Bob DeCrescenzo (V20110721).a78 | `e588ba0cc5758ca438bc4c4351575f9962ddd7ac465b0e5304b27267c19dac4c` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Arcade by Bob DeCrescenzo (V20110721_PAL).a78 | `f78c6beae96324c3890a8b0640ccf2b1571090c67d9d5e76a1b0b46edd58af23` | PAL | PASS | PASS |
| Atari 7800/P/Pac-Man Arcade by Bob DeCrescenzo (V20110721POKEY).a78 | `fbd515a755a7fdcd25f229e12f12854d656aa8cd03bc838ae49e1f242630260b` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Arcade by Bob DeCrescenzo (V20110723POKEY).a78 | `f0d49bc648eb6eb2a23f402e2dbb065cf76dd10f62f93b755801c240535ceb27` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Arcade by Bob DeCrescenzo (V20110810).a78 | `a38b1a1e32724c83746ceb352f6cc0957e71a6bc5608235b34896f58ac83a945` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Arcade by Bob DeCrescenzo (V20110810_PAL).a78 | `22203cfe74c3d2f9d6ec8ab0b103365b19505e719ea81c1750d35f94b2eb777d` | PAL | PASS | PASS |
| Atari 7800/P/Pac-Man Arcade by Bob DeCrescenzo (V20110810POKEY).a78 | `8868ab99b3ee62ab64a0b2ad7d13ae412695637c2059dfb6a46a02ff5486f081` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Collection (20120119).a78 | `26d272be7651eb9e0a46740a56dac935aae8c583a851f1ad18820ca6692695c0` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Collection (New Monsters) (20150531).a78 | `3d6dc0fca17b35181b76365444fc73f0b9f977aa7e1a8885476c4bf51581aa18` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Collection Arcade by Bob DeCrescenzo (Pokey) (V1).a78 | `d43b0d5d129dcd8160b220b3d31e39e59d4e74428708a30d165f2f6643a78bf2` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Collection Arcade by Bob DeCrescenzo (Pokey) (V2).a78 | `ad8696dc6ae9802ed6a5ff2de2949c054a6e5c66b1afad17041d97002e2e6f54` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Collection Arcade by Bob DeCrescenzo (Pokey) (V3).a78 | `b806ead6155d9f791ab984494162bc15051f7ba9be95df4ba17bf290270c6f20` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Collection by Bob DeCrescenzo (V.01_32K).a78 | `7ee5f26def82a991969e53d5401bb43d43eeac673215d6b5e9a3629b8d91990e` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Collection by Bob DeCrescenzo (V.02_32K).a78 | `4dec5f72f8369d456c5692e868815cdda1646eeeb69143539af7958d05ea9b61` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Collection by Bob DeCrescenzo (V.03_32K).a78 | `9c1b6785e55163b0e7a3e00d10dc7ce4993edcaa30d01b99bcc5d6118940d0c3` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Collection by Bob DeCrescenzo (V.04_32K).a78 | `a53a792a869aa2576139156b6a94e3935b70a79f9315d64a1a2825b141a11a75` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Collection by Bob DeCrescenzo (V20061107).a78 | `19a1550692db673bd4323c13d31219a5e821b0590ad357d138931dc32cb9a72a` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Collection by Bob DeCrescenzo (V20061109_new).a78 | `48b38434816a6c705785993a3352e36474bb37f52a120c5e70fda312535359f1` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Collection by Bob DeCrescenzo (V20061109_old).a78 | `260ca352b3a43c5e559f0ad69a43a74fe4bab5138ace807f46a2d4e1b6911a1e` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Collection by Bob DeCrescenzo (V20061119).a78 | `15e81403720e0fa343606ff48341998dca30db446c75786b5a8b941a860baee3` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Collection by Bob DeCrescenzo (V20070828_PAL).a78 | `565a4111bb826e29ba5406d458d6498e98b438bfff65bae9412cd1b8c3f49e7f` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Collection by Bob DeCrescenzo (V20070829).a78 | `5128b9c617560d6a78b263457382e4ff745caba85af4b24e0c47f0567126f150` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Collection by Bob DeCrescenzo (V200xxxxx) (PAL).a78 | `47036301d82b5a78dba6fac3d9f74c6ae73383dec558cddbcc5d71e549a91d89` | PAL | PASS | PASS |
| Atari 7800/P/Pac-Man Collection by Bob DeCrescenzo (V200xxxxx) (Pokey).a78 | `5539842d797140b4a911a5f9458f3626712406eff284c18f0ba033593fb19d98` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Collection by Bob DeCrescenzo (V200xxxxx) [a1].a78 | `9a2479227ab37da34f294205a7fef0288ce058ed994253a2748d8d868fc66a07` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Collection by Bob DeCrescenzo (V200xxxxx) [a2].a78 | `9652f107657cbec963a96e350510b00dd0c31de869c721a05e2b7166b81f1149` | PAL | PASS | PASS |
| Atari 7800/P/Pac-Man Collection by Bob DeCrescenzo (V200xxxxx) [a3].a78 | `8405f3663a8a3388e1b80acea1d51e98588786ec70b250fc58d1d7856cd8123f` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Collection by Bob DeCrescenzo (V200xxxxx) [a4].a78 | `20f38a68c5eb4d94063d2cc6a12c1950dd1aa2ea6da38b0f6864b400c0f135c9` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Collection by Bob DeCrescenzo (V200xxxxx) [a5].a78 | `e2bc26858461a8443e4f3397fb28bef5858c1ffb3e3c8044e890bf35df6c99ae` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Collection by Bob DeCrescenzo (V200xxxxx) [a6].a78 | `ca99dadef57d8336811f64c85b7bfbdad7c345f790c18a65ac90966ddb4996d1` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Collection by Bob DeCrescenzo (V200xxxxx) [a7].a78 | `865662f463fc4242358d9e98870a2472019e9ec0d7965c2742777ab391f695fa` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Collection by Bob DeCrescenzo (V200xxxxx) [a8].a78 | `bd0080d07661aadde3d7e85e043ca44d1a5ee307cf1e0800770427362c869ebe` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Collection by Bob DeCrescenzo (V200xxxxx) [a9].a78 | `916c117af7f4b78a750156326af1a32936607ab7e0b1b004c7d4d89437e9fbe8` | NTSC | UNVERIFIED | PASS |
| Atari 7800/P/Pac-Man Collection by Bob DeCrescenzo (V200xxxxx).a78 | `6fe4494097d8edf15a4d329473b5f91792c3a8d3ba1ace17d2265facb7bbee5f` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Collection by Bob DeCrescenzo (V8).a78 | `a3ec793ebe393adc34c435a5afe6a3992d06de3adc4e6f915a6409e86cbe5fbf` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Collection by Bob DeCrescenzo (V8_protomaze).a78 | `a48807e1a06b99db1f47847ff5a22905c5143985bcc149210fdbf3ef364f0746` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Collection by Bob DeCrescenzo (V9) [a1].a78 | `21127a74b4ed3b121550f02751c3d4fd0b0f54c24c7e1f5c090637d05fecfd65` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Collection by Bob DeCrescenzo (V9).a78 | `3bef8aecc4195ce206e20515fe76e860db508114924abaedded14bb8b2c74593` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man G (Hack) (20130427).a78 | `aa6d7e29c86228a2233fc03ebf883eb9d07896956442fdf7beafb04395ef6c70` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man G - Pac-Man Hack (2013).a78 | `5b25290eede5c947f6a2432132e9188286c6eaf9bda9ce392ea6e163131170a5` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man G2 (Hack) (20130427).a78 | `e3268df105c6cd450176b82be13a051f3ef5612b852b92bce5f267186952b73a` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man G2 - Pac-Man Hack (2013).a78 | `a03d56e64502f923d52bf8bce9118c9f24a41a5bca4dfb558aedb57f0a58bf8c` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Handheld (Hack) (20130420).a78 | `e1c07bdb41f8e44987a7593206aabc31e2e0aea3d5fb9f3c1d85e2c1afe59824` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Improvment (Hack).a78 | `af1f1b27d58b5d0897d286548a8a65b168ade03205ba9443fc8090f01a1e85c8` | NTSC | FAIL | PASS |
| Atari 7800/P/Pac-Man Intellivision Maze - Hack (2013).a78 | `74ad7452c2bc0c4e00e18d73f50d1b5308f25567e723cf4e80f7c1005c5be868` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Pirahna (Hack) [t1] (Invincible).a78 | `dfddea087df0e6e7718f5508a14f1f7b385ee2fea488086b50db0f92e7396f87` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Pirahna (Inv) (NTSC) (Hack) (20130128).a78 | `12e2f009718500f80bc72dc966c34567e30d2c16c8dcf0ceb5004e8d452eabcc` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Plus (Hack) (20050602).a78 | `e2a68f5b0c600a63df687d506bebb3dd96ee8d1b6fc58b027a9901e2a4a62fe6` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Plus 7800 by Bob DeCrescenzo (V20050530).a78 | `85b4b186c238bb3a85176372863e5f38a5e8fd61d2649e86e459d411bcf2ea72` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Plus 7800 by Bob DeCrescenzo (V20050602).a78 | `952ef443fef73ba53e367b188a71abf1919b9e065bdecc8d40d44498d364d2cd` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Man Remix NES by Justin De Lucia (Hack).a78 | `7d36b93ea4f59cd05bde2f64a4af52cc92ed1927ce17a31313edc729e4ea162e` | NTSC | FAIL | PASS |
| Atari 7800/P/Pac-Man Vs (Hack) (20130430).a78 | `51f7a025cdbe52cc16c55f06e018e8af77705991d0604c83c8ce22033529a9ae` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Munch Jr (Hack) (20150806).a78 | `8e180ff63658ac5e60dacdfc9f2ca7c4f30c9698fe48f226708c6d693847b6ef` | NTSC | UNVERIFIED | PASS |
| Atari 7800/P/Pac-Prototype by Justin De Lucia (Hack) [a1].a78 | `44177f228f607cb63d7dfaeea9f69c3ec77c037163b2c5230159fcd1636ae08b` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Prototype by Justin De Lucia (Hack).a78 | `6a5a18d29d0a5c5132e04ea7547e2876e593ea182fcce625e5df6df349db4534` | NTSC | FAIL | PASS |
| Atari 7800/P/Pac-Who (Hack) (20130501).a78 | `473ef096037a7ffe582c14f08d6527fd53419971cfcafd269b4c5c5bc9a09b5e` | NTSC | PASS | PASS |
| Atari 7800/P/Pac-Who - Pac-Man Hack (2013).a78 | `8f179d0c3eeae83fd6b427ce4e751104dbb488b4eeb5c2848eb0d66a5cd125ff` | NTSC | PASS | PASS |
| Atari 7800/P/Pac_snd_hack by tep392 (Pac-Man Collection Hack).a78 | `3fe859be5c9728a27880977cf317f95c85d7221052aeb7f4ce18018e5ad55fd3` | NTSC | PASS | PASS |
| Atari 7800/P/Pacaroids (NTSC) (Hack) (20140208).a78 | `7640ebd2b9421f46074897750fd67b3044790db31bf17b943116db5212367150` | NTSC | PASS | PASS |
| Atari 7800/P/Pacaroids (PAL) (Hack) (20140208).a78 | `955f8d2adcfdd883da3467a3e365cac50beed4ae3d01bf893d64cfca0510fea6` | NTSC | FAIL | UNVERIFIED |
| Atari 7800/P/PacIIINES (Hack) (20130502).a78 | `1f4ed3c6c5712e95f72f200970d502969a0f75411a0b7a3991b0728959bbf14f` | NTSC | PASS | PASS |
| Atari 7800/P/Pactron 1984 (Hack) (20150124).a78 | `4898c2a276e6e774fc0ec5e0f65b29fcfd1325ac8da50ea027a83339674eee4e` | NTSC | PASS | PASS |
| Atari 7800/P/Pactron 1984 Extreme (Hack) (20150124).a78 | `4c89165fb33ee30a2706a8d48b42bf159748ff94e51f1e7386f9244690f65f61` | NTSC | PASS | PASS |
| Atari 7800/P/Pactron_12302014.a78 | `f94f04cf82322325b63b7f03ad8e736d81e9520a1ffca3939ed2f9024b736829` | NTSC | PASS | PASS |
| Atari 7800/P/Pactron_Extreme_01172015.a78 | `34b93568d502bb37d056598e1710be40b3de28ff793d7291c23319131ba69315` | NTSC | PASS | PASS |
| Atari 7800/P/Panda Racer (20151224).a78 | `ae22f82a2cf509de01ff9a41abb6ad2234c0eead8bc6bd7169b062dd222a9c64` | NTSC | PASS | PASS |
| Atari 7800/P/panda_racer.bas20150803.a78 | `2c6c86a0c55b1a2a7a338209a891ad61c1fab0fa127c28a9ade27fa08d0afc46` | NTSC | PASS | PASS |
| Atari 7800/P/panda_racer.bas20150812.a78 | `7d5db50a23649ba8178d733beca1d316c9fae77daa45f8f06f25b60bdc870a39` | NTSC | PASS | PASS |
| Atari 7800/P/panda_racer.bas20150828.a78 | `f23d5ef422038b21b0d66119d8e83edaf036139e9b941579cdc8013c4f8211f3` | NTSC | PASS | PASS |
| Atari 7800/P/panda_racer.bas20150911.a78 | `887a93821d97a964d2ef53b1ae443dc3ea21ca3ca040ad0bf0990bb194365b6d` | NTSC | PASS | PASS |
| Atari 7800/P/panda_racer.bas20150918.a78 | `58e026de15fcbe310e4869896992dc2e21cf39d20af36a3ca246bdae3e8e828f` | NTSC | PASS | PASS |
| Atari 7800/P/panda_racer.bas20151024.a78 | `4fcc6467ddc0bf1c3ab59d4fba1c0a147db2132ef416caecd814b8944d39ed5e` | NTSC | PASS | PASS |
| Atari 7800/P/panda_racer.bas20151206.a78 | `4cbcd8f2d6351356a204332be159be9442300021b7ff9ca75504cea273e3c850` | NTSC | PASS | PASS |
| Atari 7800/P/panda_racer.bas20151224.a78 | `f325c6a65b9ab9cac24879a2c6df74f952b16dba72a4e4ebc847930f0fc7d2c9` | NTSC | PASS | PASS |
| Atari 7800/P/Papasmurf in Pacland by Jeff Wierer (Ms. Pac-Man Hack).a78 | `99507b4dff7f213b2dbe8e8ace65858353109cccaec4dec6070710a95c6fe197` | NTSC | PASS | PASS |
| Atari 7800/P/Papasmurf in Pacland II by Jeff Wierer (Ms. Pac-Man Hack).a78 | `cbcc92c5f0e9845da83c8b5f6b6700044af5eeb98cb997aed9fa4059aa5b4395` | NTSC | PASS | PASS |
| Atari 7800/P/PC-Man (Hack) (20130420).a78 | `c1ac3b5eef9e7a7acf5b3aab38a3c432a2c40e1b6dacbdd1e222b08cd5bf5f86` | NTSC | PASS | PASS |
| Atari 7800/P/Pc-Man 7800 (Hack).a78 | `8b980ecc0230f0e4f6077bee0e9350e7a0bd21e18f698b2c36e0858cd4b7b2d4` | NTSC | PASS | PASS |
| Atari 7800/P/pcmandos88.a78 | `fd719e1a58b55df9d5c8d9f8df7ea4e58901f1c2d90bea0d09896d9548791fe3` | NTSC | FAIL | PASS |
| Atari 7800/P/Pedes2Go (Inv) (NTSC) (Hack) (20151101).a78 | `63ab725b1732f9e0a694dceb072d2c2d20b632934aada1ce2fca6c96bbb0d955` | NTSC | PASS | PASS |
| Atari 7800/P/Pedes2Go (Inv) (PAL) (Hack) (20151101).a78 | `c15ee032c3b55cde7fa8bfe187ddef33f0370be8b73bc39307c08df6075c5d19` | PAL | PASS | PASS |
| Atari 7800/P/Pedes2Go (Inv) (TBall) (Hack) (20151101).a78 | `1ba583ca6d1f4af1a956b158bf4b7ba9dce6818d40a58275169841a8a99c714e` | NTSC | PASS | PASS |
| Atari 7800/P/Pedes2Go (NTSC) (Hack) (20151101).a78 | `2a6fb870573467e967a9574d926608c36e7331632786fa48a30e2318f19d5761` | NTSC | PASS | PASS |
| Atari 7800/P/pedes2go_ntsc_03222015_16k.a78 | `0bb4f3b594e433266d55ab1930c582ea4bffe30f85408004163b38314ac56c18` | NTSC | PASS | PASS |
| Atari 7800/P/pedes2go_ntsc_inv_03222015_16k.a78 | `a0137f743afe03d4d407d9ec9ebd2d9266ea2bac6c45b61852d96548e822d0a6` | NTSC | PASS | PASS |
| Atari 7800/P/pedes2go_pal_inv_16k.a78 | `f691c47911f2576d822dc525e46c4356e7ba470d87f49cd248e429cfcd239b12` | PAL | PASS | PASS |
| Atari 7800/P/pedes2go_tball_inv_16k.a78 | `0c891761ee4a55808231337f28ea10e1a64104d29da0aae623d56a8ff98a3322` | NTSC | PASS | PASS |
| Atari 7800/P/Pesco (3 Ghosts) (Hack) (20130510).a78 | `2f20d4c9f101f5a75543717909204df3b53108858f62941f6036223ffeaa66e1` | NTSC | PASS | PASS |
| Atari 7800/P/Pesco 7800 (Hack) (20130422).a78 | `3b5b4f4e8f9fb6b74302a7809eb7e906465937d32a012420b329a50930fbb362` | NTSC | PASS | PASS |
| Atari 7800/P/Pesco 7800 - Pac-Man Hack (2013).a78 | `814631e292dbfc2fe101c56631261668cf86b6312a64ffbb00e3163e93fa61d9` | NTSC | PASS | PASS |
| Atari 7800/P/Pesco1 Title 16K (2013).a78 | `0d36e2c2927ce265b29705990319e0688d076cfb30245e74137884205be2b4a3` | NTSC | FAIL | PASS |
| Atari 7800/P/Pescotit 3ghost v2 (2013).a78 | `5bf861aa625068762fe2d250dd1bb6933882af9f8a8862540c03ec46c6698a56` | NTSC | PASS | PASS |
| Atari 7800/P/Pete Rose Baseball (1989) (Absolute) (PAL) [b1].a78 | `b04a81c7a51ad1b78d140602cccfc3a05c5dbcd89b80d8700d8b8d2abd4c513b` | PAL | UNVERIFIED | PASS |
| Atari 7800/P/Pete Rose Baseball (1989) (Absolute) (PAL).a78 | `983d9b44213c85a27b7acfe529e2ec9da5ac5e06a5d99f645f465a7633c5fc57` | PAL | PASS | PASS |
| Atari 7800/P/Pete Rose Baseball (1989) (Absolute) [!].a78 | `cb0a0762e46d3281a338b4d5c5e499ba478c490cccfeb14978d12bb3b30c8822` | NTSC | PASS | PASS |
| Atari 7800/P/Pete Rose Baseball (1989) (Absolute) [o1].a78 | `8d19c6c3d48932f13b0ac574da89783e8e9c889c9b9acac9049bdbed1e23728d` | NTSC | PASS | PASS |
| Atari 7800/P/Piranha (Hack) (20090828).a78 | `fffa9898dba05fbf3a50493bfeb6f37e9fc81d39c26fec36ed8cfd5de2e44162` | NTSC | PASS | PASS |
| Atari 7800/P/Piranha v2.a78 | `100353875f735dd0762f4cbf20be2d6a1f6906fbbf5556cbb36970aa1834e71e` | NTSC | PASS | PASS |
| Atari 7800/P/Pit Fighter (1992) (Atari) (Prototype) (Alt 1).a78 | `840bde191eb5751e2b2b9d248438428b2928de74b7ceccbd87af2b217f40c01d` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/P/Pit Fighter (1992) (Atari) (Prototype) [a1].a78 | `3addcf13e24b02338b90c81d67a39d371e443f005ff0ddc21d679dfc99ba23eb` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/P/Pit Fighter (1992) (Atari) (Prototype) [a2].a78 | `cbb82e49a67dc2ab6e77ac29349df522bd21415405e4c7c0844d1e8a2166cb2d` | NTSC | PASS | PASS |
| Atari 7800/P/Pit Fighter (1992) (Atari) (Prototype).a78 | `327aeb1f1a7dcac389b0223a6cdcafc212a00ad8d48d534f246d83934e6fb9c8` | NTSC | PASS | PASS |
| Atari 7800/P/Planet Smashers (1990) (Atari) (PAL).a78 | `55075c8066f7547f51f53e5fa0c36511fe5ab5941c1a146f41b1e94cd7e628ca` | PAL | PASS | PASS |
| Atari 7800/P/Planet Smashers (1990) (Atari).a78 | `49a1cbb37544857fbf921a25e003340e5afe8a3a7754cff34dcb811a72d19167` | NTSC | PASS | PASS |
| Atari 7800/P/Plumb Luck (20170702).a78 | `e73157988d4d478af93677517c85fb530322701d8e842cf6edecfc89c1bc9206` | NTSC | PASS | PASS |
| Atari 7800/P/Plutos (Tynesoft) (Prototype-NTSC).a78 | `b260e35d57959ead4b5807026504e938405dae350ca40e94833ecc4e4f7632f9` | NTSC | PASS | PASS |
| Atari 7800/P/Poetiru (20150901).a78 | `afcb583af668c5aaf7c2c7cefb8dc3fbe46874c7dcf348d48f0f6b895e2d0aa6` | NTSC | PASS | PASS |
| Atari 7800/P/poetiru.a78 | `896498e13e3f4bc8a3962b4fc256565f09683a83c93f1deac2724d469c985650` | NTSC | PASS | PASS |
| Atari 7800/P/POKEY (Sample) (20140301).a78 | `e62f03d72cd34cfe1bc0fc679760ce201c1d71fc7a75e0ae4e3bc790387e56f9` | NTSC | PASS | PASS |
| Atari 7800/P/Pokey Kong (Early Version) (Hack) (20101029).a78 | `1f077ee0a693296dca6b19c7a7df27f08005506a47acb40e8774d82ace710ee4` | NTSC | PASS | PASS |
| Atari 7800/P/Pole Position 3 (Inv) (NTSC) (Hack) (20151106).a78 | `a2f3401db311d4019dacb4cfab1a0388d5d0003a7c4322708828a89a40412476` | NTSC | PASS | PASS |
| Atari 7800/P/Pole Position 3 (Inv) (PAL) (20151106).a78 | `fe96b5b0a812597ddfccc2e5edee793e7f127992e6debb323b2f12edd3dca61a` | PAL | PASS | PASS |
| Atari 7800/P/Pole Position 3 (NTSC) (Hack) (20151106).a78 | `7459528bd94b28d3306d9113afe6d8ce977c46781540867b24cef05fc8d88f43` | NTSC | PASS | PASS |
| Atari 7800/P/Pole Position 3 (PAL) (Hack) (20151106).a78 | `daf9d1f50cee619c4f3f03a8d1f036caf044d68abd6aa92efd49b77c4b18edbf` | PAL | PASS | PASS |
| Atari 7800/P/Pole Position II (1987) (Atari) (PAL).a78 | `f98e31fce3bf0c445abe66faf64b89a7f28c6e487b2b32280a306ee4f73f523a` | PAL | PASS | PASS |
| Atari 7800/P/Pole Position II (1987) (Atari).a78 | `1278db4608ffcfb1c9bb494e5088626c6b70a1eaeb228f571e7225c3b2088e09` | NTSC | PASS | PASS |
| Atari 7800/P/Pole Position II (NTSC) (Atari) (1987).a78 | `de205369e252bfc3a65119b1b68cb58eb80358e988fe4b49bbaa249c6696b41a` | NTSC | PASS | PASS |
| Atari 7800/P/Pole Position II (PAL) (Atari) (1987).a78 | `af171a82d40851439165b1052d9399d073460bf928b116ba97fd29a1cd55e435` | PAL | PASS | PASS |
| Atari 7800/P/Pole Postion II (Graphics Hack) (20140412).a78 | `851eb627adc7403fd48058cc7ece1e48ca63e9fc6439e8b4a08327d508c57d58` | NTSC | PASS | PASS |
| Atari 7800/P/pooper.bas.a78 | `519d97908746b77d8ca235d5380964d76024ff72e97e0ded82b200b8adbb2c18` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/P/Portable Ms Pac (Hack) (20130501).a78 | `74f1c9171f5c130287eb646dc8cef89c8b0ddf507bbf3cbe81bbc8865ffa4998` | NTSC | PASS | PASS |
| Atari 7800/P/Portable Ms Pac - Hack (2013).a78 | `55927525aba36e547fada50c49de57e75b1715f98efca56744de7ff6ebf95848` | NTSC | PASS | PASS |
| Atari 7800/P/portablemspac-v2.a78 | `c8ae1215933fdce88ef566542e7ee87ac384586d6e1659aac1191e66347bf00c` | NTSC | PASS | PASS |
| Atari 7800/P/Possible Mission by John K Harvey (Impossible Mission Hack).a78 | `b87c6216241b9d1e3a6b538adf53e64774aa1fe062b2d3cbd0509648d76d6f5f` | NTSC | PASS | PASS |
| Atari 7800/P/pp3_ntsc_32k.a78 | `f3dfe540614a87a9ba9bde216356b7150c85b8cd4adb8d759efeeae4840bef65` | NTSC | PASS | PASS |
| Atari 7800/P/pp3_ntsc_inv_1m_32k.a78 | `558b4b4049f9342caeebfb7d29a589ce2627b83a1c9adce31024945c758f5467` | NTSC | PASS | PASS |
| Atari 7800/P/pp3_pal_32k.a78 | `b086b966f40110c2684052aecc91c4dea7834bd7f80642f9b70269ef14d0300a` | NTSC | FAIL | UNVERIFIED |
| Atari 7800/P/pp3_pal_inv_1m_32k.a78 | `983afb2df332f7ea9152bd8c3e3baa37e85e1fb797c5b5457d5e69eaaf865993` | NTSC | FAIL | UNVERIFIED |
| Atari 7800/P/Prickle (POKEY Utility) (v09) (20150811).a78 | `245a67611bfb0c77423e2da88878f8bddac569e9bfda6f6a6442d39c70eebe22` | NTSC | PASS | PASS |
| Atari 7800/P/Prickle - My POKEY Programming Helper (prickle-v09) (2015.08.10 22.53).a78 | `044a03575ff26faf38d384fc6e338d3eb4c2d6fba82904f8621855a8ef0dcf09` | NTSC | PASS | PASS |
| Atari 7800/P/Project1 Demo by Bob DeCrescenzo (PD).a78 | `58fd94a7f9a0c02c1b47a13f7aa603da442823fae5a26b610fb489c411894aa9` | NTSC | PASS | PASS |
| Atari 7800/P/Punch-Out for the 7800 (punchoutdemo.bas) (2014.12.18 11.14).a78 | `7f0523f174de1e2d186dc4cadf8480b04a66a53c94b764333f3d86eee807ec42` | NTSC | PASS | PASS |
| Atari 7800/P/Punch-Out!! (Demo) (20141218).a78 | `682d3850fe5914fed6871d7ac0fcee73d8fce6abf9f8d72f790faa80660411cd` | NTSC | PASS | PASS |
| Atari 7800/P/Purple Pants (V20030728).a78 | `985ae2a8b96beb620685399c93a8c324868531e6141e41da6ac4e82ab3c55c42` | PAL | PASS | PASS |
| Atari 7800/Q/Q-bert by Ken Siders (V20050401).a78 | `ad7dba0d4168fd9ff0516d7ad5e4dde6db83b945c9b17381aa0c5fa25cb7456a` | NTSC | PASS | PASS |
| Atari 7800/Q/Q-bert by Ken Siders (V20050417).a78 | `fd5e1494fdea8747a04d70f8b8864b1e743748c97aa849af7b9fe5efc394f80b` | NTSC | PASS | PASS |
| Atari 7800/Q/Q-bert by Ken Siders (V20050426).a78 | `ed227d659e271d371ee60816af9adb0cea654c155e8d784380d50c86a6ea6227` | NTSC | PASS | PASS |
| Atari 7800/Q/Q-bert by Ken Siders (V20050428).a78 | `35e81ed28c7d019e60112b1eb5c8cddbbf86bbd36d8c169e442f0f504e6c2556` | NTSC | PASS | PASS |
| Atari 7800/Q/Q-bert by Ken Siders (V20050428_AtarivoxSupport).a78 | `c435edc2a9f37ddbfc137c2c0f2a7221c6cc4cfa0a83c38358c91fc40c077930` | NTSC | PASS | PASS |
| Atari 7800/Q/Q-bert by Ken Siders (V20050510).a78 | `16072930c95a4b0aeaed35641906af4d69579bd0952ab29995812fcfa4870c2b` | NTSC | PASS | PASS |
| Atari 7800/Q/Q-bert by Ken Siders (V20050511).a78 | `82d93101c5d5fff704bd5bf0d1abbb976bdd90b37b9e32914ec6757a80a58454` | NTSC | PASS | PASS |
| Atari 7800/Q/Q-bert by Ken Siders (V20050513).a78 | `fba01c9bf81f49d0c81104697a0732f130e2629de6c98f1655d6a717cee1ad37` | NTSC | PASS | PASS |
| Atari 7800/Q/Q-bert by Ken Siders (V20050518).a78 | `26ddb2029a5052fa121418362557e8a669ee4c4fcfdff678b4481eb6c2f6738b` | NTSC | PASS | PASS |
| Atari 7800/Q/Q-bert by Ken Siders (V20050523).a78 | `ae09f33f5ce41d08b74e0f0a43c3e59e6774127d1eae3db70bf987bed8165499` | NTSC | PASS | PASS |
| Atari 7800/Q/Q-bert by Ken Siders (V20050524).a78 | `9dc8d4955423013ddd85c53974879d691790060fd3325a03b63d85effa71aff6` | NTSC | PASS | PASS |
| Atari 7800/Q/Q-bert by Ken Siders (V20050529).a78 | `0a1c0b83f839f3d30d45f48475b22e3be9d99bc3c7547b6b93037c2bf1e13e91` | NTSC | PASS | PASS |
| Atari 7800/Q/Q-bert by Ken Siders (V20050530) [t1].a78 | `80a9e5b1abf9b2774536bb9dc359d1fac46befa73b24e6ef642ee2282a56ea8f` | NTSC | PASS | PASS |
| Atari 7800/Q/Q-bert by Ken Siders (V20050608).a78 | `74fdd55769a318a9e5cc0908fc4ac48ae8c53808be7f53b40fc47c1fd53fc943` | NTSC | PASS | PASS |
| Atari 7800/Q/Q-bert by Ken Siders (V20050608older).a78 | `91d053acf7f57b5ce162feaa7354ee46a878d333f24317382e273c39797067c3` | NTSC | PASS | PASS |
| Atari 7800/Q/Q-bert by Ken Siders (V20050614).a78 | `02a998c66623324ba339955261687e8eaeff50039de83df0d6cb18b87dd51e5b` | NTSC | PASS | PASS |
| Atari 7800/Q/Q-bert by Ken Siders (V20050614older).a78 | `b9ef6410c5bdb592312b6e43ec38f4d3a3fd543e696ff20e623d403f4abcd534` | NTSC | PASS | PASS |
| Atari 7800/Q/Q-bert by Ken Siders (V20050615).a78 | `b820dbfa7330f47b76b875f55eea7399e40e9648a013342d84feb119a1faeda3` | NTSC | PASS | PASS |
| Atari 7800/Q/Q-bert by Ken Siders (V20050615older).a78 | `f789c657df6edd7091f040339a1bea065df098a98c94cde8cadf006501405269` | NTSC | PASS | PASS |
| Atari 7800/Q/Q-bert by Ken Siders (V20050617).a78 | `44983460dee9bbe197c9fc366aac56bf740978508ba24ef4b64ccaf78c99f20a` | NTSC | PASS | PASS |
| Atari 7800/Q/Q-bert by Ken Siders (V20050618).a78 | `5416d9900ab587041a4129f4d06fa35700ea4d9ffc4fa90bb287ebcea78ec278` | NTSC | PASS | PASS |
| Atari 7800/Q/Q-bert by Ken Siders (V20050620).a78 | `8ff219a741c4a9fec1167b0ce33d664d6237b89362282b6a61f9e3ea010e319f` | NTSC | PASS | PASS |
| Atari 7800/Q/Q-bert by Ken Siders (V20060530).a78 | `2ef30553bbd41b1f4d7e492c4b3ac3fa75abf0879874d5e40752f65ce8127d1e` | NTSC | PASS | PASS |
| Atari 7800/Q/Q-bert Demo by Ken Siders (V20021109) (PD).a78 | `47d17fffa93cca8030b6197335c2c1960a8ef0ae5a0f0e37a2f33fe7a9784e17` | NTSC | PASS | PASS |
| Atari 7800/R/Rampage (1989) (Activision) [!].a78 | `e755e0e37347282551a6d579681851728c761a6adf91e2473b53ee8f86c6667d` | NTSC | PASS | PASS |
| Atari 7800/R/Rampage (1989) (Activision) [b1].a78 | `f2fb8812d110504dfd4a31fddfa58c59167c131634eba51ec56fa7a097386381` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/R/Rampage (1989) (Activision) [b1][o1].a78 | `af8a4f7eca90c5c33e54a8297bd3a788bd3cf61b47cea8a8247cb081a08f9ac5` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/R/Rampage (NTSC) (Activision) (1989).a78 | `4bbb26f37b5c94a75cd98b7f6a301da438cb1ef2d2df19f4235edb490968713e` | NTSC | PASS | PASS |
| Atari 7800/R/Rampage (USA).a78 | `f823075af910d61ec7050b16ba7e9a457747c249cf1fdf86bdc7a28825314f70` | NTSC | PASS | PASS |
| Atari 7800/R/Rampart (19xx) (Atari) (Prototype-NTSC).a78 | `8f3f12ca99d4bb995c9bf4a7f33385985ac0cf06dd717d8d04063a8be16891d4` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/R/Raster Music Tracker (PD).a78 | `ce71d1240d3b9aa902ef341b2c4bf55fbaa6faae27badc04aeb4b9760feaba7e` | PAL | UNVERIFIED | PASS |
| Atari 7800/R/RealSports Baseball (1988) (Atari) [o1].a78 | `efc686c84132967a368b04dbd3c8673723ec9d52c67918edff7bbe740693dffd` | NTSC | PASS | PASS |
| Atari 7800/R/RealSports Baseball (1988) (Atari).a78 | `6c785128c31ad02a97034f100c62108007a558de50ba5f6329ba826845936eb4` | NTSC | PASS | PASS |
| Atari 7800/R/required code for every 7800 program - need help understanding. (ball1) (2015.10.20 21.24).a78 | `5a0a04f1642a75b5d3846618bd4bbce58b37d0385b96a7fcdb9728c327d0c1cf` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/R/required code for every 7800 program - need help understanding. (ball1) (2015.10.20 21.28).a78 | `df45490829097d90ea37b5f2016e5699472a07ddefa34d1db6de09193f0a0934` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/R/Rescue on Fractalus (1984) (Atari) (Prototype) (CC2 Hack).a78 | `a7eb330e37e8eaf4391bf77f3e76b20a19989c3d51fee9c2d656b6dbdb0cccc8` | NTSC | PASS | PASS |
| Atari 7800/R/Rescue on Fractalus (1984) (Atari) (Prototype).a78 | `0cac14d80d1fadc16e577a3c2930d6bb7a5e6be95376ee880b9e61ad15cd7fd4` | NTSC | PASS | PASS |
| Atari 7800/R/Rescue On Fractalus (Prototype) (Correct Header).a78 | `ca7f79ba5e5ce3e741d1742dd023aa1749df8d4132c4bb1cc25a87849759f891` | NTSC | PASS | PASS |
| Atari 7800/R/Rezolve (2).a78 | `b2a856d69bcea8691ed1539f8c96ce3f5ad59a02b001aa13f3090eefcafcc81f` | NTSC | PASS | PASS |
| Atari 7800/R/ReZolve (20141207).a78 | `95e8eec6045faf91af83002b81fa7aabcef7287727b32bb4fc7a17bd02ae3d83` | NTSC | PASS | PASS |
| Atari 7800/R/Rezolve [a].a78 | `b15cb83aa6b13c8dd25b7d865e182055d261971264f603e3830a3c0af8a1b9f3` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/R/Rezolve.a78 | `cd21f0ef49e821ef3edcb79c4b5b52ed72fcb7424aa90dffd42f4055f39ea461` | NTSC | PASS | PASS |
| Atari 7800/R/Rezolve_20150503.a78 | `111e69b2fd387b1162f152f1edfa11db4814c9262d56fa23954fe8b5f3519aa5` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/R/Rider of the Night (20170617).a78 | `7554d2eee956e155dcad9537c1cdc23f8d8048524e5f0a84d54eee3a8250bd5e` | NTSC | PASS | PASS |
| Atari 7800/R/Rip-Off (2012)(NTSC).a78 | `0991c40c2eb529d04a2e0b1eebea485cf6f5f3fb99656b01ebff598585ce0726` | NTSC | PASS | PASS |
| Atari 7800/R/Rip-Off (2012)(PAL).a78 | `1a446c79eb80fea14467cb504055b88ab155d4ee8a10ebb63c65d3b58368f204` | PAL | UNVERIFIED | PASS |
| Atari 7800/R/Rip-Off (Europe) (PacManPlus).a78 | `4c789bf3f8c3d42d46108c19401396ccf17046d7ab920d7bd69162dc546b46c3` | PAL | UNVERIFIED | PASS |
| Atari 7800/R/Rip-Off (NTSC) (20120502).a78 | `b48ff84e5ad1c526b7af1b17c4fd66c96e8a52c871b1af3719dbdeded6b0f244` | NTSC | PASS | PASS |
| Atari 7800/R/Rip-Off (PAL) (20120502).a78 | `6b6670e482df9d10f4384a8ec4b67c411909c87cabf8a0a05382b558decdb0a0` | PAL | UNVERIFIED | PASS |
| Atari 7800/R/Rip-Off (USA) (PacManPlus).a78 | `a7ae4d7e5ca7ae5fa0dca840d2bd3fb2a7c4b592596b866ff059fa84f84dbc7d` | NTSC | PASS | PASS |
| Atari 7800/R/RMT POKEY Player Test (Demo) (20030326).a78 | `fdc8488d31c089d284d6c2a5894faa3f7f9eb4d22074fdcb2bbc52f411d9d3ec` | PAL | PASS | PASS |
| Atari 7800/R/Robbo (20160513).a78 | `9e556fbf72b4918948b745386dd5217043f4bac2318a327796a9889c1e71f984` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/R/Robot Finds Kitten 7800 (V20040320) (PD).a78 | `507bd1b47225a78d458eb93c49b4e6f554f215e7223f254444cbf3a1feec8899` | NTSC | PASS | PASS |
| Atari 7800/R/Robot Finds Kitten 7800 (V20050619) (PD).a78 | `8ba293389dfc6885d3c5d1eb2224a68b8e2493bd48525406b533dfa2bd9ad91d` | NTSC | PASS | PASS |
| Atari 7800/R/Robotron 2084 (1987) (Atari).a78 | `f5fca6e8c489967590a133c443f8cc95ae30fe743c2fd5b44d44ee1858d4ef3f` | NTSC | PASS | PASS |
| Atari 7800/R/Robotron 2084 (NTSC) (Atari) (1987).a78 | `c1c920f87503e1c5904b9627b3e9722e774053de9a4d5c0e38758d8fd01001f2` | NTSC | PASS | PASS |
| Atari 7800/R/Robotron X (Hack).a78 | `60d56d57982f73a2857114629013b7cbe3b11a3f598f6ef7f8b37980e04c2c6a` | NTSC | PASS | PASS |
| Atari 7800/R/Roof Pooper (20161006).a78 | `c840f3f75948315e215d169ddf5184de47b7d9cfca86dd0bf9ae11c9718de2b6` | NTSC | PASS | PASS |
| Atari 7800/R/Rowdytron (Hack).a78 | `0e4325357b01297e65180bf8bac79015c2b271555aec7d1df69f8945a3763ae8` | NTSC | PASS | PASS |
| Atari 7800/R/RPG Tile Demo (v2) (20150925).a78 | `cd51bcc16ffd582ac160e5c7d0df6fec328b6eb2f5825904742b22aed6f70285` | NTSC | PASS | PASS |
| Atari 7800/R/RPGTile Demo (rpgtiledemo.bas) (2015.09.20 02.35).a78 | `37065c646431de2863b411ee3a26199fc5eadeb2bbd0564ca183e83aff6fe6eb` | NTSC | PASS | PASS |
| Atari 7800/S/S1k by vdub_bobby (V20080408) (PD).a78 | `ae61d395838c8a37ea59d51481b8d2301c39f5d8f72641c9886dee41f5bbe391` | NTSC | PASS | PASS |
| Atari 7800/S/S1k by vdub_bobby (V20080409) (PD).a78 | `ad7db7ffc7cc54c51a0294cf1fc95a1aca4935b268c70545e7747f9889b7fa8c` | NTSC | PASS | PASS |
| Atari 7800/S/S1k by vdub_bobby (V20080410) (PD).a78 | `99074f507a63c6dd40631c7489192a7ccac367bd1ca495c30c5ce4e968959681` | NTSC | PASS | PASS |
| Atari 7800/S/S1k by vdub_bobby (V20080410fixed) (PD).a78 | `32707d304b33b7dcb7bc15ca3eb851a97ffeb9aa8e3e2194fd73945a075fb120` | NTSC | PASS | PASS |
| Atari 7800/S/S1k by vdub_bobby (V20080411) (PD).a78 | `93102a081d5a76c4335720816996d24ba012c60bf5819eb31bb44b79b984f51d` | NTSC | PASS | PASS |
| Atari 7800/S/S1k by vdub_bobby (V20080413) (PD).a78 | `782eacbf7c622c13fd53f801337aa58b6321027b8dc5291be8e288785c68368e` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/S/S1k by vdub_bobby (V20080414) (PD).a78 | `d2d3874a3c55f10a3aa79ee1681507d7ad38d607cb70ae98a843b0896bbf344f` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/S/S1k by vdub_bobby (V20080417) (PD).a78 | `506430f9f56a8dad04cf4c252b6a463df3ab8ddba8b4261ecf976a72eac22670` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/S/S1k by vdub_bobby (V20080418) (PD).a78 | `a623463500b0f8e17ab8edd87935aaa72fbbf429702548c775295184d4534fee` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/S/S1k by vdub_bobby (V20080420) (PD).a78 | `cab04cfb536a14a0681e083f91622569411b801eeb1cc67642357c82784bdbba` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/S/S1k by vdub_bobby (V20080422) (PD).a78 | `4c57510ccf85a9170673a29a5f59e8ded6e4944c812e025d744bb2c7a629369c` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/S/S1k by vdub_bobby (V20080422fixed) (PD).a78 | `02e634796a4677d61c309be46dd19a6ced2a00e7194e7c9495cbfc08138e8420` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/S/S1k by vdub_bobby (V20080510) (PD).a78 | `f9b83146af045fbf965cdb600fa0dc2a1e5dafab6bd9a48a046aa0cf6fb66a42` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/S/Salvo (salvo.bas) (2015.03.30 17.24).a78 | `1a0ce58d79d77bbfb8254e3862bef0f06d583d79ae4786831619a8585650695a` | NTSC | PASS | PASS |
| Atari 7800/S/Salvo (salvo.bas) (2015.07.25 17.46).a78 | `d0591f30829f53627b4846f3b49a9e68efaf084dcf64f075c20a64062f6fd1d3` | NTSC | PASS | PASS |
| Atari 7800/S/salvo (salvo.bas) (2015.10.22 15.04).a78 | `b6e988d77449368bf335fbcb99b560f91d0490b6c8d251c115632e4d647e160f` | NTSC | PASS | PASS |
| Atari 7800/S/salvo.bas20160910.a78 | `f25022854c98a47569ba9800d821536f2a921c4a2bc962f9553156036845b8e9` | NTSC | PASS | PASS |
| Atari 7800/S/Santa Simon (20170511).a78 | `2f6cc581a0a835640d1a15cb5bd4862760374a6865499162ef2d2c31803d0e41` | NTSC | UNVERIFIED | PASS |
| Atari 7800/S/Santa Simon by Matthias Luedtke (2006).a78 | `4393f045cf5729c4e1272d2b078d62197e2d3d0a786ce8749bdb533c27fb3203` | NTSC | PASS | PASS |
| Atari 7800/S/Scramble (20140515).a78 | `4b1a9b8ac80fa1fa7cb9524f55a5c129479fbf9ec8aa0b84c4c728cbb42647f4` | NTSC | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120101).a78 | `3d2a61b58b9b6dc35a5f3c1ad533c03fbacb09ca83125fcb3b3bb301fce49da1` | NTSC | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120101PAL).a78 | `840a66ccc34d97c5e376d28bfcecdf51edf2416ed60ea35acdf985ff4422dba1` | PAL | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120102).a78 | `8c7fff030c70b2975de7091e6cbe00b7214c8ceea9e98d2542b836a5a3362ae8` | NTSC | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120102PAL).a78 | `e41ccd2d9668d426d0095024c463066cc6459e761e2985004638675b7bf09e37` | PAL | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120104).a78 | `c2611cb9e7738a02e79cca68a2346a6d075638ddaa34b3bd6700a7c11872d50b` | NTSC | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120104PAL).a78 | `443bf2dc3ee14e6f6489c2bcd56021f6660c8556e3a7d2f47510b363e5d4df3c` | PAL | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120105).a78 | `ee08308e6ac0591cdb24708c7ec5353b9bbf16913829b88b25191bade0ad4868` | NTSC | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120105PAL).a78 | `1889d0f7fb8702f183bd700e0ccc753b54b2592500c1d4daec66d5e2d782d719` | PAL | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120106).a78 | `58d98f5e167841e5c3f932c7ae3f61a9e3fa8f67652202ee9e14fd0c10481fa5` | NTSC | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120106PAL).a78 | `f5c2e2c05021e1357a17e0dc097a04ceddaf335f38d698acc38cc54ca8bc439d` | PAL | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120107).a78 | `3afb22eb35fdcfe63c0801451d074cfe3fe3bbe789020272b19f99fb72183c5f` | NTSC | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120107_rev1).a78 | `ce3c364d265030ac206889edb6321999b9a711795e208bdea390556c544c7a4d` | NTSC | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120107_rev1_PAL).a78 | `94f8d2d6db82c4fcc665606c1d2028fd161b3c03ac9a89352953d4c94f4acf33` | PAL | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120107_rev2).a78 | `2a2bb759291352d004b196edca258670014463df9933f6f76450ce8e96f70215` | NTSC | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120107_rev2_PAL).a78 | `6a623506379773e11afae9207bad26824b65a667a4733f29cd370b6a38653708` | PAL | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120107PAL).a78 | `66092fe484b8db95c382c31e5f3789263a8e2e631f68363a53cccffa3fd6e3ca` | PAL | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120108).a78 | `eedb72bb1b28e0fb46fc6f3ea6459656a14048d550e8abb4c1494a77744beb3f` | NTSC | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120108_rev1).a78 | `3e697c21babc8e8986e9511a0870730f9012cb75f414b374fa0bdffc94f115b7` | NTSC | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120108_rev1_PAL).a78 | `7406108cf8a04659cfdb7be9876aa53dd55304bcebfb7b2c0a820dd745a37442` | PAL | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120108PAL).a78 | `00cf07d66a5ed4c71feee84c3219e9e0d0ba6fb32e70e276918eb384b2ce2233` | PAL | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120109).a78 | `8acc557414e6d7ba2196e25a10d807739a6cb6dec76c777b73c5eb51d1c7fd10` | NTSC | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120109_rev1).a78 | `e494f93c3f9b8758ad313f1fc681c9025623738dd378aba0257ac83fef0d0dca` | NTSC | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120109_rev1_PAL).a78 | `b5b1f2f6434f91f0b52c4c1963f435e8d9730fff15816cb0c007d9a346bc2c07` | PAL | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120109PAL).a78 | `c3cd1a8e1b949a0b18c27a769bdccdb4dbbd0cf67f5e424851ec5afb99b77810` | PAL | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120110).a78 | `e8a45a977eb7f9da282c2c70f34548a370855c049e9b6016b280f0a10079d564` | NTSC | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120110_rev1).a78 | `7dac53aaf53025a4d9b8b6822ef37acbb139a65bbc92d34fa7015908d6fb58f1` | NTSC | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120110_rev1_PAL).a78 | `ddf9bfa62684b5bb7f5690d97786c0384073049daf5456773fe59ad846e5b6f1` | PAL | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120110PAL).a78 | `c5a7748eb44ea5c68884119c048a44497b0d78a734cbbd37ca478cfbace13f46` | PAL | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120114).a78 | `07f45fcec2ed58828dc83ef902aa95f293d350c26faa7364533628451d1616c6` | NTSC | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120114PAL).a78 | `3fb2c135e493b8851675b6df49ed1faca933801c753bc5d58808983dacf91619` | PAL | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120218headerfix).a78 | `76b7828c17afe58542b0a954e01333939e79e6274d071ec842ba2c1c83e9d2a5` | NTSC | PASS | PASS |
| Atari 7800/S/Scramble by Bob DeCrescenzo (V20120218headerfix_PAL).a78 | `26468a3d341a8b3e78136f973fecbf65af7522351f7c675ae7bb768a23d2818a` | PAL | PASS | PASS |
| Atari 7800/S/Scramble Demo by Bob DeCrescenzo (PD).a78 | `b0d19b9bbd683bfe82d0fb7dae3c39d89cf1f0d20f2d27773d6f9ba2cc70fab6` | NTSC | PASS | PASS |
| Atari 7800/S/Scrapyard Dog (1990) (Atari) (PAL).a78 | `c56141a0b7d0175ec3b22783687316334766d795f47434767e376c38e4bc260b` | PAL | PASS | PASS |
| Atari 7800/S/Scrapyard Dog (1990) (Atari).a78 | `678b737bc8cbfda706181c83c3b4a6e63220f3533e1158e558d7a12fbdb54e0b` | NTSC | PASS | PASS |
| Atari 7800/S/Scrapyard Dog (Graphics and Unlimited Lives Hack) (20151121).a78 | `d429ac52798be520879605e1c7683ca276c01ef321af60390d7b8928625639e7` | NTSC | PASS | PASS |
| Atari 7800/S/Scrapyard Dog (Graphics Hack) (20151121).a78 | `a49cf82407f3d26868396257883d00fedd794a1304943e1002e737b0e8c6f2b5` | NTSC | PASS | PASS |
| Atari 7800/S/Scrapyard Dog (NTSC) (Atari) (1990).a78 | `f411415045eb79bba326ea90473034b5c86662284a7410ff93803741d19c0ad5` | NTSC | PASS | PASS |
| Atari 7800/S/Scrapyard Dog (PAL) (Atari) (1990).a78 | `c02895efc8836c3d5a7b38e8ac29259aad17da8674b2556a0f100f265583f30b` | PAL | PASS | PASS |
| Atari 7800/S/Scrapyard Dog (Unlimited Lives Hack) (20160826).a78 | `f908a04f24bdb4cf7324eb5e338a1dd639290221bd143f2ce9310d96a4a2693d` | NTSC | PASS | PASS |
| Atari 7800/S/Scroll Demo (PD).a78 | `bc7ae0de867aee40eafd1a406446a04a99e86d86bb0db825027d4dc2923fa0d6` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/S/Scroll Demo (V20091102) (PD).a78 | `204d5e46c21973d8c5e0ba3000b88fca7fe433cc699c1e89a66feb75369c2fc5` | PAL | PASS | PASS |
| Atari 7800/S/scroll.bas.a78 | `423d26ee1400d092df8732849e59e1e3c6ac0cdbb86b571df76760f70c9e3fd8` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/S/Senso 7800 DX2 by Karolj Nadj (2001) (PD).a78 | `5d493c9ed7393f1be16ed5fdab0fc052bb94ebceb7f84ecf7a8d9e8ba6ff4305` | NTSC | PASS | PASS |
| Atari 7800/S/Senso 7800 DX3 by Karolj Nadj (2003) (PD).a78 | `a6a88ee68f87c340f31cf553e17034a6db8385b62f82073fb1186508e8fdf52b` | NTSC | PASS | PASS |
| Atari 7800/S/Senso 7800 DX4 by Karolj Nadj (2003) (PD).a78 | `ade353dc8d57bc48d7c16b0e51fa9df585d9f5a7b4d0f461261baa60f74dfbba` | NTSC | PASS | PASS |
| Atari 7800/S/Senso 7800 Test 5 by Karolj Nadj (2001) (PD).a78 | `c9fa7623c981b17582e8cad2e70c479e52bdbe26da926eaa3f979f7360e66ea9` | NTSC | UNVERIFIED | PASS |
| Atari 7800/S/Sentinel (1988) (Atari) [!].a78 | `bb3c27080a60e2daa5c974ee34deb6b8bc171cb96a22410b65fcf901a4b31a5f` | NTSC | PASS | PASS |
| Atari 7800/S/Sentinel (1991) (Atari) (PAL) [!].a78 | `3e7b989cdbb2b18d94408835dfc4d8467e5372dc940aad06d336720229088f76` | PAL | UNVERIFIED | UNVERIFIED |
| Atari 7800/S/Sentinel (1991) (Atari) (PAL) [Correct Header] [!].a78 | `52b7f1e8d51426a4c9a09cf98bc9ea210e9295cafb021925b0211faca270ed7e` | PAL | PASS | PASS |
| Atari 7800/S/Sentinel (NTSC Converted) [Correct Header] [!].a78 | `48561aed0b9778ab44df10499f84958700762d3674cd8ce067a9d474f2b0cc9e` | NTSC | PASS | PASS |
| Atari 7800/S/Sentinel (NTSC) (PAL Conversion).a78 | `64ac1fe52cc9302b80c434c3c5ec225ca4406648745438678644ecaed34bc130` | NTSC | PASS | PASS |
| Atari 7800/S/Sentinel (PAL) (Atari) (1991).a78 | `62f6c6d68a3c0eb78e682dccdcec05ed5fca51555cba9515875d33465d90880b` | PAL | PASS | PASS |
| Atari 7800/S/Sentinel (USA) (Proto).a78 | `2a78c13cacc874bdf261e999a5ffe743c0c28401efaf23a47075c836b0c86a3c` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/S/Serpentine (20161029).a78 | `7b1b55a92009c0720ce83af03db2aab95eced2643d7d40bd255bad5c5dcb72c0` | NTSC | PASS | PASS |
| Atari 7800/S/serpentine.20161029.a78 | `be96092c27c4905e64d7448c8ebae7dd39632ecbfa3052bc17699d5b5261b61f` | NTSC | PASS | PASS |
| Atari 7800/S/Shades of things to come....DEFENDER! (Defender) (2015.05.24 12.10).a78 | `bbe2867814f402d8a530bab6a4d6a4b0e899b5564616bd861ffb11ade63b4958` | NTSC | FAIL | UNVERIFIED |
| Atari 7800/S/Shantae Tiles (PlotMap) (20160626).a78 | `469ae455c6a996325576e87dbafec7843ac1caca2db1e4c0d096a734473fa3a2` | NTSC | FAIL | FAIL |
| Atari 7800/S/Shark Attack (Hack) (20130420).a78 | `e87b4c7833dd0635cea14bd915e53332db40d3ab6d6fc343f71edcf3abef3029` | NTSC | PASS | PASS |
| Atari 7800/S/Shatneroids (Graphic Hack)v2.bas.a78 | `642c188197fad1a735bbb39b716fdcb716b6334504dcc84e242b7c01f11758ba` | NTSC | PASS | PASS |
| Atari 7800/S/Shatneroids (Hack) (20160114).a78 | `78f8ea1d8616ced7f7f8a065d5772a2d7ecd86fe11034d51901ac7179209df62` | NTSC | PASS | PASS |
| Atari 7800/S/shatneroids.bas20140720.a78 | `3172e5d5997f65ea55ed0d7c22b754dba2c4f2b1b410088ba4f6e088cd704c8f` | NTSC | PASS | PASS |
| Atari 7800/S/Shatneroids.bas20140721.a78 | `4ffbefb149138e3d66c5001368c22c5e6dbc76659846804160dcdb04870e3228` | NTSC | PASS | PASS |
| Atari 7800/S/Shatneroids.bas20151201.a78 | `1fa0cbb01af22c81afbbcd81388d2773c96fcd6330a2919bb5ce99878e2ade2f` | NTSC | PASS | PASS |
| Atari 7800/S/Shatneroids.bas20160115.a78 | `85a4f6505bb02f322588c8136d2774d3e8444e22ff76f99b5c7d06df8e43a619` | NTSC | PASS | PASS |
| Atari 7800/S/SHMUP7800.a78 | `dd345f9f45ea6fc855f2bc1888995ad382ac034d5820d406a08b416f656ab30a` | NTSC | PASS | PASS |
| Atari 7800/S/Shoot the UFO 2015 (20150328).a78 | `f7865e04ca671fe6ed2ed50564da7dcb007e6ae4f1b2f583647110999dce1650` | NTSC | PASS | PASS |
| Atari 7800/S/Shoot the UFO 2015 (stufo15) (2015.03.17 14.14).a78 | `817f1f16e22c6f8e42da0edb6d8eee7f84d97d7ce11c946d40efce9eb0d40ab2` | NTSC | PASS | PASS |
| Atari 7800/S/Shoot the UFO 2015 (stufo15e) (2015.03.28 10.22).a78 | `402b721815b71e9b097a51a6c1f31609ffbd1c05c7c4597ae1d7aeb86e6ecb79` | NTSC | PASS | PASS |
| Atari 7800/S/Sick Pickles (20170628).a78 | `d8e235057567c659d2deb1877f691d43ce51d9ec992f9f0b72143d061386a6e5` | NTSC | PASS | PASS |
| Atari 7800/S/Simple (Sample) (20140301).a78 | `cf706a37c147a72b41e8fbc92c283c9b360d97fd6e36986e2a492bde9f8c4b49` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/S/Sirius (Tynesoft) (Prototype-NTSC).a78 | `3fdce3c2c4545851b7ca684c5208a29982d1ed3022260ddec3c693eac039a6b5` | NTSC | PASS | PASS |
| Atari 7800/S/Sky Scraper 2115 (20170706).a78 | `8a401977291722affaed00cee44ba2ad4adbf9ac7a526daf1f6c76ec41b751a2` | NTSC | PASS | PASS |
| Atari 7800/S/Slime Time (Hack) (20170221).a78 | `b5ede89bfe5f5ec1a67b0e33e73cd5ea4524fb75ab23824368d7d5a30d7bee9c` | NTSC | PASS | PASS |
| Atari 7800/S/slimetime.a78 | `2734fecfa086d12feca3689c1eb38b4f15358c174bec282b72c660a80fee85cc` | NTSC | PASS | PASS |
| Atari 7800/S/Slinkipede (NTSC) (Hack) (20151206).a78 | `0960180f3ddf24fd802f9f2c4328aea5d85c51b0816c9e4fe751df6a9166d4c0` | NTSC | PASS | PASS |
| Atari 7800/S/Slinkipede (PAL) (Hack) (20151206).a78 | `40367d622a76b5bf30afdb641fcaff68d67bc23fb3b56157d0d1ef0b13906945` | PAL | PASS | PASS |
| Atari 7800/S/Slinkipede (TBall) (Hack) (20151206).a78 | `3bcb68a8b1075a30a0c0e1d6134d793eec83641624b83bc658641e3534230d74` | NTSC | PASS | PASS |
| Atari 7800/S/Slinkipede_NTSC_16K.a78 | `e97f7b26b95f5c6e51f25468f94a2236d1c1e29308ef3509a741d26f34294ee4` | NTSC | PASS | PASS |
| Atari 7800/S/Slinkipede_PAL_16K.a78 | `0e1ba52a677d51827544c091113e79275dcd00425e1a0975d60f8c0459f8d8cd` | PAL | PASS | PASS |
| Atari 7800/S/Slinkipede_TBALL_16K.a78 | `046211c010d11b80096201a7ce47fae793cc45c405c5b071b9d275557a67450b` | NTSC | PASS | PASS |
| Atari 7800/S/Slots (20141221).a78 | `7f010e1ce168ebfa0ea095f63e34e467e57d9fd424ec835c4122fd92e9d8f5a0` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/S/Small Sprite Demo 2 - Animations by Heaven_TQA (V20040117) (PD).a78 | `c1cbad1e1b2ac14ba90aa7bdb96f7e8ae4890765f224095458bc3bae9ee8629f` | NTSC | PASS | PASS |
| Atari 7800/S/Small Sprite Demo by Heaven_TQA (V20040117) (PD).a78 | `e473aeb82e451f870b036f8a74337c67d477a5232f8f6db10162fe30b93e1c99` | NTSC | PASS | PASS |
| Atari 7800/S/Smasteroids (20140712).a78 | `fabbdc8f5f39ef87642f520e257d35d3a8832c40aa73b6b4865f5d4c4911a1b9` | NTSC | PASS | PASS |
| Atari 7800/S/SMB Screen (PlotMap) (20160626).a78 | `dea1493279d5a830d642392ed32d30fd7fbdf56b7c0775daf6e857271480b21b` | NTSC | PASS | PASS |
| Atari 7800/S/Snack Attack - Pac-Man Hack (2013).a78 | `3a2fed70ad282d00762e5b027ee345d40052089660642feb731db9f74eb6e041` | NTSC | PASS | PASS |
| Atari 7800/S/Snapper (Hack) (20130420).a78 | `6ad1cdd98ce3fb73fb491c349572a2d3227924394af8c58258dcece89bffb104` | NTSC | PASS | PASS |
| Atari 7800/S/Snapper - Pac-Man Hack (2013).a78 | `fccfabdaca38b758715348b3866b5f41b8ccd876b47263ac1ad381fe037da486` | NTSC | PASS | PASS |
| Atari 7800/S/snapper.a78 | `959b6f11d31933c6e826cbc86eea64ff9bfc08b8da9ffc35eeecd9ffbb2f404c` | NTSC | FAIL | PASS |
| Atari 7800/S/Snow Day (Jr. Pac-Man Hack) [a1].a78 | `b599bafec9b38d3932c0ec3a82858f9cedb4b8437e4e2b35ad2eacccd31df98a` | NTSC | PASS | PASS |
| Atari 7800/S/Snow Day (Jr. Pac-Man Hack).a78 | `bfe921ed28e1689b43c96f3df941336731865d57e9d3b6eccd5da688709183ac` | NTSC | PASS | PASS |
| Atari 7800/S/Soccer 2 (20140614).a78 | `ad2df74991a54f65268a1a80405febf0597185fc9cd43d73afd746d832609d8e` | NTSC | PASS | PASS |
| Atari 7800/S/Soft Cell (Proper MESS Header).a78 | `3f26d9457f685d6fe42cb2cb529ba78ae7039e7dbec756a3dbeeb2cf56b53e6f` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/S/Soft Cell - Tainted Love (Music Demo) (20140311).a78 | `aabf57b94b297fb4c742f89d5c2fea8c49d6d6dbe3274771a948edc00c637ecd` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/S/Sound Test (20140608).a78 | `373f71a5d69ee4b309f720bfe39541d2109df6de55f3fd126fa0881473c953aa` | NTSC | PASS | PASS |
| Atari 7800/S/Space Duel (NTSC) (20071014).a78 | `f09290945e63ba2c8d9d7961fca590dfd7b3ab737ee7d5e8888e0fc15def0841` | NTSC | PASS | PASS |
| Atari 7800/S/Space Duel (PAL) (20071014).a78 | `d5f6590187b5d33cebbe87b9d5efe55a8c9ebfa8895448305e3699f547e6fc0b` | PAL | PASS | PASS |
| Atari 7800/S/Space Duel (V20070826).a78 | `a36753389db50c3decf8e478735a71a8ba210c3c356ec9168c261e6c8d9ccab9` | NTSC | PASS | PASS |
| Atari 7800/S/Space Duel (V20070903).a78 | `e744ce02104c420821618c9afd67dd28098d66a03368e1997f46c59dffd5075d` | NTSC | PASS | PASS |
| Atari 7800/S/Space Duel (V20070903_old).a78 | `a54c71db81f7a1ed42cb75a8ea30a80b7240ba6253b498bda1c1a8390d92c0fe` | NTSC | PASS | PASS |
| Atari 7800/S/Space Duel (V20070926).a78 | `890c5a6ae7da1d5f4414e4870d50527433a8908d0a915485ac113f0aa9e2c5a1` | NTSC | PASS | PASS |
| Atari 7800/S/Space Duel (V20071004).a78 | `e5372a01fa471c3c1101af44393fc50d91028d62f0fb94eb188845bfc7961ce0` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/S/Space Duel (V20071009).a78 | `05e5e4827667804bebdcf5531aae8bcef93f20e7b5cd5026aac9d35e5934e43f` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/S/Space Duel (V20071011).a78 | `d9296e528f16f504790afb074caab9e38c1db848cb4f14bf96733c0733900bf6` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/S/Space Duel (VFinal_NTSC).a78 | `828d2a1d7784adc7c4b850eca060e6d4e8275451ec1f7e74eae3e287c93539f4` | NTSC | PASS | PASS |
| Atari 7800/S/Space Duel (VFinal_PAL).a78 | `bb39c2131cd3f52bc95f2049bebb4d03c30babbdec6d73d29e6cfdaf5c5772fd` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/S/Space Duel (VWIP1).a78 | `249ee8505be08297eddce29614117cb7314f8c9a3ead28a069d9f1e3b2c55795` | NTSC | PASS | PASS |
| Atari 7800/S/Space Duel (VWIP2).a78 | `b2e008e05739f6c173af0c64dae36edd91fe93e598f10f10e87e839347218e94` | NTSC | PASS | PASS |
| Atari 7800/S/Space Invaders (NTSC) (20080801).a78 | `82d1e8aed29c230f0a88b2849662f1e233cb92bf038f4cd68c96ce6799235ed1` | NTSC | PASS | PASS |
| Atari 7800/S/Space Invaders (PAL) (20080801).a78 | `df540e73443eb8d5a569bd5f7f7ca6c07443f75e37dcf563e7d8cd6c56fb5902` | PAL | PASS | PASS |
| Atari 7800/S/Space Invaders 7800 by Bob DeCrescenzo (NTSC) [t1] (99 Lives).a78 | `6ca498d259ae2bbdcf4c9b447cb7474a23a2720831a9c6122757552721062117` | NTSC | PASS | PASS |
| Atari 7800/S/Space Invaders 7800 by Bob DeCrescenzo (PAL) [t1] (99 Lives).a78 | `cef1991b049abdb3a27b6e610b699f3800579bab2f66503ba6dec65e2505458b` | NTSC | FAIL | PASS |
| Atari 7800/S/Space Invaders 7800 by Bob DeCrescenzo (VFinal_Fixed_NTSC).a78 | `bbe381d9f1e26bb686a36ac8bd3492c55bc084290312e248d67a9de714b163dc` | NTSC | PASS | PASS |
| Atari 7800/S/Space Invaders 7800 by Bob DeCrescenzo (VFinal_Fixed_PAL).a78 | `6ffaae5b2b51e22f3303591fd0038eb5ffc79b1d4b2d7593315ab761fdfc8f5c` | NTSC | PASS | PASS |
| Atari 7800/S/Space Invaders 7800 by Bob DeCrescenzo (VFinal_NTSC).a78 | `16774ca92719eefc4085cc827190572027d492e6d8920fb1e154ea2183e6e218` | NTSC | PASS | PASS |
| Atari 7800/S/Space Invaders 7800 by Bob DeCrescenzo (VFinal_PAL).a78 | `9d700b7eb97c4dc99afaff21a1053796b9ede556461726c3dc17c9e55f60ac62` | NTSC | PASS | PASS |
| Atari 7800/S/Space Invaders 7800 by Bob DeCrescenzo (Vunknown).a78 | `eeacca8e41b20a8cbc23ff56220ce0ade418ea3f40689500635b578d38402667` | NTSC | PASS | PASS |
| Atari 7800/S/Space Invincivaders (Hack) (PAL).a78 | `31cbc57eddb65a96eaa82d3adc1a1aea4da35d8f224e7d260da6c59313741a43` | NTSC | FAIL | PASS |
| Atari 7800/S/Space Invincivaders (Hack).a78 | `e96bf2beb6e8bb1ea2a0ba4e7ed9c5022c42515d5205bb37b2c7dfe56647ff1c` | NTSC | PASS | PASS |
| Atari 7800/S/Space Junk (NTSC) (Hack) (20131209).a78 | `94d1a71103106f9f7888c3a6f6923dcd9846dd817efdd53a8df2b17710618462` | NTSC | PASS | PASS |
| Atari 7800/S/Space Junk 32K (2013-12-08).a78 | `1a09092ebfd212eb234cfd90d8352ba70bcaed01435910f76cdd75b65b979c5d` | NTSC | PASS | PASS |
| Atari 7800/S/Space Pong (NTSC) (Hack) (20131130).a78 | `f1dd14719bba30f0ba80d3bef460b14665091165316dfb4707cf1e1d42646d35` | NTSC | PASS | PASS |
| Atari 7800/S/Space War by Eric Ball (V20030930) (PD).a78 | `a7635464beadab4a0e85fb50c4e2be9d448e278e8cebac82261eafa11e985270` | NTSC | PASS | PASS |
| Atari 7800/S/Space War by Eric Ball (V20031018) (PD) [a1].a78 | `dd6ad5fffc5cad4818997fac358fc9cde223072067d21296ffffeb178270927b` | NTSC | PASS | PASS |
| Atari 7800/S/Space War by Eric Ball (V20031018) (PD).a78 | `cfc106b13b3c0f070be73482bf630cc843391be27dd8d50b007b90b46cf18ade` | NTSC | PASS | PASS |
| Atari 7800/S/Space War by Eric Ball (V20040318) (PD) [a1].a78 | `63fd60b20d1fba593e1b1204c7ee12bb485bc5e870dfb5db2a155a7d5a0dc191` | NTSC | UNVERIFIED | PASS |
| Atari 7800/S/Space War by Eric Ball (V20040318) (PD).a78 | `660ecc13fa1f7bdeefce4d191cdfa090d360a5a7b9e4bbed94ec756b870d2738` | NTSC | UNVERIFIED | PASS |
| Atari 7800/S/Space War by Eric Ball (V20070319) (PD).a78 | `3dd9320aa67d5a8c753b1fd3a86b210a3305923ca6923dde5f42a9647f031687` | NTSC | PASS | PASS |
| Atari 7800/S/Space War by Eric Ball (V20070321) (PD).a78 | `8c87eaf9cd0aee805aa4c7fd604b50f7448a92f6c0f1edf412d4569a1f466718` | NTSC | PASS | PASS |
| Atari 7800/S/Spacepong 32K (NTSC)(2013).a78 | `1e807976d8e404221627a2012880607db1f752383eb11f547c9ddffc9e145a16` | NTSC | PASS | PASS |
| Atari 7800/S/Spacewar! (20070321).a78 | `0586390b6e50f0b09293cdb8ce5ea0987ead627929c6cf6b0e85d7aa1f2553dc` | NTSC | PASS | PASS |
| Atari 7800/S/Specman (Hack) (20130420).a78 | `67f5d6bdc42781d22279dc51acc4ed757ac3844b52309263872a4884a883f525` | NTSC | PASS | PASS |
| Atari 7800/S/specman.a78 | `d8564e75f7238f2a49b13803c345875de01925b3966fc8685b48d413759faced` | NTSC | FAIL | PASS |
| Atari 7800/S/Spikes Added (V20091118).a78 | `8924af9df8c6167320ec09314311faa7100f2dd4d3fd42267f5644270e51d80c` | PAL | PASS | PASS |
| Atari 7800/S/Split Mode (Demo) (20150107).a78 | `fe6b42325fe81cc33b787d2d6b931e18897c8d6ed6494246e97745fdbba0d529` | NTSC | PASS | PASS |
| Atari 7800/S/splitmode.bas.a78 | `7da50a7ed0cb0fe6d8fa403a378c3ce631d87bc545bc506fda9a1d34682b380d` | NTSC | PASS | PASS |
| Atari 7800/S/Star Wars 7800 (Hack) (20070927).a78 | `bf1ad7ae01344dcc8bd15febb55b5e3e315fc14fc26859c6cd00d91be467ae9c` | NTSC | PASS | PASS |
| Atari 7800/S/Star Wars X (Xevious Hack).a78 | `f3948a26f3c03a842144b552a6d8f245f7b96fabed881aa51a2f5320f4520e9c` | NTSC | PASS | PASS |
| Atari 7800/S/Styverson (Picture Demo) (20170126).a78 | `70691dc2ac7fbfc1f2f5dba4c45b7755998c412047bb6734874a22fd53966bdb` | NTSC | PASS | PASS |
| Atari 7800/S/Summer Games (1987) (Atari) [!].a78 | `d4be3f34914726a8962df98c4be64f5108bc740d318f238593cfa25beb18ff2e` | NTSC | PASS | PASS |
| Atari 7800/S/Summer Games (NTSC) (Atari) (1987).a78 | `e3bb23d492cdf3595ffeaec7596d6473bbe5eaacd09b87151385eab1a077eae4` | NTSC | PASS | PASS |
| Atari 7800/S/Super Circus Atari Age (NTSC) (Joystick) (POKEY 0450) (20170611).a78 | `fba94e9f7032fe9ed7447f1f504f55b270dfd81bda29216009ea8a612203c2fc` | NTSC | UNVERIFIED | PASS |
| Atari 7800/S/Super Circus Atari Age (NTSC) (Joystick) (POKEY 4000) (20170611).a78 | `f709218f4ba1c15091a4504abcc145dfeaf6303d2b7948e73438df500ca36f8c` | NTSC | UNVERIFIED | PASS |
| Atari 7800/S/Super Circus Atari Age (NTSC) (Paddle) (POKEY 0450) (20170611).a78 | `3d3353a95871ae4d673f3f592b0b660e187228a7c3b9d496aaa805cd4033ee6a` | NTSC | UNVERIFIED | PASS |
| Atari 7800/S/Super Circus Atari Age (NTSC) (Paddle) (POKEY 4000) (20170611).a78 | `efce153176846ebba87c840edf5c35ab4985d0043ee3da97b09c7bd8d5f8b78b` | NTSC | UNVERIFIED | PASS |
| Atari 7800/S/Super Circus Atari Age (PAL) (Joystick) (POKEY 0450) (20170611).a78 | `7d204f1b9b5a1b306712c9f2b270c0d6c3c4eb7149d1be8dfe26c08b511d8fd6` | PAL | PASS | PASS |
| Atari 7800/S/Super Circus Atari Age (PAL) (Joystick) (POKEY 4000) (20170611).a78 | `fb362d37ddb4f95e03cd364221a4df2bc6548948b961ca961b3b93c85c6d3659` | PAL | PASS | PASS |
| Atari 7800/S/Super Circus Atari Age (PAL) (Paddle) (POKEY 0450) (20170611).a78 | `e1a979507253acd39409c8d89fe19f26e2ecd4bb4556491baa738735b28dec29` | PAL | PASS | PASS |
| Atari 7800/S/Super Circus Atari Age (PAL) (Paddle) (POKEY 4000) (20170611).a78 | `f36366c0a995ecdb1f1839e1c3dcc13b5bbb9d178a4202d22acc44114f9e27a6` | PAL | PASS | PASS |
| Atari 7800/S/Super Circus AtariAge (XM Enhanced).a78 | `e87e96c30192b8bc154850ea42abab07d9f28079181b0c4cb69bcd7bdea8105b` | NTSC | UNVERIFIED | PASS |
| Atari 7800/S/Super Circus AtariAge by Bob DeCrescenzo (NTSC).a78 | `d4f944e5fc7938a9f86e002543bc67b9e9f2e41b967306ca2118d88f9cbe6bc5` | NTSC | UNVERIFIED | PASS |
| Atari 7800/S/Super Circus AtariAge by Bob DeCrescenzo (PAL).a78 | `aa3bbdcf022a968858513265418e94c1fe3ab2dbbd1e2b332cfa1d54b2b59068` | PAL | PASS | PASS |
| Atari 7800/S/Super Cobra (Hack) (20120503).a78 | `e27419e915c03c47c21bb7a4da41eeee34166378cfb1bf194d060031ca397630` | NTSC | PASS | PASS |
| Atari 7800/S/Super Cobra (Scramble Hack) (gambler172).a78 | `d5c287ccd71362de522ea9f3aa660444a28f313e2b82701eac4a4e227049ea6c` | NTSC | PASS | PASS |
| Atari 7800/S/Super Cobra - Scramble Hack (2012).a78 | `ea937f123608573aec8ecd6b17d98959a60058612a481ee99062ba208ad5e553` | NTSC | PASS | PASS |
| Atari 7800/S/Super Huey UH-IX (1989) (Atari) (PAL).a78 | `4b9f9b95a63713d01b250d6631c121f64705fbf5ffb9091f3215666430a4542e` | PAL | PASS | PASS |
| Atari 7800/S/Super Huey UH-IX (1989) (Atari).a78 | `74c66f2b346d63d2c095c538be0c3d11db55830fb89eeb6ff9e737c1ec589c65` | NTSC | PASS | PASS |
| Atari 7800/S/Super Huey UH-IX (NTSC) (Atari) (1989).a78 | `707805fb334a37afdb4cd01e6270d231728c92c88c612efa4aadad602504de46` | NTSC | PASS | PASS |
| Atari 7800/S/Super Huey UH-IX (PAL) (Atari) (1989).a78 | `392aa0c40fe8f73cd7493fe19c44302ec5727accb39d4e955678bc490ca36ebf` | PAL | PASS | PASS |
| Atari 7800/S/Super Huey UH-IX (USA).a78 | `76dfce561449cfc207536d7076413f0627021ad0363e73884e8b4cd7f0925c7e` | NTSC | PASS | PASS |
| Atari 7800/S/Super Pac-Man (NTSC) (20081010).a78 | `a8a92ea4fe209f983f3263cfb7d0f7ea4dbdd66cac69598fb635c39401217202` | NTSC | PASS | PASS |
| Atari 7800/S/Super Pac-Man (PAL) (20081010).a78 | `82647cea364eb09030ef142e1d8815302d1cc2fd80b4c4ecf5ef0a1f244a854e` | PAL | PASS | PASS |
| Atari 7800/S/Super Pac-Man by Bob DeCrescenzo (V20081031WIP).a78 | `481ee4ffb9803dc151a81667370c989c7d4a403c4d02d3c175be25f54bfc546e` | NTSC | PASS | PASS |
| Atari 7800/S/Super Pac-Man by Bob DeCrescenzo (V20081031WIP_PAL).a78 | `58948c812502af9633cea6a61d1f90b3cae2677e77d1f5f2b2904cf01bede672` | NTSC | PASS | PASS |
| Atari 7800/S/Super Pac-Man by Bob DeCrescenzo (V2008xxxx).a78 | `1da25d4d8eb333c4d8153681b996a75128dee47b33856187e4f677958619b2de` | NTSC | PASS | PASS |
| Atari 7800/S/Super Pac-Man by Bob DeCrescenzo (V2008xxxx_PAL).a78 | `d7995522e39695e4af31d599025dfb9f4493798e73b1628edc496c6f5d4a19c9` | NTSC | PASS | PASS |
| Atari 7800/S/Super Skateboardin' (1989) (Absolute) (PAL).a78 | `b311a6d81ea1a7e161ff9a61af26e218e03868d83842bfeac6be6f8992e2e4d7` | PAL | PASS | PASS |
| Atari 7800/S/Super Skateboardin' (1989) (Absolute) [!].a78 | `db45236a0ccf962c41b93de8725c9db4d96884b24d7cf6c7dbad0b0ccd8e20f1` | NTSC | PASS | PASS |
| Atari 7800/S/Super Skateboardin' (1989) (Absolute) [o1].a78 | `06612fbfcd593325b352c3d22f9bbf82c35ca198c6b31af3e0b1825cfbb3c61c` | NTSC | PASS | PASS |
| Atari 7800/S/Super Skateboardin' (NTSC) (Absolute) (1989).a78 | `6c03667e718202bb5ccc3c885fd00ce42f399c1e1692e45a3a2a30b6e269746c` | NTSC | PASS | PASS |
| Atari 7800/S/Super Skateboardin' (PAL) (Absolute) (1989).a78 | `e008b1de941df605b15fc87daf0a6a1ec2c73d524a82fcf014d3cf858052dcc3` | PAL | PASS | PASS |
| Atari 7800/S/Super Stunt Cycle (V19881118).a78 | `586fe9fdd61cd4c95094cff406eabf532abb5360e3879e03b3666dc931d5f5a3` | NTSC | PASS | PASS |
| Atari 7800/S/SuperCir(PAL).a78 | `61e1c6e30b94c03761a84bcdb8376b3ac2b88eeff77cd8500e11cb895250c127` | PAL | PASS | PASS |
| Atari 7800/S/SuperCir_001.a78 | `65f527a6bb135ea618561092d9e12dc55ad2992531625578ab7f8644d290a40d` | NTSC | UNVERIFIED | PASS |
| Atari 7800/S/SuperCobrahack.a78 | `87ff4c6aeabcd740782146b5f96309f95c17b7ade657b7ff87ed979d0021e24f` | NTSC | FAIL | PASS |
| Atari 7800/S/Swing1 Demo (PD).a78 | `c0c98f7ef5ed3bf0a99ffd7eafc8656fcb3971e4d14eb1c91a0e73c8fb93f8ba` | NTSC | UNVERIFIED | PASS |
| Atari 7800/S/Swing1 Demo (V20040112) (PD).a78 | `247a7d0e225a0c1edbe7c823ce95c35b86b12e28353f6c13d3c47138b689c00b` | NTSC | FAIL | PASS |
| Atari 7800/S/Symbolic Debugger & Downloader (1988) (Atari) (Crypt Hack).a78 | `bee5017813a1596c112886c92cc245ff35bd42c941242b9435c0db061a0533e2` | NTSC | PASS | PASS |
| Atari 7800/T/Tank Command (1988) (Froggo) [!].a78 | `859f544a7b5f613aa23c9d6595860b7ba38503efc84f5fb60992e9e6774b3430` | NTSC | PASS | PASS |
| Atari 7800/T/Tank Command (1988) (Froggo) [b1].a78 | `b869cff8cff4e444c3851e9b3cce4e4d0e08a8d1daa30b0db254310f9fff4fec` | NTSC | PASS | PASS |
| Atari 7800/T/Tank Command (1988) (Froggo) [o1].a78 | `275024b5e51b2d029fe056abde20b94027b54719f774b652acbbf99481bb7588` | NTSC | PASS | PASS |
| Atari 7800/T/Tank Command (Color+Sprite+Title) (128K) (Hack) (20141225).a78 | `d8ec08caa4c9e36ea2623c2b3cb978029727ec7eaeb4393bdad627387a02f8a2` | NTSC | PASS | PASS |
| Atari 7800/T/Tank Command (NTSC) (Froggo) (1988).a78 | `b0dd3d912aa7591f0b334e2ea2e072f343be9ca8d996d3d9297e83fa4591b1ba` | NTSC | PASS | PASS |
| Atari 7800/T/Tank Command - Box 32K by KevinMos3 (Hack).a78 | `a1de5fd3b5a9c083c129a916ecd75027c352fc14c938db03b110a7f72275edb6` | NTSC | PASS | PASS |
| Atari 7800/T/Tank Command - Color Edit 128K by KevinMos3 (Hack).a78 | `a4cfd712f496d9d0923621ac2234304adb33f25d9f56a0b6dfd1db909be5b6ea` | NTSC | PASS | PASS |
| Atari 7800/T/Tank Command - Color+Sprite Edit 64K by KevinMos3 (Hack).a78 | `bdcf6d3ea9c13d9b3a1cb05e3d5b2ba41641b4ae3b286923a712d0413b911d0b` | NTSC | PASS | PASS |
| Atari 7800/T/Tank Command - Color+Sprite+Title Edit 128K by KevinMos3 (V20141221) (Hack).a78 | `cdee3db77d9a68de6252f96e7d3c4180287979fb5797bcae08412d2acf4d5415` | NTSC | PASS | PASS |
| Atari 7800/T/Tank Command - Color+Sprite+Title Edit 64K by KevinMos3 (V20141221) (Hack).a78 | `3d2d74d1bffaf5225a9cc8de1a16962526ddacc2853d86cb4ab4a6afb95bccf1` | NTSC | PASS | PASS |
| Atari 7800/T/Tank Command - Explosions 32K by KevinMos3 (Hack).a78 | `8c369652ca7184533307d37c09c76b1b3a55546385bdab91c7897dac199121f2` | NTSC | PASS | PASS |
| Atari 7800/T/Tank Command - Explosions1 32K by KevinMos3 (Hack).a78 | `704837bd80cb500e8a2d05e42d5f3b9da5ca777e923ac89da48c4cc4a0dae934` | NTSC | PASS | PASS |
| Atari 7800/T/Tank Command - Midnight Run 128K by KevinMos3 (Hack) [f1] (MESS).a78 | `a3d8fb34929be20e8235050e94756c3e337725158a7da4bf846b003f71fb979b` | NTSC | PASS | PASS |
| Atari 7800/T/Tank Command - Midnight Run 128K by KevinMos3 (Hack).a78 | `cecd40bed599d9409971773ac19b282ece395348fcc82630149817e7218eda0c` | NTSC | PASS | PASS |
| Atari 7800/T/Tank Command - Midnight Run 32K by KevinMos3 (Hack).a78 | `1fa03617eb3200d85cde004a21917829edfb033570e7754367d575f05cc67f4d` | NTSC | PASS | PASS |
| Atari 7800/T/Tank Command - Midnight Run by KevinMos3 (V29141221) [f1] (MESS).a78 | `86d9a0c11a2bf83685702673c1b43a071f6bad4b0bef89129779fb5e4df205ae` | NTSC | PASS | PASS |
| Atari 7800/T/Tank Command - Scheme 1 128K by KevinMos3 (Hack).a78 | `f0022ce381847d68737cdf7c55452b35e3b7345acb7f5b423435e9aeec12c742` | NTSC | PASS | PASS |
| Atari 7800/T/Tank Command - Scheme 1 32K by KevinMos3 (Hack).a78 | `3cf08d2f8841cac8b9fbae68dc1c8b7c7cf28d83d9a0093247f7e22e818c0c90` | NTSC | PASS | PASS |
| Atari 7800/T/Tank Command - Scheme 2 128K by KevinMos3 (Hack).a78 | `424649719bf5f4cb00d84e9e863aa1670e77b56a2e07adc71874bbdcccc5466b` | NTSC | PASS | PASS |
| Atari 7800/T/Tank Command - Scheme 2 32K by KevinMos3 (Hack).a78 | `c93c632f47c34ccdf87a035a697fea5222fb0f7e89fe4ebce15a0a8bf14c33df` | NTSC | PASS | PASS |
| Atari 7800/T/Tank Command - Scheme 3 128K by KevinMos3 (Hack).a78 | `62afec38ee9aa5f5b3affaf8ed1251f61ca5999f81513048f659215dc3b01c8c` | NTSC | PASS | PASS |
| Atari 7800/T/Tank Command - Scheme 3 32K by KevinMos3 (Hack).a78 | `ba336dcb7fe523e20be9c39d1ca0f91c9c8b79ab069b0d51005aa665679b6b87` | NTSC | PASS | PASS |
| Atari 7800/T/Tank Command - Scheme 4 32K by KevinMos3 (Hack).a78 | `3af9d960ddd12a05d6a9630f04d998fc9797773bed36d59e69b796fdedbb44ea` | NTSC | PASS | PASS |
| Atari 7800/T/Tank Command - Scheme 7 32K by KevinMos3 (Hack).a78 | `0b9969fc2e01c7cff4b1bdf8e69adda9d6eb1e3eebe4711ba877404d0ba51da2` | NTSC | PASS | PASS |
| Atari 7800/T/Tank Command - Scheme 8 32K by KevinMos3 (Hack).a78 | `beb7a58fb31e07eaeafb4be70e44df8bf95071052da4ccb9467c2968419cc76b` | NTSC | PASS | PASS |
| Atari 7800/T/Tempest (BBC X-Port 1) (v1_00F) (20100324).a78 | `3beac3e6547f5337262325c0c3cc4556ee493bc0439424a01154485592c48710` | NTSC | PASS | PASS |
| Atari 7800/T/test_beta.bas.a78 | `af50983f042a7af0026bfa8ca9ffcbf2a1aab8ab93c96a0d70e4ef1fede9314f` | NTSC | PASS | PASS |
| Atari 7800/T/test_beta2.bas.a78 | `1a2fc9b375c7c5e25cb736df23368ebd6f9d1d0596633329c006b7ff5dc9c5e1` | NTSC | PASS | PASS |
| Atari 7800/T/test_beta4.bas.a78 | `85dbb4a6a8c5d7c2fde5341002b83772bc98e627dd1b4dc6cfdfe9a114081389` | NTSC | PASS | PASS |
| Atari 7800/T/TiME Salvo (20160910).a78 | `d72b51a495c0715ed946a5620425dcf82d8bdc805c497dc0afe46bf67379dcf3` | NTSC | PASS | PASS |
| Atari 7800/T/Tinymon 7800 (Memory Tool) (20151218).a78 | `031c44f2e6aef3837225db4c1427c138bfb3fd48970e2b7f6b2674711d35f6ea` | NTSC | PASS | PASS |
| Atari 7800/T/Titan-Man by Justin De Lucia (Ms. Pac-Man Hack).a78 | `4c66edb4d1db3ee40149adc39b4fa91ebd4f6721f76f82fc77bbebf48f3e1629` | NTSC | FAIL | PASS |
| Atari 7800/T/Titanman (Hack) (20130420).a78 | `f8835fe945ffb833d58eed579df1f3f02a86508394dc9e21dac89e0c68bfbf26` | NTSC | PASS | PASS |
| Atari 7800/T/Title Match Pro Wrestling (1989) (Absolute) (PAL).a78 | `ed06208b43ed7ce30c3a9c453d71d3e1a7bf99ee1f4e029eb9f7116bdd20d0a7` | PAL | PASS | PASS |
| Atari 7800/T/Title Match Pro Wrestling (1989) (Absolute) [!].a78 | `ea25071d8c5cdcc80148ec0944a641720cf42d86a2930c9439741005a6beb94d` | NTSC | PASS | PASS |
| Atari 7800/T/Title Match Pro Wrestling (1989) (Absolute) [o1].a78 | `65d7f19b7151e6500da4e66e9e64dacf483dc551ba30ff1533196c9624db9062` | NTSC | PASS | PASS |
| Atari 7800/T/Title Match Pro Wrestling (NTSC) (Absolute) (1989).a78 | `8a6d012bc05779843c42bd65e33532726a12fd1ae8414a403a328bf0f2961fd3` | NTSC | PASS | PASS |
| Atari 7800/T/Tomcat - The F-14 (1989) (Absolute) (PAL).a78 | `3548b7026ea481b42acfcb88b532cd9758c131a015e411387627a6bd6fcfd9ef` | PAL | PASS | PASS |
| Atari 7800/T/Tomcat - The F-14 (1989) (Absolute) [!].a78 | `1ebf0c66d803dc5e2ab3987a9c92514757a46489b73c7102920a9b7277192436` | NTSC | PASS | PASS |
| Atari 7800/T/Tomcat - The F-14 Fighter Simulator (NTSC) (Absolute) (1989).a78 | `f220d51187d2b04943d464453b637aeec102f2490e390a80536c407c372ae021` | NTSC | PASS | PASS |
| Atari 7800/T/Tomcat - The F-14 Fighter Simulator (PAL) (Absolute) (1989).a78 | `325a3dce2e27ce3477496aa8d86cc3c1ea1b28644d7b94182c09bbf50707e25d` | PAL | PASS | PASS |
| Atari 7800/T/Touchdown Challenge (20140610).a78 | `c4201e14a1c60a76fc1f56ddad03a13192cfd40b3e4043dc90a3f2020a097447` | NTSC | PASS | PASS |
| Atari 7800/T/Touchdown Football (1988) (Atari).a78 | `1d7114a709d2fa0e21ae95b00adda93595283def16dbea981924c1e0ff47df27` | NTSC | PASS | PASS |
| Atari 7800/T/Tower Toppler (1988) (Atari) (PAL).a78 | `9fbd280c8d5ebe2d904a7ff7059f2dffc81266aa89aec94a68613a6e6d1434e5` | PAL | PASS | PASS |
| Atari 7800/T/Tower Toppler (1988) (Atari) [!].a78 | `1afc084ee2ccc3ec66abd1886886c93334874d4822a9b9b48c04cd863b9086a6` | NTSC | PASS | PASS |
| Atari 7800/T/Tower Toppler (1988) (Atari) [o1].a78 | `d0a6894865e8cbc4826da44b60594f9155f5f3ac63cd2166ed3183442b4ed41c` | NTSC | PASS | PASS |
| Atari 7800/T/Trapper by RSS Bot (V20111021).a78 | `7ac75c52f881a6041f8a6e10652f6f814e69e7016c7ce93cd66b3e4bc6cab628` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/T/Trix Brix (No Level 13) (NTSC) (Joystick) (Hack) (20131118).a78 | `6336bfa1dc2f526e8e8bf8aef21413ed5673ee2bd9f4144308cc16219b79e136` | NTSC | PASS | PASS |
| Atari 7800/T/Trix Brix (No Level 13) (NTSC) (Paddle) (Hack) (20131118).a78 | `9331d20619fd3424e83ec44bf353577e5088eddd6e01f795c7bbfe9664caeca0` | NTSC | PASS | PASS |
| Atari 7800/T/Trix Brix (NTSC) (Joystick) (Hack) (20131118).a78 | `d818bee9e7b3e1ba635782360c81d56d370d2a2c0c1c13df8d64032f0ab5cf4a` | NTSC | PASS | PASS |
| Atari 7800/T/Trix Brix (NTSC) (Paddle) (Hack) (20131118).a78 | `65f20772bfb30ecdd16c90306eff090422e4f504cd2d28aa797ab745577b0d86` | NTSC | PASS | PASS |
| Atari 7800/T/Trix Brix 16K (NTSC)(2013)(level 13 removed).a78 | `b38a29b0c534700c2603e9064b4b378ffadac9a9d50013adaf3b6083f836b757` | NTSC | PASS | PASS |
| Atari 7800/T/Trix Brix 16K (NTSC)(2013).a78 | `2790f6677a5cdc544f7456f8e5edc190f291ef4fce07159aac769a899d26ac4c` | NTSC | PASS | PASS |
| Atari 7800/T/Tubes (20050809).a78 | `8741445e5545da8f829405bb17c5d497c3bb2a7399d73b71996fa592b37d859d` | NTSC | PASS | PASS |
| Atari 7800/T/Tubes by Bruce Tomlin (V2004) (PD).a78 | `fa068bfafda7513961f68a69a5950bf9d18ed5afcfb6aee6f2d8113b9ad7682e` | NTSC | PASS | PASS |
| Atari 7800/T/Tubes by Bruce Tomlin (V20041103) (PD).a78 | `3e982c143b218f7db9ff7c8c7d3bda1c3e5b7712dfb65f9e18a46848aeadd6bb` | NTSC | UNVERIFIED | PASS |
| Atari 7800/T/Tubes by Bruce Tomlin (V20041103_Signed) (PD).a78 | `f42c8e93e243cda447cf50a22d2f00d005ffe8c3642f49857ca10847c27a35d2` | NTSC | PASS | PASS |
| Atari 7800/T/Tubes by Bruce Tomlin (V20050405) (PD).a78 | `05f116eaf5e0ba2235454642cbb42dbb3d89a7a162fc61e50df0075fce727f79` | NTSC | PASS | PASS |
| Atari 7800/T/Tubes by Bruce Tomlin (V20050807) (PD).a78 | `f1b89f8fbfd2108a1c0250150ecde5a83abe4de964f6f4593019590139a37d15` | NTSC | PASS | PASS |
| Atari 7800/T/Tubes by Bruce Tomlin (V20050809) (PD).a78 | `59538b5963dd3ed49b9488f622f91441fe8c6b118c5834981ceb74d78e9d59d9` | NTSC | PASS | PASS |
| Atari 7800/U/UFO Invaders (Hack) (PAL).a78 | `fb08a40bec8da48704b7308b2fe517f65dfd84cca8d76f4d63f4aacc70661fb5` | NTSC | FAIL | PASS |
| Atari 7800/U/UFO Invaders (Hack).a78 | `ffffc069043f20bf039a31ca0afede2dea403fe2a84def5fead9c7ee84a42e05` | NTSC | PASS | PASS |
| Atari 7800/U/UFO! (20091213).a78 | `1b8b75a47a4b72459c76d490b393aac851b2b428298dd7cde90cae01f0cd66e5` | NTSC | PASS | PASS |
| Atari 7800/U/UFO! by Steve Scavone (PD).a78 | `49d4a908105beca66f2f946a3d278d5968b469d4065106cf6798da700b9a04b9` | NTSC | PASS | PASS |
| Atari 7800/U/Ultra Pac-Man (Fast Unlimited Lives Hack) (20060526).a78 | `ece58890ec459715307ff591bd5fe22682512c0a09e2a600d3a81f8c44dcddf3` | NTSC | PASS | PASS |
| Atari 7800/U/Ultra Pac-Man (Hack) (20050619).a78 | `5799089a3540649dbef7c1e964f23ce8b8ee793890cabcae977d7a3a2d95f077` | NTSC | PASS | PASS |
| Atari 7800/U/Ultra Pacman by Bob DeCrescenzo (Older) (PD) [t1] (Fast).a78 | `689f269f79878da37ef8176fb7802b40f0e5f3906101bff236f7100304f107be` | NTSC | PASS | PASS |
| Atari 7800/U/Ultra Pacman by Bob DeCrescenzo (PD) [t1] (Fast).a78 | `ecab7b08c5b72ebc58d402300b31e796f50148c02e20cb9d6e1e9d5960d62858` | NTSC | PASS | PASS |
| Atari 7800/U/Ultra Pacman by Bob DeCrescenzo (PD).a78 | `241bc39f2fde4b8c236b9aed2a42570d564f032f2fcd6c427d841cdea4b65f40` | NTSC | PASS | PASS |
| Atari 7800/U/Upside Down Ms Pac-Man (Hack) (20090718).a78 | `4eafb4de82d4367d4cc66c017af6d5489f829a5e46b9fe86ebb55aee42a3fcde` | NTSC | PASS | PASS |
| Atari 7800/U/Upside Down Pac-Man (Hack) (20090718).a78 | `ef8b8f488560bc9d69256f1d167790c7560b809e567727235d7b5f72a5dc3eab` | NTSC | PASS | PASS |
| Atari 7800/V/Visage - Mind of a Toy (Music) (PD).a78 | `9364fb6457fc35b5e3714865462bd1afba2f32089ac798a9977fbd486c86cd06` | NTSC | PASS | PASS |
| Atari 7800/W/Waka Waka (Hack) (20130503).a78 | `ab949e145bf5cbecd9f0924d4710c1a96a16a4497dd30a0a04bc34044d8671b2` | NTSC | PASS | PASS |
| Atari 7800/W/Waka Waka - Pac-Man Hack (2013).a78 | `8b23b255352250d0ee6012a13044d7bd4b2e20b1f6f794896b222e29522716d2` | NTSC | PASS | PASS |
| Atari 7800/W/WarBirds (20091213).a78 | `b1149897b5f3114bcb368d8f09e3040ce380ec64c3a1867aa3f3e2bfb7a96846` | NTSC | PASS | PASS |
| Atari 7800/W/WarBirds by Steve Scavone (PD).a78 | `e59f04ab1757b6e09b80d3199926da554665c63af1aaa4e32f991630956e86f2` | NTSC | PASS | PASS |
| Atari 7800/W/Wasp! (Standard Edition) (20090923).a78 | `7276617384bff3d4377b9f828506f9b4e8c52dd74da720fb3a1b5a53e0dd899c` | NTSC | PASS | PASS |
| Atari 7800/W/Wasp! by Mark Ball (V20090402_1.01) (PD).a78 | `c1112a25b7776cb9c6e86d541d6e4e9e9913f377f5cc30c51737efc88bf73ca6` | NTSC | FAIL | PASS |
| Atari 7800/W/Wasp! by Mark Ball (V20090404_1.02) (PD).a78 | `d085314f7d81c7e821d684258c40d9e36e98f22d58b116bac1a625b94781b070` | NTSC | PASS | PASS |
| Atari 7800/W/Wasp! by Mark Ball (V20090404_1.03) (PD).a78 | `d9809a6eae207d82059a6bfb1ec2ceac6a3efc3f93b63002b98990d1497e0d56` | NTSC | PASS | PASS |
| Atari 7800/W/Wasp! by Mark Ball (V20090405_1.04) (PD).a78 | `2cb084128eb727b203ac14eba0fac2a4306666ae13bd059ee94b8a95b80d8faf` | NTSC | PASS | PASS |
| Atari 7800/W/Wasp! by Mark Ball (V20090407_1.05) (PD).a78 | `f4dc35cad81ca48857a2e1063e95d8a9f935e6142cd9b1414c0b999ba5d0fceb` | NTSC | PASS | PASS |
| Atari 7800/W/Wasp! Standard Edition by Mark Ball (PD).a78 | `2181514d01a3eecb97d06d11ab28af5c65b3126775b8cdc6a70c68dbcca3ad08` | NTSC | PASS | PASS |
| Atari 7800/W/Water Ski (1988) (Froggo) [b1].a78 | `3913d1ae3aeb4601bafeb140199c94fc83815168c91c92fd784443cd3a43286f` | NTSC | PASS | PASS |
| Atari 7800/W/Water Ski (1988) (Froggo) [o1].a78 | `ac278648374faab3d0e911a4e3b047a8b7b45eaf5da27a83167957b0781b7fa5` | NTSC | PASS | PASS |
| Atari 7800/W/Water Ski (1988) (Froggo).a78 | `206e567607c6a8b392194bfcac9c5dc4228fb6783f5c7fe2f4bb1ea23c87bafe` | NTSC | PASS | PASS |
| Atari 7800/W/Water Ski (Color Edit 128k) (Hack) [t1].a78 | `631d99414d989c4e53c65542275cf30b3fcfe4686e091a35d2f760d05e8582e6` | NTSC | PASS | PASS |
| Atari 7800/W/Water Ski (Color Edit 128K) (Hack).a78 | `6310f4fc1b8ee035dd3c9caf5114e9e21ab20011a4f32f96d2c913f4ea6948d9` | NTSC | PASS | PASS |
| Atari 7800/W/Water Ski (Color Edit 64k) (Hack).a78 | `84ea3cd6e0dbd5ed3bb1c4a98ede70014a3df62317e390a09ab59b20b98c4e7f` | NTSC | PASS | PASS |
| Atari 7800/W/Water Ski (NTSC) (Froggo) (1988).a78 | `ad5f4a8241a0bbdb988aec0b37c4e7ee9cf0145ed320fd997c64c5e84fa73c8d` | NTSC | PASS | PASS |
| Atari 7800/W/Water Ski (Title+Color+Realign 128k) (Hack) [t1].a78 | `a1c1e5272696d1a53e38ccf416ccc9d085303fe0b6f789dc323adde7e6623853` | NTSC | PASS | PASS |
| Atari 7800/W/Water Ski (Title+Color+Realign 128k) (Hack).a78 | `31b4843ed85d2569a593064ee0e4de8952e2ef43bf009bb168d1b8ca6c725738` | NTSC | PASS | PASS |
| Atari 7800/W/Water Ski (Title+Color+Realign 64k) (Hack).a78 | `4bd46d1e1e3f619932a23d1594483c0bdee26a34690c2679449ca900c1892961` | NTSC | PASS | PASS |
| Atari 7800/W/Water Ski (Title+Color+Realign) (Trained) (128k) (Hack) (20130224).a78 | `5e6d47a590bab6040ba1fab2e2561b9fd3385153915bf733d9fa742c7d2f9f7e` | NTSC | PASS | PASS |
| Atari 7800/W/Winter Games (1987) (Atari) [!].a78 | `3179a7b62b79f8fe8d35fd7a7dd096ba2429b165bf51f5645853b68b269de352` | NTSC | PASS | PASS |
| Atari 7800/W/Winter Games (1987) (Atari) [a1] (Less Sounds).a78 | `5210f3fc67b706855b9e8331a728467b4fffe8ab2e1b1a7aa1c2b3da9d537ef4` | NTSC | PASS | PASS |
| Atari 7800/W/Winter Games (NTSC) (Atari) (1987).a78 | `1ed6a0a83c1c658be5a53625090332411da8a05faaca6c2d1890c2a2e9b42378` | NTSC | PASS | PASS |
| Atari 7800/W/WIP.a78 | `f30befcd5d63e30da9d4a1f994357be11aa776116f9d8415c50813e48300d073` | NTSC | PASS | PASS |
| Atari 7800/W/Working Title - Draker Quest (test_beta2.bas) (2015.03.16 16.31).a78 | `cc759f06ed45482e942a49a21eee9150029d4950c285ce09f37eaf496dcb0e47` | NTSC | PASS | PASS |
| Atari 7800/W/Working Title - Draker Quest (test_beta2.bas) (2015.03.20 17.17).a78 | `4eda6fdfee90c6786f6a7899d4c534952ceb782e16e855be53371a4206abcdbc` | NTSC | PASS | PASS |
| Atari 7800/W/Working Title - Draker Quest (test_beta2_pal.bas) (2015.03.01 18.07).a78 | `18df3e4d5549370fad406233aea34118adf288cb5306ee77c136c4266e6409dc` | NTSC | PASS | PASS |
| Atari 7800/W/Working Title - Draker Quest (test_beta3.bas) (2015.05.22 03.36).a78 | `336f8bd1ea1d8525bb9c0002ac79ed7abff65150b04991a3a86cf795651d287c` | NTSC | PASS | PASS |
| Atari 7800/W/Working Title - Draker Quest (test_beta4.bas) (2015.05.29 22.28).a78 | `25e094d3c8b9bebe67a6d764f45d66fd5ce4c843d55f0911e920a9ef8bf6582c` | NTSC | PASS | PASS |
| Atari 7800/W/World Cup (Hack) (20140614).a78 | `507e348d080539875247919eefd7ecc79fc77003cd64ee19768782afd43eefd9` | NTSC | PASS | PASS |
| Atari 7800/W/Worm! (v1_16F) (20100307).a78 | `1e4d1e3fa3e5614cdf3d07d64a6113f27ed546ba4a6721d7cc78dba5180e17c6` | NTSC | PASS | PASS |
| Atari 7800/W/Worm! by Mark Ball (V1.09_20100220).a78 | `972a1325f3b474aaa35a8caced0d82273ecfd6fe624d1125d4e27a41fb2b86a2` | NTSC | PASS | PASS |
| Atari 7800/W/Worm! by Mark Ball (V1.11_20100224).a78 | `19061c4edfdd12465c8be24008bfc815dee35b0280b881c7b78fd1ca58c127b8` | NTSC | PASS | PASS |
| Atari 7800/W/Worm! by Mark Ball (V1.12_20100225).a78 | `27c083418ae84454f00a4977b35576f2fb9299d3eede92f01d4d53cc70209cb8` | NTSC | PASS | PASS |
| Atari 7800/W/Worm! by Mark Ball (V1.14_20100226).a78 | `294ba32bb04917395dfd05da3846a931a6f69ab7ed2a846fedadbea8c14064ae` | NTSC | PASS | PASS |
| Atari 7800/W/Worm! by Mark Ball (V1.15_20100302).a78 | `4192678a987aa48c27863eff0aa6e5fb6ad02cfc777f008e289ab2bf9e8773bd` | NTSC | PASS | PASS |
| Atari 7800/W/Worm! by Mark Ball (V1.16_20100307).a78 | `5540a7fbeda83f2253b471b31783e3f7c50079c2b145eeae6d52c2b61b4e7b57` | NTSC | PASS | PASS |
| Atari 7800/W/Wormy Demo (320B Mode) (20070415).a78 | `a11fb968a7d8fcfcf9eccd5efd27a306e404ba2ee7048fe00993dfddc67676f7` | NTSC | UNVERIFIED | UNVERIFIED |
| Atari 7800/W/WWE Title Match (Alt Colors) (Hack) (20121010).a78 | `f7b52c40e51d1d8e4e536f830f03c32b0e714977f3867110d5ccd43cd635f537` | NTSC | PASS | PASS |
| Atari 7800/W/WWE Title Match (Alt Colors) (Hack).a78 | `cdd96aac7e980ed5ba4cfbf288450a1f02bdf28d0c87d3b4806e737b9f0600d4` | NTSC | PASS | PASS |
| Atari 7800/W/WWE Title Match (Hack).a78 | `1c7ed38b4750c1b064363b9937cd94beafbfcd728596356d76bb4d0bc3955fb6` | NTSC | PASS | PASS |
| Atari 7800/X/Xenophobe (1989) (Atari) (PAL).a78 | `be8d85014f5801c0f94c5d765022b6eff28e1a5ae42d090bb35456f030078a03` | PAL | PASS | PASS |
| Atari 7800/X/Xenophobe (1989) (Atari) [!].a78 | `cde32492d08bd6623097bae210ca030da220d0288bd779940bcd7301ab7cf9a4` | NTSC | PASS | PASS |
| Atari 7800/X/Xevious (1987) (Atari) (PAL).a78 | `cef70ad1787bf111aa36cebe93dad758ce56d77ec1975cf7a4fb97d69042a16b` | PAL | PASS | PASS |
| Atari 7800/X/Xevious (1987) (Atari) (Prototype).a78 | `4e783cd95b28541af6701efd190c5346617e163ce8fc7ecda09ff19c4d6a1d87` | NTSC | PASS | PASS |
| Atari 7800/X/Xevious (1987) (Atari).a78 | `bec51deeb3735791ccb49dc1dbe484988b4302d207266b3a495f4117715eebdf` | NTSC | PASS | PASS |
| Atari 7800/X/Xevious (NTSC) (Atari) (1987).a78 | `a4385a7b29570c72656a281f6911aed9df3a67eb36cf6f4d6d7461c57ef3c1c8` | NTSC | PASS | PASS |
| Atari 7800/X/Xevious (Title and Color Hack) (20130319).a78 | `84b9504625402fd0b9826a95b018889b8e82a4d4b7b649251c92e96c3591226d` | NTSC | PASS | PASS |
| Atari 7800/X/Xevious - Title Edit (Hack) [t1].a78 | `2e4bb93ace74f8275b53f3070d959ff07ab5d43fe4ccb7fbb02438373c2cd036` | NTSC | PASS | PASS |
| Atari 7800/X/Xevious - Title+Color Edit (Hack) [a1].a78 | `5dac1cac1a3104911fe9178ef2c533a1fe7600a1f7328b80b9f94d7019c3c59c` | NTSC | PASS | PASS |
| Atari 7800/X/Xevious - Title+Color Edit (Hack) [a2].a78 | `9728a0f9c2a7c5190972af556755965f3fd60ed65c40e65cc1ecd6a520b7c075` | NTSC | PASS | PASS |
| Atari 7800/X/Xevious - Title+Color Edit (Hack).a78 | `ddd4aea40ba7110cf2cc6e205a9ef722612dd2a106ef82b04cffbf184fa03526` | NTSC | UNVERIFIED | PASS |
| Atari 7800/X/Xevious Insane (V20061120) (Hack).a78 | `bb0676f8968fcd1b424a11bfe3bed9004615eeddd806eee1ac61ee86a7f44b59` | NTSC | PASS | PASS |
| Atari 7800/X/Xevious Insane (V20061126) (Hack).a78 | `62c5c92af88c3b6187c49fdae82b83569f2ab5a1f2a6a274e35f689d5089d425` | NTSC | PASS | PASS |
| Atari 7800/X/Xevious Insane (V20061220) (Hack).a78 | `aabb6622b667d08f6a98491251668b6f20d25bfa075029b21995773d03080fe6` | NTSC | PASS | PASS |
| Atari 7800/X/Xevious Insane (V20070102) (Hack).a78 | `e19d99d88c8844edfda8d3a6f7ab93ba9c57cc421219e7dc452a64308d7ac2d3` | NTSC | PASS | PASS |
| Atari 7800/X/Xevious Insane (V20070102old) (Hack).a78 | `702684167a5d8f171b1270a3d09c51f61158b126610de61a0c3ae445cfa6f07f` | NTSC | UNVERIFIED | PASS |
| Atari 7800/X/Xevious X (Hack) (PAL).a78 | `9ebfeaf2a37065b132e867cce185e6b795f2d48960f793449500cd6de4f679c4` | PAL | PASS | PASS |
| Atari 7800/X/Xevious X (Hack).a78 | `a058b53f8519fc58eb633046233659405d158414d91a57d9571feb474dc02ede` | NTSC | PASS | PASS |
| Atari 7800/X/Xevious X (PAL) (Hack) (20130304).a78 | `70c381aaa94e401fbc213bee10cef8973550ef494b59c2e294eb2ab6700d11fd` | PAL | PASS | PASS |
| Atari 7800/X/Xmas Time (Hack) (20061225).a78 | `517de5a42cd4540e8fec4d1b0cd8be2aba334f32c8339ab65975db70d4c9bbc3` | NTSC | PASS | PASS |
| Atari 7800/X/XmasTime (V20061225) (Beef Drop Hack).a78 | `48bceabcb1d3aaadd4469e78c1d4239f317eac7e41575d8705ffea484eaa18cb` | NTSC | PASS | PASS |
| Atari 7800/Y/YPS Quest (Hack) (20140712).a78 | `c5399372aa02cc2af6d751807e2134a236236144bdab5c02b724cf8f48e1db91` | NTSC | FAIL | PASS |
| Atari 7800/Z/Zelda Demo (V20020623).a78 | `ffd9e905bed30460cea428ec3c8b33f384de8f5bea6a2316ce643681839a057c` | PAL | PASS | PASS |
| Atari 7800/Z/Zelda-like (Demo) (20091107).a78 | `4d45658a3fb52313a29545a522021eaa1835d3eb5210be84bbdd5b9b1a06ed9c` | NTSC | UNVERIFIED | PASS |
| Atari 7800/Z/Zevious (V20130310) (Xevious Hack).a78 | `426ce4607cd3a24adb19d7241fc6a8b85f0e212bb9457a151cfbacbb00a8f2aa` | NTSC | FAIL | PASS |
| Atari 7800/Z/Zevious (V20130311) (Xevious Hack).a78 | `83f46a6df4d61f08ab91758a9175e56011d6a47b96f081c0a1ac51a604c16206` | NTSC | FAIL | PASS |
| Atari 7800/Z/Zevious (V20130321) (Xevious Hack).a78 | `df850cef3ed8b119cd90bb36ce9303382b399978b53739ef436641d4dd23ef3b` | NTSC | FAIL | PASS |
| Atari 7800/Z/Zevious (V20130326) (Xevious Hack).a78 | `43c6a05e4e1e3a7ea324438651dd8be6c2c62ef78788541863f71bf84563a82c` | NTSC | FAIL | PASS |

### Invalid images and unsupported specialized hardware

These entries are retained in the full collection denominator, but are separated from ordinary emulator startup failures.

| ROM file (archive-relative) | SHA-256 | Region | BIOS | Bypass |
| --- | --- | --- | --- | --- |
| Atari 7800/A/Alien Brigade (1990) (Atari) [b1].a78 | `80687f2cb67cf68a7e636d57d03e4216b17d86615a9a0d74df70122ea094c01f` | NTSC | BAD DUMP | BAD DUMP |
| Atari 7800/D/Double Dragon (1989) (Activision) [b1].a78 | `e8386b2acc740be942b806b00c1db6da9bb160b1f06c9768f0b164cc82811b00` | NTSC | BAD DUMP | BAD DUMP |
| Atari 7800/S/Symbolic Debugger & Downloader (1988) (Atari).a78 | `016ab9dec9d103b706ad3643e5f1770fde6410cbe6c2249d35b1aaa618d8d3ac` | NTSC | UNSUPPORTED | UNSUPPORTED |

## Interpretation and limitations

The emulator is experimental; these results assess startup only. Firmware authentication may reject unsigned or region-mismatched cartridges. This test does not establish behavior on physical hardware, completion of a full game, accurate sound, controller hot-plug, special peripheral behavior or all manual expansion profiles. The initial dual-mode sweep is complete. Unverified outcomes remain candidates for longer runs, targeted controller input, alternate configurations and independent hardware review. No ROMs, firmware, save data, sweep screenshots or audio captures are distributed in the release source.
