# PS2 layer hand-off (alch247; units `alchemy_23DC20` to `alchemy_261EF0`)

Compiler: 3.0.3-020716, `-O4,s -sdatathreshold 1`, `-lang c++`. Handbook §2.9 (alch245 and alch247 lines).
Log: `docs/matching-log.md` "## alch247", "## alch245". List: `py -3 build/tools-shared/worker_tools/alch245/cands2.py 120`.

## alch247
- Unguarded: `func_0024DE90` (GS register writes, the `switch` twin of `func_0024DD50`).
- Exact but behind NON_MATCHING: `func_00246DA0`, `func_00246ED0`, `func_00261580`. Unguarded, MWCC emits them
  out of source order (DA0/ED0 after `func_00247040`, reversed; 261580 after `func_00261710`), the ELF shifts and
  cc.py prints "the functions differ" for 25BE10. Find why before unguarding (the `static inline put8` above them?
  the float constants in 261580?). Check the order with `objdump -d build/src/alchemy/UNIT.c.o | grep ">:$"`.
- Rows: `func_00261070` (24 diffs, registers), `func_00246C40` (60, alch245 body kept), `func_0025F640` (nop note).

## Levers that work
- Packet cursor `char** pp`: `static inline void put8(char** pp, char v) { *(*pp)++ = v; }` (post-increment
  re-reads `*pp`; `q = *pp` reuses the loop test's load); the pad loop as `int* q = (*(int**)pp)++; *q = v;`
  (the value after the cursor store); `unsigned int i = 0;` declared before `src`.
- A callee with no parameters lets `li a0,1` for the other branch's call hoist into the `beqz` slot (261580).
- Timer bitfields: Sony-style `T_MODE`/`T_COUNT` structs; `mode.OVFE = 0` gives `andi v1,zero,1`.
- alch245's: single exit `int result`, rodata templates by value, GS regs as `*(volatile s64*)` in a `switch`.

## Open targets, in order
1. The out-of-order emission above (three exact functions wait on it).
2. `func_002509B0` (10 diffs, row), loop-head `nop` (`func_0025F640`, `func_00245ED0`, `func_00241930`;
   `build/alch247/nopscan.py` lists 73 functions with the game's shape, none matched).
3. `func_00261070` (row), `func_00246C40` (row), `func_00240FA0`, `func_0023E8F0`, `func_0024DA70` (rows).
4. Not looked at: `func_00246550`, `func_0024A0E0` (VIF code struct passed by value in `t2`, 9th arg on the
   stack), `func_00245890`, `func_00245A20`, `func_0024D270`.

## Skip
- `func_00245DA0` (`mfc0`), VU0 macro code, and alch245's skip list (see git history of this file).

## Tooling
- `build/alch247/`: `splice.py` (replace lines), `mkblocks.py` (blocks from guarded bodies), `unguard.py`,
  `reguard.py`, `nopscan.py`, `bindiff.py` (first differing ELF offsets), `docs247.py`.
- The guard refuses compound git lines: run `git add`/`git commit` as plain separate commands.
