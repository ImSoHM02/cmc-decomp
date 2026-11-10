# PS2 layer hand-off (alch249; units `alchemy_23DC20` to `alchemy_261EF0`)

Compiler: 3.0.3-020716, `-O4,s -sdatathreshold 1`, `-lang c++`. Handbook §2.9 (alch245 and alch247 lines).
Log: `docs/matching-log.md` "## alch249", "## alch247". List: `py -3 build/tools-shared/worker_tools/alch245/cands2.py 120`.

## alch249
- Emission order solved: a function that assigns a struct by value (`*(Ps2GifTag*)start = ...`, a `Ps2Half`
  bitfield copy) is held back until the next file-scope non-function declaration or `INCLUDE_ASM` stub; held
  functions come out reversed. Fix: put an extern the next function needs right after each such function.
  Line in `docs/matching-notes.md` (Alchemy, 3.0b52 section, last line).
- Unguarded that way: `func_00246DA0`, `func_00246ED0`, `func_00261580`. Build byte-identical, gates 4/4.
- `func_00246C40`, once exact, needs `D_003F8F30`/`D_003F8F40`/`D_0043B3A0` moved to just before `func_00246DA0`.
- Check the order with `bash build/alch249/ord.sh UNIT [FROM TO]`; test a hypothesis with
  `bash build/alch249/ordtest.sh FILE` (compiles a scratch file, prints its function order).

## Levers that work
- Packet cursor `char** pp`: `static inline void put8(char** pp, char v) { *(*pp)++ = v; }` (post-increment
  re-reads `*pp`; `q = *pp` reuses the loop test's load); the pad loop as `int* q = (*(int**)pp)++; *q = v;`
  (the value after the cursor store); `unsigned int i = 0;` declared before `src`.
- A callee with no parameters lets `li a0,1` for the other branch's call hoist into the `beqz` slot (261580).
- Timer bitfields: Sony-style `T_MODE`/`T_COUNT` structs; `mode.OVFE = 0` gives `andi v1,zero,1`.
- alch245's: single exit `int result`, rodata templates by value, GS regs as `*(volatile s64*)` in a `switch`.

## Open targets, in order
1. `func_00246C40` (row, 60 diffs): a separate `first * 3` local or a 3-byte element struct. The game reads
   `src` at 0 and 1, steps `+2`, reads 0, steps `+1`, and computes `first * 3` before `i = 0` and the `*pp` load.
2. `func_002509B0` (register pair, row), then `func_00261070` (colouring; try `Ps2Delta* n = D_0047D880` first).
3. `func_00240FA0`, `func_0023E8F0`, `func_0024DA70`, `func_0024A0E0`, `func_00246550`.
4. Loop-head `nop` (`func_0025F640`, `func_00245ED0`, `func_00241930`; alch247's `nopscan.py`).

## Skip
- `func_00245DA0` (`mfc0`), VU0 macro code, and alch245's skip list (see git history of this file).

## Tooling
- alch247's scripts: `build/tools-shared/worker_tools/alch247/` (`unguard.py`, `reguard.py`, `bindiff.py`,
  `nopscan.py`, `mkblocks.py`, `splice.py`).
- The guard refuses compound shell lines with pipes into scripts: write scripts to files, run plain commands.
