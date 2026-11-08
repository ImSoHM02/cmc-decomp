# PS2 layer hand-off (alch150; units `alchemy_23DC20` to `alchemy_261EF0`)

Read `docs/matching-log.md` "## alch150" and "## alch145". Compiler: 3.0.3-020716, `-O4,s -sdatathreshold 1`,
`-lang c++` (`-lang c` breaks the 8-byte struct copies). Handbook §2.9 has the GS register mirror map (alch150 line).

## This lane
- Exact and linked (8): `func_0023EB10`, `func_0023EE60`, `func_0023EC80` (23DC20), `func_0025CD00`, `func_0025CE20`,
  `func_0025D250`, `func_0025D3E0` (25BE10), `func_0025BD00` (251940). Drafts with rows: `func_0023EF80`,
  `func_0023E920`, `func_0025EDC0`.

## Levers that work
- GS-register setters: give the context struct the bitfields (`unsigned short` bitfields where a field crosses a
  byte; MWCC still uses byte accesses for in-byte fields), write the context-1 branch out again. Plain body after that.
- 8-byte `ld`/`sd` copies: the member type needs an `s64` (`union Ps2GsReg { s64 _v; int _w[2]; short _h[4]; }` in
  25BE10). A local pointer for a run of copies avoids the reloads.
- `volatile` on semaphore ids and interrupt mask words that the game re-reads (`func_0025BD00`).
- From alch145: a loop from a parameter needs a separate loop local; `if`/`else` for `b`+`lw`; bit tests into locals
  first; small `switch` cases in source order 0..N. From alch141: locals' declaration order picks registers.
- `@head` lines go above the unit's struct definitions: declarations that use a unit struct go in the function block.

## Open targets, in order
1. `func_0025EDC0` (46 diffs, one load order at the 0xB0 store; row has next tries).
2. `func_0023E920` (re-read of `D_0047A9D0` after a u16 store; row).
3. The FP-compare `nop` (`func_0023EF80`, `func_0024A260`): ours puts a `nop` between `c.cond.s` and `bc1t`.
4. alch145's list: `func_00252090`, `func_00252140`, the fall-through `nop` (251EF0/251FD0/260FB0), `func_00246DA0`.
5. Unworked 60-150: `python build/alch150/unw.py 150 60`, or `bash build/alch150/fresh.sh 150 60` for rows without a
   hard-functions row. Likely next setters: `func_0025CFA0` (64-bit bitfields), `func_0023F310`, `func_002412A0`.

## Skip
- `func_00245F70`, `func_0023FC10`, `func_00260B90`, `func_002468E0`, `func_002454F0` (hand-written); `func_00259480`,
  `func_00241EB0`, `func_00258D90` (jump tables in asm data); `func_00244BE0`; `func_00261A50` (row);
  `func_00244D50`, `func_0025DA50`, `func_00260350` (loop-padding row, alch26).
- `func_00261070` (timer setup through stack shorts), `func_0024E050` (byte-clear loop, intc): not worth a medium lane.

## Tooling notes
- The guard refuses compound git lines, `$var` sed paths and heredocs that write files: Write tool for blocks.
- `guard.py UNIT BLOCKS` (copy in `build/alch150/`) puts non-exact blocks in as NON_MATCHING.
- Run `tools/unguard_loop.sh UNIT build/<lane>/report.json` after the gates.
