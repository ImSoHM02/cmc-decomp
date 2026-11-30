# cmc-decomp

A matching decompilation of Yu-Gi-Oh! Capsule Monster Coliseum (PS2, USA, SLUS-20940), in progress.

This project is AI-assisted: AI agents (Anthropic's Claude) write the C and the tools, at the
direction of the repository's owner.

No game data is included: you need your own copy of the game. Setup and build steps are in
[docs/building.md](docs/building.md); credits are in [CREDITS.md](CREDITS.md).

## Progress

<!-- progress:begin -->

![Each part of the executable as rows of 8 KB blocks of code, filled by how much of each block is in C. 45.05% of all code is linked from C.](progress/chunks.svg)

Percentages are of code bytes; function counts in brackets. Written by the build
(`tools/progress.py`) from objdiff's report.

zlib, libpng and Alchemy are compiled with the CodeWarrior build their code was made with
(`docs/compiler-id.md`); the Sony SDK and libc stay in assembly.

| Part | Code | Functions | Linked (in C, in the build) | Matched one by one |
|---|---:|---:|---:|---:|
| zlib and libpng | 91 KB | 164 | 99.38% (149) | 99.38% (149) |
| Alchemy | 1,362 KB | 7,570 | 67.23% (6,986) | 67.23% (6,986) |
| Sony SDK and libc (assembly for now) | 184 KB | 877 | 0.00% (0) | 0.00% (0) |
| Total | 1,637 KB | 8,611 | 61.46% (7,135) | 61.46% (7,135) |

The game and the CodeWarrior runtime were built with a CodeWarrior build that is not
public. Their functions are matched with the reconstructed compiler, the public
2.3-991202 build with four byte patches and two passes ported from 2.3.3-000906
(`tools/mwcc_patch`), so they are counted apart.

| Part | Code | Functions | Linked (in C, in the build) | Matched one by one |
|---|---:|---:|---:|---:|
| Game | 1,201 KB | 3,310 | 22.93% (2,130) | 22.93% (2,130) |
| CodeWarrior runtime | 10 KB | 45 | 13.85% (25) | 13.85% (25) |
| Total | 1,211 KB | 3,355 | 22.85% (2,155) | 22.85% (2,155) |

All code: 2,847 KB in 11,966 functions, 45.05% linked (9,290) and 45.05% matched one by one (9,290).

Readability: a function counts as named unless it still has a placeholder name
(`func_`, `vfuncXX`, `script_op_<table>_<n>`), and as commented when a comment ends
just above its definition or `INCLUDE_ASM` line. Types and fields are counted in the
part's `src/` and `include/` folders; fields are the declarations with an offset comment
(pads left out).

| Part | Functions | Named | With a comment above | Types named (Unk* left) | Fields named (unkXX left) |
|---|---:|---:|---:|---:|---:|
| Game | 3,310 | 89.58% | 87.22% | 203 (136) | 1,393 (412) |
| Alchemy | 7,570 | 65.40% | 90.83% | 671 (45) | 1,862 (1) |
| CodeWarrior runtime | 45 | 28.89% | 13.33% | 12 (0) | 0 (0) |

Standards debt, counted by `tools/standards_lint.py --count` (rules in
`docs/contributing.md`). Constructs the standards refuse that are still in the tree: S6 1, S9 687, S14 1,403.

| Debt | Rule | Count |
|---|---|---:|
| Placeholder names (`func_`, `D_`, `script_op_<table>_<n>`, `vfuncXX`), distinct | S9 | 4,321 |
| Fields named by offset (`unkXX`) | S9 | 433 |
| Fields reached as an offset through a cast pointer | S10 | 2 |
| Types defined in more than one file | S11 | 21 |
| Local prototypes of functions a header declares | S11 | 111 |
| Functions whose prototype is repeated in several units | S11 | 520 |
| Names in `config/symbol_addrs.txt` without a source | S13 | 55 |
| Imported libraries without an `UPSTREAM` file | S16 | 0 |

<!-- progress:end -->
