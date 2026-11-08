# PS2 layer hand-off (alch145; units `alchemy_23DC20` to `alchemy_261EF0`)

Read `docs/matching-log.md` "## alch145" and "## alch141". Compiler: 3.0.3-020716, `-O4,s -sdatathreshold 1`,
`-lang c++` (`-lang c` breaks the 8-byte struct copies).

## This lane
- Exact and linked (1): `func_00251D90` (3x3 determinant, nine float args). NON_MATCHING drafts with rows:
  `func_00252090` (6 diffs, colouring only), `func_00252140` (30 diffs, one re-read). Rows for 251EF0/251FD0 updated.

## Levers that work
- Loop from a parameter: rename it `start`, `for (i = start; i <= n; i++)` (hoists the base addresses as the game).
- `n = bit23 ? D_0047C6F8 : 0`: the game's `b`+`lw` shape is `if (..) n = ..; else n = 0;`. Ternary and
  `n = 0; if` give a fall-through with an extra `nop` after the `lw` (the 251EF0/251FD0/260FB0 `nop` puzzle is
  still open: those have the fall-through shape in the game but without the `nop`).
- Two bit tests on one word: read both into locals (`on`, `test`) before the `if` (the game's early `srl 10`).
- Small `switch`: cases written 0,1,2,3 then 4 give the game's compare order 4,3,2,1,0.
- From alch141: `volatile signed char _state : 7` on `Ps2Thread`; locals' declaration order picks registers;
  `do { } while` for constant-count loops; bitfield packet templates; aligned 16-byte struct locals.

## Open targets, in order
1. `func_00252090`: only `n`/index temp colouring (`t3`/`t2` swapped). Row has the next tries.
2. `func_00252140`: the game re-reads `D_0047D600[i]` through a kept address; `int* p` tried (no change); try another element type.
3. The `nop` after a load at a fall-through join (`func_00251EF0`, `func_00251FD0`, `func_00260FB0`).
4. `func_00246DA0` (twin `func_00246ED0`) with the put helpers (ruled provisionally); `func_0024D430` (row).
5. Unworked: `func_0024A260` (54, fp), `func_0024CF30` (54; sibling `func_0024D050` first), `func_00240E00`,
   `func_0025BD00`, `func_002525C0`, `func_0023EB10`, `func_0023EE60`. List: `python build/alch145/unw.py 90 40`
   (copy of `build/tools-shared/worker_tools/alch141/unw.py`).

## Skip
- `func_00245F70`, `func_0023FC10`, `func_00260B90`, `func_002468E0`, `func_002454F0` (hand-written); `func_00259480`,
  `func_00241EB0`, `func_00258D90` (jump tables in asm data); `func_00244BE0`; `func_00261A50` (row);
  `func_00244D50`, `func_0025DA50`, `func_00260350` (loop-padding row, alch26).

## Tooling notes
- The guard refuses compound git lines and heredocs that write files: Write tool for blocks, one try.sh per call.
- `guard.py UNIT BLOCKS` (copy in `build/alch145/`) puts non-exact blocks in as NON_MATCHING.
- Run `tools/unguard_loop.sh UNIT build/<lane>/report.json` after the gates.
