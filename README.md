# cmc-decomp

A matching decompilation of Yu-Gi-Oh! Capsule Monster Coliseum (PS2, USA, SLUS-20940), in progress.

No game data is included: you need your own copy of the game. Setup and build steps are in
[docs/building.md](docs/building.md); credits are in [CREDITS.md](CREDITS.md).

## Progress

<!-- progress:begin -->

Percentages are of code bytes; function counts in brackets. Written by the build
(`tools/progress.py`) from objdiff's report.

zlib, libpng and Alchemy are compiled with the CodeWarrior build their code was made with
(`docs/compiler-id.md`); the Sony SDK and libc stay in assembly.

| Part | Code | Functions | Linked (in C, in the build) | Matched one by one |
|---|---:|---:|---:|---:|
| zlib and libpng | 91 KB | 164 | 99.38% (149) | 99.38% (149) |
| Alchemy | 1,362 KB | 7,567 | 6.23% (1,456) | 13.90% (2,366) |
| Sony SDK and libc (assembly for now) | 184 KB | 873 | 0.00% (0) | 0.00% (0) |
| Total | 1,637 KB | 8,604 | 10.69% (1,605) | 17.07% (2,515) |

The game and the CodeWarrior runtime were built with a CodeWarrior build that is not
public. Their functions are matched with the reconstructed compiler, the public
2.3-991202 build with one documented patch (`tools/mwcc_patch`), so they are counted
apart.

| Part | Code | Functions | Linked (in C, in the build) | Matched one by one |
|---|---:|---:|---:|---:|
| Game | 1,201 KB | 3,310 | 2.73% (429) | 3.03% (441) |
| CodeWarrior runtime | 10 KB | 45 | 0.00% (0) | 0.00% (0) |
| Total | 1,211 KB | 3,355 | 2.71% (429) | 3.00% (441) |

All code: 2,847 KB in 11,959 functions, 7.30% linked (2,034) and 11.09% matched one by one (2,956).

![progress](progress/all.svg)

<!-- progress:end -->
