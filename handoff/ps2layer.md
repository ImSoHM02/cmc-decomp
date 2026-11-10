# PS2 layer hand-off (alch251; units `alchemy_23DC20` to `alchemy_261EF0`)

Compiler: 3.0.3-020716, `-O4,s -sdatathreshold 1`, `-lang c++`. Handbook §2.9 (alch245 and alch247 lines).
Log: `docs/matching-log.md` "## alch251", "## alch249". List: `py -3 build/tools-shared/worker_tools/alch245/cands2.py 120`.

## alch251
- `func_002509B0` exact and unguarded: the last branch counts in the dead `b22` local (variable reuse).
- `func_00245DA0` in C (NonMatching, 16 diffs, registers only) with the one-line
  `asm("mfc0 %0, $12" : "=r"(status));`. 3.0.3 takes GCC-style operands; CW-style `asm { mfc0 status, $12 }`
  gives the same code. Same `mfc0 $12` + `srl a2` test in `func_00245F70` and `func_00246910` (alchemy_246400).
- `func_00246C40`: the twins' put8 form scores lower in objdiff (93.9%) than the body in src (95.7%); kept the old.
- Emission order (alch249): a function that assigns a struct by value is held back until the next file-scope
  non-function declaration or `INCLUDE_ASM`; put an extern the next function needs right after it.
  `func_00246C40`, once exact, needs `D_003F8F30`/`D_003F8F40`/`D_0043B3A0` moved to just before `func_00246DA0`.

## Levers that work
- Variable reuse of a dead local for a count (`func_002509B0`).
- Packet cursor `char** pp`: `static inline void put8(char** pp, char v) { *(*pp)++ = v; }`; the pad loop as
  `int* q = (*(int**)pp)++; *q = v;`; `unsigned int i = 0;` declared before `src`.
- `first *= 3;` before `i` gives `func_00246C40`'s prologue registers (the scheduler still moves `lw *pp` first).
- Timer bitfields: Sony-style `T_MODE`/`T_COUNT` structs; `mode.OVFE = 0` gives `andi v1,zero,1`.

## Open targets, in order
1. `func_00245DA0` (row): the `srl` temporary lands in `a2` in all three mfc0 functions; find what keeps
   `a0`/`a1` busy. Writing `func_00245F70` (same shape, `Ps2Link`, `D_0047A860`) may show it.
2. `func_00246C40` (row, 60): the game does not fold the third `src++` (reads 0, 1, `+2`, 0, `+1`).
3. `func_00261070` (row, 24): the product chain takes t2 ahead of the mode constants in the game.
4. `func_00240FA0`, `func_0023E8F0`, `func_0024DA70`, `func_0024A0E0`, `func_00246550` (not started).
5. Loop-head `nop` (`func_0025F640`, `func_00245ED0`, `func_00241930`; alch247's `nopscan.py`).

## Skip
- VU0 macro code, and alch245's skip list (see git history of this file).

## Tooling
- alch251's `build/alch251/` (lane worktree; orchestrator copies to `worker_tools/alch251/`): `putnm.py SRC BLK NAME` (puts a block's body into a guarded
  region), block files for the tries above (`t1b.blk` 245DA0, `c1`-`c8` 246C40, `r1` 2509B0, `s1`/`s2` 261070).
- alch249's `ord.sh`/`ordtest.sh`, alch247's `unguard.py`, `bindiff.py`, `nopscan.py` in worker_tools.
- The guard refuses `cd X && ... <<EOF` heredocs and pipes into scripts: write files with the editor, run plain commands.
