# PS2 layer hand-off (alch253; units `alchemy_23DC20` to `alchemy_261EF0`)

Compiler: 3.0.3-020716, `-O4,s -sdatathreshold 1`, `-lang c++`. Handbook §2.9 (alch245, alch247, alch253 lines).
Log: `docs/matching-log.md` "## alch253", "## alch251". List: `py -3 build/tools-shared/worker_tools/alch245/cands2.py 120`.

## alch253
- `func_00245F70` exact and unguarded with the Status test as one asm (ruling pending, see the log):
  `asm("mfc0 %0, $12\n\tsrl $6, %0, 16\n\tand %0, %0, $6" : "=r"(status) : : "$6");` then `if (status & 1)`.
  The `srl` lands in `a2` in all three users even with `a0`/`a1` free, so `$a2` is in the original asm.
- `func_00245DA0` on the same asm: 13 diffs, only the item/channel `s0`/`s1` swap (row).
- If the ruling refuses the asm form: put `func_00245F70` back in a guard with the one-line `mfc0` form.
- `func_002468E0` is hand-written (5 nops + `bc0f` to its own start). As `extern "C" asm void` with
  `.set noreorder` and a label it gives the same bytes, but objdiff counts the `bc0f` (the game has a PC16
  relocation to the function symbol). `func_00246910` keeps `v1` live across its call, so 0x2468E0 must be an
  asm function the compiler sees in the same file before 0x246910.

## Levers that work
- Variable reuse of a dead local for a count (`func_002509B0`).
- Packet cursor `char** pp`: `static inline void put8(char** pp, char v) { *(*pp)++ = v; }`; the pad loop as
  `int* q = (*(int**)pp)++; *q = v;`; `unsigned int i = 0;` declared before `src`.
- Timer bitfields: Sony-style `T_MODE`/`T_COUNT` structs; `mode.OVFE = 0` gives `andi v1,zero,1`.
- Emission order (alch249): a function that assigns a struct by value is held back until the next file-scope
  non-function declaration or `INCLUDE_ASM`; `func_00246C40`, once exact, needs `D_003F8F30`/`D_003F8F40`/
  `D_0043B3A0` moved to just before `func_00246DA0`.

## Open targets, in order
1. `func_00246910` (alchemy_246400, ~180 insns, not started): the same Status asm (status in `v0`, then `a2`
   reused as the loop counter), `sync`/`sync.p` (system instructions, one-line asm), DMA channel registers at
   `0x10010000-...`; needs `func_002468E0` as an asm function first (relocation issue above).
2. `func_00245DA0` (row, 13): item colours first in the game; try a list-append inline shared with other lists.
3. `func_00261070` (row, 24): only the ZRET group's `and` coalesces with the loaded byte in the game.
4. `func_0023E8F0` (row, 9): something lives in `v0` in the game; a returned `int` is not it.
5. `func_00246C40` (row, 60), then `func_00240FA0`, `func_0024DA70`, `func_0024A0E0`, `func_00246550`.

## Tooling
- `build/alch253/*.blk` (lane worktree): `t2` 245DA0 asm form, `f1` 245F70, `p1` 261070, `e1`/`e2` 23E8F0,
  `a1` 2468E0 asm function. alch251's `putnm.py`, alch249's `ord.sh` in worker_tools.
- The guard refuses `cd X && ... <<EOF` heredocs and pipes into scripts: write files with the editor.
