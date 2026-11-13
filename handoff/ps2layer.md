# PS2 layer hand-off (ps2l18; units `alchemy_23DC20` to `alchemy_261EF0`)

Compiler: 3.0.3-020716-bn (hazard2: no block-end load `nop`), `-O4,s -sdatathreshold 1`, `-lang c++`. Handbook §2.9 (alch245-ps2l5 lines).
Log: `docs/matching-log.md` "## ps2l1" .. "## ps2l18" and "## hazard2". Candidates (sizes are instruction counts):
`py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py alchemy/UNIT 0 FFFFFFFF 100 300 --root .`

## ps2l19 (read first)
- `func_00258E80` guarded at 104/383 (no WARN); block `build/ps2l19/p2.txt`. Its row: cases 7/8/9 copy the
  allocation into s1 at `jal DIntr` (a second variable?), the case 0-2 tail recomputes `&D_003F8DF0[id]`. Dump case 7.
- `func_00258310` not committed (WARN, 305/350); draft `build/ps2l19/t4.txt`, row. The A+D packet stores are folded
  in ours and stepped in the game: the ps2l11 front-end folding wall. No more tries until a shorter packet
  function (`func_0025C270`) shows a spelling that unfolds.
- Levers that worked: `case` labels in reverse for a compare chain (3.0.3 tests the last label first); `u64` GS
  register bitfields (`Ps2FrameReg`, `Ps2ZbufReg`) for `lbu`+`andi` reads; a static inline with the bitfield value
  as a parameter for the game's unfolded `andi v0,zero,1`; `int i` declared first for a0 in a free-list loop.
- Scripts `build/ps2l19/`: `mk2.py`-`mk7.py` (258310 variants), `mkp2.py` (258E80), `edpool.py`, `docs19.py`.
- Not started: 261BB0 (c5 dump first), 23FE30, 248680.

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
1. 261BB0 (pointer folding; row), 258E80 (row: dump case 7), 23FE30 (branch layout), 248680 (registers), 258310 (row).
2. 261710 (float block FPRs only; row), 25F2C0 if the one-use helper is ruled in (ps2l17), 261A50 (3 diffs).
3. 251FD0 / 260FB0 (dump lines in their rows), 261A50 with 245BB0 (stack slots), the `sltu/xori/bnez` boolean.
4. Rows: 2526D0, 254CC0, 2543B0, 25CFA0, 260900, 260590; the `break`-to-shared-return lever (257CF0) may fit.
5. Waiting: `func_0025DA80`, the data-split ones, VU0 bodies, `func_0023E8F0`.
