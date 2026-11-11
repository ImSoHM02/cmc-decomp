# PS2 layer hand-off (ps2l1; units `alchemy_23DC20` to `alchemy_261EF0`)

Compiler: 3.0.3-020716, `-O4,s -sdatathreshold 1`, `-lang c++`. Handbook §2.9 (alch245-ps2l1 lines).
Log: `docs/matching-log.md` "## ps2l1", "## alch268". List: `py -3 build/ps2l1/cands2.py 120` (copy from alch245).

## ps2l1
- Exact in place (241750): `func_002454F0`, `func_00244BE0`, `func_00245890`, `func_00245A20`.
- `Ps2Chan` (241750) now has fields to 0x40 and byte-0x40 bitfields `_40b0`..`_40b5`; `Ps2DmaTag` added.
  `Ps2Sched` in the same unit is very likely the same record (channel 1, `D_0047A5A4`): merge later.
- The DMAC handlers end with `asm("sync"); asm("ei");` (two ruled one-line asm statements) and `return 0`.
- Lever: `size * sizeof(Ps2DmaTag) + 0x7F` kept the game's second `sll` (an `int` `size * 16` was CSE'd).
- `Ps2TMode`/`Ps2TCount` (25BE10) are now outside the guard, above `func_00260B90`.

## Levers that worked here
- Clamps as ternaries `x = (x < N) ? N : x` when the game has a `nop` in the delay slot after `beqz at`.
- Register swaps between two values: check whether the game reuses earlier locals with swapped roles.
- `x - 1U` when the game reloads a `u16` with `lhu`; a `u64 bits = node->_00;` local when the game
  compares with `bne` (an `&&` of two whole-field compares gives `xor/sltiu`).
- Status test: `asm("mfc0 %0, $12\n\tsrl $6, %0, 16\n\tand %0, %0, $6" : "=r"(status) : : "$6");` (ruling).
- A loop bound `D_0047D900 + 64` gets the relocation name of the next symbol by itself.

## Open targets, in order
1. `func_00261A50` (3 diffs, stack slots) with `func_00245BB0` (same two-template `Ps2SemaParam` copy):
   the game copies the first template first but places it at sp+0x30. Block `build/ps2l1/j2.blk`.
2. `func_002557A0` (row, 71: registers), `func_00245550`/`func_002456F0` (row: reloads of the time globals).
3. `func_00260B90` (row): same `lui at` per access question as `func_00261070` and `func_00246910`.
4. Fresh: `func_0024E050` (VIF code templates on the stack, an inline 4-byte clear loop), `func_0024D270`,
   `func_0024D8E0`, `func_00240870`, `func_0025F2C0`, `func_002611A0` (all ~100 words, no tables or VU0).
5. Waiting for the data split (switch tables): `func_00241EB0`, `func_00259480`, `func_00258D90`, `func_0025FE20`.
   VU0 with C loops: `func_0023FC10`, `func_0023F780`, `func_0023FB10`, `func_0023F9E0`, `func_0023F880`.
6. Older rows: `func_0025DA80`, `func_00246910`, `func_0023E8F0`, `func_00261070`, `func_00245DA0`.

## Tooling
- `build/ps2l1/apply_blk.py UNIT.c BLOCKS` puts exact blocks in place of bare `INCLUDE_ASM` lines.
- `var.py SRC DST "old" "new" ...` makes variants by literal replacement (`\n` allowed); `tern.py`, `sw.py` as before.
- Blocks are in the ps2l1 worktree's `build/ps2l1/` (gitignored): b/c (handlers), f (260B90), j2 (261A50), m3 (2557A0).
