# cmc-decomp

A matching decompilation of Yu-Gi-Oh! Capsule Monster Coliseum (PS2, USA, SLUS-20940), in progress.

This project is AI-assisted: AI agents (Anthropic's Claude) write the C and the tools, at the
direction of the repository's owner.

No game data is included: you need your own copy of the game. Setup and build steps are in
[docs/building.md](docs/building.md); credits are in [CREDITS.md](CREDITS.md).

## Progress

<!-- progress:begin -->

![Each part of the executable as rows of 8 KB blocks of code, filled by how much of each block is in C. 23.86% of all code is linked from C.](progress/chunks.svg)

Percentages are of code bytes; function counts in brackets. Written by the build
(`tools/progress.py`) from objdiff's report.

zlib, libpng and Alchemy are compiled with the CodeWarrior build their code was made with
(`docs/compiler-id.md`); the Sony SDK and libc stay in assembly.

| Part | Code | Functions | Linked (in C, in the build) | Matched one by one |
|---|---:|---:|---:|---:|
| zlib and libpng | 91 KB | 164 | 99.38% (149) | 99.38% (149) |
| Alchemy | 1,362 KB | 7,570 | 33.21% (5,263) | 34.08% (5,475) |
| Sony SDK and libc (assembly for now) | 184 KB | 873 | 0.00% (0) | 0.00% (0) |
| Total | 1,637 KB | 8,607 | 33.14% (5,412) | 33.87% (5,624) |

The game and the CodeWarrior runtime were built with a CodeWarrior build that is not
public. Their functions are matched with the reconstructed compiler, the public
2.3-991202 build with four byte patches and two passes ported from 2.3.3-000906
(`tools/mwcc_patch`), so they are counted apart.

| Part | Code | Functions | Linked (in C, in the build) | Matched one by one |
|---|---:|---:|---:|---:|
| Game | 1,201 KB | 3,310 | 11.29% (1,649) | 11.47% (1,651) |
| CodeWarrior runtime | 10 KB | 45 | 13.85% (25) | 15.79% (27) |
| Total | 1,211 KB | 3,355 | 11.31% (1,674) | 11.51% (1,678) |

All code: 2,847 KB in 11,962 functions, 23.86% linked (7,086) and 24.36% matched one by one (7,302).

<!-- progress:end -->
