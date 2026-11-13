# PS2 layer hand-off (ps2l14; units `alchemy_23DC20` to `alchemy_261EF0`)

Compiler: 3.0.3-020716-bn (hazard2: no block-end load `nop`), `-O4,s -sdatathreshold 1`, `-lang c++`. Handbook §2.9 (alch245-ps2l5 lines).
Log: `docs/matching-log.md` "## ps2l1" .. "## ps2l14" and "## hazard2". Candidates (sizes are instruction counts):
`py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py alchemy/UNIT 0 FFFFFFFF 100 300 --root .`

## ps2l14 (read first)
- Switch tables now link from C: `tools/cc.py` `shares_data()` places the PS2 layer's data like the game
  units (`SHARED_DATA_RANGE`), so a C table in `data_43AF20` is proved and cut out. A C static in a PS2
  unit now needs a provable address (else the build stops). No yaml/symbol change was needed.
- Linked: `func_00259590` (its table at `.cplace.rodata.0043B5A0`), `func_0025B670` (`D_0047D528`/
  `D_0047D530` `extern volatile int`, ruling sig2-sig4), `func_00257CF0` (`break` to one `return node;`).
- Dumps (rows): 251FD0's `i*4` is a front-end CSE temp, numbered below every named local, so coloured
  last; the game's is not. 260FB0's `cur` is split at code selection into two copies of the load (r34
  for the `== NULL` test, r36 for the loop) and keeps r34. Three 260FB0 spellings tried (13-17).
- Scripts `build/ps2l14/`: ps2l13's, plus `datasecs.py [LO HI]` (data sections per unit object),
  `mvdecl.py SRC GUARDLINE LINES..` (move declarations out of a guard), blocks `h1-h3.txt`, `k1.txt`,
  `m1-m2.txt`; dumps `d1fd0/`, `d0fb0/`.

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
1. 23FE30 (branch layout), 248680 (registers, colour14 above), then untried 258310, 258E80, 261710/261BB0,
   240350/2405C0. The `break`-to-shared-return lever (257CF0) may fit other search loops.
2. 251FD0 / 260FB0 (see the dump lines above), the `sltu/xori/bnez` boolean (2466E0, 25F2C0).
3. Rows: 2526D0, 254CC0, 2543B0, 25CFA0, 260900, 260590.
4. Waiting: `func_0025DA80`, the data-split ones, VU0 bodies, `func_0023E8F0`.
