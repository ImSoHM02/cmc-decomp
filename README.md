# cmc-decomp

A matching decompilation of Yu-Gi-Oh! Capsule Monster Coliseum (PS2, USA, SLUS-20940), in progress.

This project is AI-assisted: AI agents (Anthropic's Claude) write the C and the tools, at the
direction of the repository's owner.

No game data is included: you need your own copy of the game. Setup and build steps are in
[docs/building.md](docs/building.md); credits are in [CREDITS.md](CREDITS.md).

## Progress

<!-- progress:begin -->

![Each part of the executable as rows of 8 KB blocks of code, filled by how much of each block is in C. 44.78% of all code is linked from C.](progress/chunks.svg)

Percentages are of code bytes; function counts in brackets. Written by the build
(`tools/progress.py`) from objdiff's report.

zlib, libpng and Alchemy are compiled with the CodeWarrior build their code was made with
(`docs/compiler-id.md`); the Sony SDK and libc stay in assembly.

| Part | Code | Functions | Linked (in C, in the build) | Matched one by one |
|---|---:|---:|---:|---:|
| zlib and libpng | 91 KB | 164 | 99.38% (149) | 99.38% (149) |
| Alchemy | 1,362 KB | 7,570 | 67.22% (6,985) | 67.22% (6,985) |
| Sony SDK and libc (assembly for now) | 184 KB | 873 | 0.00% (0) | 0.00% (0) |
| Total | 1,637 KB | 8,607 | 61.46% (7,134) | 61.46% (7,134) |

The game and the CodeWarrior runtime were built with a CodeWarrior build that is not
public. Their functions are matched with the reconstructed compiler, the public
2.3-991202 build with four byte patches and two passes ported from 2.3.3-000906
(`tools/mwcc_patch`), so they are counted apart.

| Part | Code | Functions | Linked (in C, in the build) | Matched one by one |
|---|---:|---:|---:|---:|
| Game | 1,201 KB | 3,310 | 22.31% (2,117) | 22.31% (2,117) |
| CodeWarrior runtime | 10 KB | 45 | 13.85% (25) | 13.85% (25) |
| Total | 1,211 KB | 3,355 | 22.24% (2,142) | 22.24% (2,142) |

All code: 2,847 KB in 11,962 functions, 44.78% linked (9,276) and 44.78% matched one by one (9,276).

Readability: a function counts as named unless it still has a placeholder name
(`func_`, `vfuncXX`, `script_op_<table>_<n>`), and as commented when a comment ends
just above its definition or `INCLUDE_ASM` line. Types and fields are counted in the
part's `src/` and `include/` folders; fields are the declarations with an offset comment
(pads left out).

| Part | Functions | Named | With a comment above | Types named (Unk* left) | Fields named (unkXX left) |
|---|---:|---:|---:|---:|---:|
| Game | 3,310 | 51.99% | 66.77% | 118 (350) | 1,643 (589) |
| Alchemy | 7,570 | 46.78% | 13.36% | 671 (45) | 1,862 (1) |
| CodeWarrior runtime | 45 | 28.89% | 13.33% | 12 (0) | 0 (0) |

<!-- progress:end -->
