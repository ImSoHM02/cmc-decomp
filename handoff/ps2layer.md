# PS2 layer hand-off (ps2l13; units `alchemy_23DC20` to `alchemy_261EF0`)

Compiler: 3.0.3-020716-bn (hazard2: no block-end load `nop`), `-O4,s -sdatathreshold 1`, `-lang c++`. Handbook §2.9 (alch245-ps2l5 lines).
Log: `docs/matching-log.md` "## ps2l1" .. "## ps2l13" and "## hazard2". Candidates (sizes are instruction counts):
`py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py alchemy/UNIT 0 FFFFFFFF 100 300 --root .`

## ps2l13 (read first)
- Linked: `func_00251EF0` (`int n; int i;` then `n` by `if`/`else`, not the `?:` initializer), `func_00241930`
  (`int last = D_0047A420;` for the hoisted loop limit). Both by declaration/temporary shape, one try each.
- `func_00259590` is EXACT in objdiff with `i`/`n`/`buf` block-scoped per case (rows), but bare it emits its own
  jump table (+56 bytes, build FAIL): keep it guarded until `jtbl_0043B5A0` is split, then unguard.
- **Open pattern:** `sltu r,zero,r; xori r,1; bnez` (a materialized `!(x != 0)`) in 2466E0's `while (!head->_40b4)`
  and 25F2C0's `n` test. Folded by: `!(x != 0)`, a `bool` inline helper, `bool : 1`. Find the C that keeps it.
- Register-only leftovers where every declaration order fails (rows): 251FD0 (`i*4` temp always last), 260FB0
  (`cur` always last). Next: mwdump (`tools/mwdump.py`, profile 3.0.3-020716-bn) of each to see the numbering.
- 25B2E0 linked: `extern volatile s64 D_0047D540` (vblank flip counter shared with the handler 25B670; ruling
  sig2-sig4). 25B670 stays 39 diff with it: next, which of D_0047D528/D_0047D530 are volatile too.
- 25C270 `c2.txt` on -bn: 132 diff (215 vs 211); not close.
- Scripts `build/ps2l13/`: `putrange.py SRC A B BLOCK`, `reguard.py SRC FUNC FIRSTLINE UNIT`, `mk590s.py IN OUT a`
  (259590 per-case locals), `docs13.py`, `ho13.py`; blocks `a*.txt` (251FD0), `b*.txt` (260FB0), `c2a.txt` (259590),
  `d2.txt` (241930), `e1.txt` (25F2C0), `f2.txt` (25B2E0), `g*.txt` (2466E0); ps2l12's and hazard2's copied.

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
1. The `sltu/xori/bnez` boolean (2466E0, 25F2C0); then mwdumps for 251FD0 and 260FB0.
2. 25B670 (volatile flags, see above), 257CF0 (loop test sense), 23FE30 (branch layout), 248680.
3. Untried: 258310, 258E80, 261710/261BB0, 240350/2405C0. Rows: 2526D0, 254CC0, 2543B0, 25CFA0, 260900, 260590.
4. Waiting: 259590 (data split), `func_0025DA80`, the other data-split ones, VU0 bodies, `func_0023E8F0`.
