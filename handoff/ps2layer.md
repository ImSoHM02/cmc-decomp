# PS2 layer hand-off (alch268; units `alchemy_23DC20` to `alchemy_261EF0`)

Compiler: 3.0.3-020716, `-O4,s -sdatathreshold 1`, `-lang c++`. Handbook §2.9 (alch245-alch268 lines).
Log: `docs/matching-log.md` "## alch268", "## alch261". List: `py -3 build/tools-shared/worker_tools/alch245/cands2.py 120`.

## alch268
- `func_0025DA50` exact and unguarded as `static int` above its callers (static1 export). The three `nop`s
  in short loops are 3.0.3's own padding: write the plain loop.
- `func_0025FE20` exact behind `NON_MATCHING` (`build/alch268/fe20.blk`), but its `switch` table
  `jtbl_0043B700` is in the assembly data, so unguarding it changes the image (row). It waits for the data split.
- New in 25BE10: `struct Ps2Tex0` (Sony `sceGsTex0` u64 bitfields) at Ps2VramBlock 0x10; fields `_width`
  (0x3C), `_psm` (0x42), `_44`, `_49`. MWCC picks the narrowest aligned access per field (lhu/lbu/ld) by itself.

## Levers that worked here
- Clamps as ternaries `x = (x < N) ? N : x` when the game has a `nop` in the delay slot after `beqz at`
  (an `if` fills the slot with the next test).
- Register swaps between two values: check whether the game reuses earlier locals with swapped roles.
- `x - 1U` when the game reloads a `u16` with `lhu` (plain `- 1` gives `lh`).
- Status test: `asm("mfc0 %0, $12\n\tsrl $6, %0, 16\n\tand %0, %0, $6" : "=r"(status) : : "$6");` (ruling).

## Open targets, in order
1. `func_0025DA80` (row, 533 lines, not written): m2c draft in `build/tools-shared/m2c/alchemy/alchemy_25BE10/`;
   uses `Ps2Tex0` at Ps2DrawMode 0x30, power-of-two loops as in `func_0025FE20`, `func_0025DA50` static.
2. `func_00246910` (row, 199 of 203): `*(volatile u_int *)ADDR` register writes, `char`-returning Status inline.
   The alch261 draft `b1.blk` was in `build/tools-shared/worker_tools/alch261/` if copied.
3. `func_0023E8F0` (row, 9: a value live in `v0`; next idea: `func_0023DD00` as a C `static` above it),
   `func_00261070` (24), `func_00245DA0` (13), then `func_00240FA0`, `func_0024DA70`, `func_0024A0E0`,
   `func_00246550`, then cands2 smallest first.

## Tooling
- `build/alch268/var.py SRC DST "old" "new" ...` makes a variant block by literal replacement (`\n` allowed);
  `tern.py` turns `if (x < N) { x = N; }` clamps into ternaries; `sw.py` renames locals inside a `switch`.
- `tools/unguard_loop.sh` does not revert a failing function: on FAIL, `git checkout` the unit and remove the
  guards that are safe by hand, then `ninja -j1` for the byte-identical line.
- The guard refuses compound shell commands with heredocs or pipes into scripts: write script files.
