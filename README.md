# cmc-decomp

A matching decompilation of Yu-Gi-Oh! Capsule Monster Coliseum (PS2, USA, SLUS-20940), in progress.

This project is AI-assisted: AI agents (Anthropic's Claude) write the C and the tools, at the
direction of the repository's owner.

No game data is included: you need your own copy of the game. Setup and build steps are in
[docs/building.md](docs/building.md); credits are in [CREDITS.md](CREDITS.md).

## Progress

<!-- progress:begin -->

![Each part of the executable as rows of 8 KB blocks of code, filled by how much of each block is in C. 10.51% of all code is linked from C.](progress/chunks.svg)

Percentages are of code bytes; function counts in brackets. Written by the build
(`tools/progress.py`) from objdiff's report.

zlib, libpng and Alchemy are compiled with the CodeWarrior build their code was made with
(`docs/compiler-id.md`); the Sony SDK and libc stay in assembly.

| Part | Code | Functions | Linked (in C, in the build) | Matched one by one |
|---|---:|---:|---:|---:|
| zlib and libpng | 91 KB | 164 | 99.38% (149) | 99.38% (149) |
| Alchemy | 1,362 KB | 7,570 | 9.23% (2,369) | 18.01% (3,397) |
| Sony SDK and libc (assembly for now) | 184 KB | 873 | 0.00% (0) | 0.00% (0) |
| Total | 1,637 KB | 8,607 | 13.18% (2,518) | 20.49% (3,546) |

The game and the CodeWarrior runtime were built with a CodeWarrior build that is not
public. Their functions are matched with the reconstructed compiler, the public
2.3-991202 build with one documented patch (`tools/mwcc_patch`), so they are counted
apart.

| Part | Code | Functions | Linked (in C, in the build) | Matched one by one |
|---|---:|---:|---:|---:|
| Game | 1,201 KB | 3,310 | 6.96% (1,200) | 7.31% (1,218) |
| CodeWarrior runtime | 10 KB | 45 | 0.00% (0) | 0.00% (0) |
| Total | 1,211 KB | 3,355 | 6.91% (1,200) | 7.25% (1,218) |

All code: 2,847 KB in 11,962 functions, 10.51% linked (3,718) and 14.86% matched one by one (4,764).

<!-- progress:end -->
