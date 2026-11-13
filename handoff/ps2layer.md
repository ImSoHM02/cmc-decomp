# PS2 layer hand-off (ps2l18; units `alchemy_23DC20` to `alchemy_261EF0`)

Compiler: 3.0.3-020716-bn (hazard2: no block-end load `nop`), `-O4,s -sdatathreshold 1`, `-lang c++`. Handbook §2.9 (alch245-ps2l5 lines).
Log: `docs/matching-log.md` "## ps2l1" .. "## ps2l18" and "## hazard2". Candidates (sizes are instruction counts):
`py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py alchemy/UNIT 0 FFFFFFFF 100 300 --root .`

## ps2l18 (read first)
- `func_0025B000` exact and bare: block-scoped field pointers (`int* init; int* max = &param.max_count; *max = 5;
  init = &param.init_count;`) for the dumped s0/s1 swap, and `volatile` on `D_0047D578`/`D_0047D580` for the tail
  store order (both await a ruling; see the report). A dump (`tools/mwdump.py` straight on a guarded unit) found
  the swap in one run: use it first on register puzzles.
- `func_00261BB0`: drafts at 167/206, not committed (equiv_check WARN: folded end offset). Row has the types that
  work; the open problem is that the game does not fold the packet pointer's 32-byte increments. Blocks
  `build/ps2l18/c3.txt`, generators `mkc4.py`-`mkc6.py`; next step is a dump of c5.
- Scripts `build/ps2l18/`: `unguard_blk.py UNIT_C BLOCK` (guarded region to bare body), `guard_blk.py UNIT_C BLOCK`
  (bare INCLUDE_ASM to guarded draft), `docs18.py`. try.sh: a guarded body's declarations inside the `#ifdef`
  must go in the block too, and the block must end with the function's closing brace.
- Not started: 258310, 258E80 (long GS upload packets), 23FE30, 248680.

## colour14
- Rows: `func_00249860`/`func_00249C60`, `func_0024DB90` (colour14 text in each) and the new `func_00248680` row.
- 3.0.3 numbering (dumps): args, inline params/locals, front-end shared temps, `?:` results (reverse source),
  named locals (reverse declaration). Different trees for one value are not merged across blocks by the backend.
- `func_00248680` guarded at 75 diffs (first 200 instructions exact). Left: count/lengths take s0/s1 where the game has
  s3/s2, used/first s2/s3 where the game has s0/s1 (dumped: no single renumbering gives it); one hoisted `sll`.
- DB90: `n * 4u` in the shift fixes count/regs/flush but splits the shared `n << 2` (96); the base stays at 49.
- Scripts `build/colour14/`: `mkd.py MODE OUT` (DB90 variants), `s1-s3.txt` (248680 blocks), `gput.py UNIT BLOCK`
  (block in guarded), `ins13.py UNIT BLOCK OUT` (guarded block into a scratch unit for mwdump --src-override).

## Open targets, in order
1. 258310, 258E80 (untried, long), 261BB0 (pointer folding; row), 23FE30 (branch layout), 248680 (registers).
2. 261710 (float block FPRs only; row), 25F2C0 if the one-use helper is ruled in (ps2l17), 261A50 (3 diffs).
3. 251FD0 / 260FB0 (dump lines in their rows), 261A50 with 245BB0 (stack slots), the `sltu/xori/bnez` boolean.
4. Rows: 2526D0, 254CC0, 2543B0, 25CFA0, 260900, 260590; the `break`-to-shared-return lever (257CF0) may fit.
5. Waiting: `func_0025DA80`, the data-split ones, VU0 bodies, `func_0023E8F0`.
