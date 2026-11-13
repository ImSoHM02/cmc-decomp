# PS2 layer hand-off (ps2l16; units `alchemy_23DC20` to `alchemy_261EF0`)

Compiler: 3.0.3-020716-bn (hazard2: no block-end load `nop`), `-O4,s -sdatathreshold 1`, `-lang c++`. Handbook §2.9 (alch245-ps2l5 lines).
Log: `docs/matching-log.md` "## ps2l1" .. "## ps2l16" and "## hazard2". Candidates (sizes are instruction counts):
`py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py alchemy/UNIT 0 FFFFFFFF 100 300 --root .`

## ps2l17 (read first)
- Builds take seconds per try.sh here; the full build is the slow step. Guarded `func_00261710` at 29 diffs (equiv OK):
  a `?:` in the shift count (`1LL << (n == 0x20 ? 0x18 : n)`) is what stops MWCC narrowing the 64-bit mask; then
  `bits &= ~0xF;` alone. `func_0025BF60` now returns `int`. Left: first float block FPRs (2.0 should be f1, half f4;
  ours 2.0 is a low-numbered shared temp, dump `build/ps2l17/d1710b`). 90 statement orders tried: none below 29.
- `func_0025F2C0`: a one-use inline `n == NULL` helper gives the value test (83 -> 49, `build/ps2l17/b2c0h.txt`);
  waiting for a ruling, not committed. `func_00261A50`: one declaration, still 3 diffs.
- Scripts `build/ps2l17/`: `ord.py`/`runord.py` (statement orders), `perm1710.py`, `mkovr.py` (block into a unit
  for `mwdump --src-override`), `v3.py`/`v5.py`/`v9.py` (261710), `v7.py`/`v10.py` (25F2C0).
- Not started this lane: 23FE30, 248680, 258310, 258E80, 261BB0.

## colour14
- Rows: `func_00249860`/`func_00249C60`, `func_0024DB90` (colour14 text in each) and the new `func_00248680` row.
- 3.0.3 numbering (dumps): args, inline params/locals, front-end shared temps, `?:` results (reverse source),
  named locals (reverse declaration). Different trees for one value are not merged across blocks by the backend.
- `func_00248680` guarded at 75 diffs (first 200 instructions exact). Left: count/lengths take s0/s1 where the game has
  s3/s2, used/first s2/s3 where the game has s0/s1 (dumped: no single renumbering gives it); one hoisted `sll`.
- DB90: `n * 4u` in the shift fixes count/regs/flush but splits the shared `n << 2` (96); the base stays at 49.
- Scripts `build/colour14/`: `mkd.py MODE OUT` (DB90 variants), `s1-s3.txt` (248680 blocks), `gput.py UNIT BLOCK`
  (block in guarded), `ins13.py UNIT BLOCK OUT` (guarded block into a scratch unit for mwdump --src-override).
- Open, in order: 248680 (registers), 25B000 (not started), then 249860/249C60 and DB90 (no C cause found).

## Open targets, in order
1. 261710 (float block FPRs only; row), 25F2C0 if the helper is ruled in, 23FE30 (branch layout), 248680 (registers,
   colour14 above), 258310/258E80 (long GS upload packets, untried), 261BB0 (template packet, untried).
2. 251FD0 / 260FB0 (dump lines in their rows), 261A50 with 245BB0 (stack slots), the `sltu/xori/bnez` boolean
   (2466E0, 25F2C0).
3. Rows: 2526D0, 254CC0, 2543B0, 25CFA0, 260900, 260590; the `break`-to-shared-return lever (257CF0) may fit.
4. Waiting: `func_0025DA80`, the data-split ones, VU0 bodies, `func_0023E8F0`.
