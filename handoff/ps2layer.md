# PS2 layer hand-off (ps2l12; units `alchemy_23DC20` to `alchemy_261EF0`)

Compiler: 3.0.3-020716, `-O4,s -sdatathreshold 1`, `-lang c++`. Handbook §2.9 (alch245-ps2l5 lines).
Log: `docs/matching-log.md` "## ps2l1" .. "## ps2l12". Candidates (sizes are instruction counts):
`py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py alchemy/UNIT 0 FFFFFFFF 100 300 --root .`

## ps2l12 (read first)
- **Block-end hazard `nop`s.** Ours pads a `nop` after a load that ends a block when the fall-through block starts by
  using it (mwdump after-nop-fill, `build/ps2l12/d270`, `d590`); the game never does (30+ sites in 251940/25BE10,
  `build/ps2l12/ldscan.py DIR`). It is the last real difference in `func_00259590` (guarded, 8 sites) and the mode 1/2
  `nop`s of `func_0025C270`. Find it first: a matched 3.0.3 function whose target has load/label/use, then its dump.
- 252B70: the game's `*q++` is unfolded everywhere (tail `move t1,s0; addiu s0,4; sw 0(t1)`): no front-end propagation
  on `q` at all. Five `int q` shapes (row) give 133-251; possibly the same cause as the hazard `nop`s.
- `Ps2VramBlock::_49` is `signed char` (header; 25C270 reads it with `lb`). 25C270 mode 1/2 as `int v` if/else: `c2.txt`.
- Scripts `build/ps2l12/`: `mkh.py MODE OUT` (252B70 head shapes), `mkc.py MODE OUT` (25C270), `mk590.py IN OUT wd`
  (259590 loops), `ovr.py UNIT BLOCK OUT` (bare block into a unit copy for `mwdump --src-override`), `ldscan.py`,
  `docs12.py`, `ho12.py`; ps2l11's copied (paths set to `build/ps2l12/`).

## ps2l11
- The `q++` folding (252B70, 258890) is front-end: mwdump `build/ps2l11/d70` shows the stores already at offsets at code
  selection. 252B70's end compare is `slt`: `q` is an `int` address in the game (`int q`, `*(int*)q = X; q += 4;` fixes the
  compare, 133, folding stays). Probes only: `opt_propagation off` unfolds all stores but loses the `q0+8` chain (192).
  m2c of 261BB0 shows the shape: per 16-byte record the first word folds onto the old base (`q0->_20`), the rest use the
  new pointer (`q1->_04`..): look at a 16-byte struct/template copy per `*q++` (`build/ps2l11/mki.py` = int variant).
- `Ps2DrawMode` +0x30/+0x38 are `Ps2Tex0` now (committed, identical). `func_0025C270` drafted (`c270a.txt` 193,
  `c270b.txt` 185; 3 tries, INCLUDE_ASM): ours pads a nop between `lh D_0047A4A8` and `sw _38` (mode 1/2) where the game
  has none, the game hoists `lui v1,0xFFF0` into the `D_0047A9D0` delay slot, and reads `_49` with `lb`.
- Scripts `build/ps2l11/`: `mki.py`, `probe.py IN OUT PRAGMA RESET` (probe only), `mkc270.py`, `tex0.py`, `docs11.py`.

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
1. The block-end hazard `nop` (rows 259590, 25C270): it likely unlocks 259590 and 25C270, maybe the 252B70/258890 chain.
2. Untried: 258310 (GS upload sibling of 258890, 370 instructions), 258E80 (pool refill, 410 lines), 261710/261BB0
   (32-byte packet records from the `D_003FCBC0` tag template, folded in the game too), 240350/2405C0.
3. Rows: 2526D0 remainders, 254CC0, 25B2E0/25B670 nops, 2543B0, 248680, 25CFA0, 260900, 260590, 244350, 249860/249C60, DB90.
4. Waiting: `func_0025DA80`, the data-split ones, VU0 bodies, `func_0023E8F0`.
