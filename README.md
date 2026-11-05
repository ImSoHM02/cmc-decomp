# cmc-decomp

A matching decompilation of Yu-Gi-Oh! Capsule Monster Coliseum (PS2, USA, SLUS-20940), in progress.

No game data is included: you need your own copy of the game. Setup and build steps are in
[docs/building.md](docs/building.md); credits are in [CREDITS.md](CREDITS.md).

## Progress

<!-- progress:begin -->

Percentages are of code bytes; function counts in brackets. Written by the build
(`tools/progress.py`) from objdiff's report.

| Part | Code | Functions | Linked (in C, in the build) | Matched one by one |
|---|---:|---:|---:|---:|
| Game | 1,201 KB | 3,310 | 0.00% (0) | 0.00% (0) |
| CodeWarrior runtime | 10 KB | 46 | 0.00% (0) | 0.00% (0) |
| zlib and libpng | 91 KB | 164 | 0.00% (0) | 0.00% (0) |
| Alchemy | 1,362 KB | 7,552 | 0.00% (0) | 0.00% (0) |
| Sony SDK and libc (assembly for now) | 183 KB | 873 | 0.00% (0) | 0.00% (0) |
| All code | 2,846 KB | 11,945 | 0.00% (0) | 0.00% (0) |

![progress](progress/all.svg)

<!-- progress:end -->
