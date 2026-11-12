# PS2 layer hand-off (ps2l11; units `alchemy_23DC20` to `alchemy_261EF0`)

Compiler: 3.0.3-020716, `-O4,s -sdatathreshold 1`, `-lang c++`. Handbook §2.9 (alch245-ps2l5 lines).
Log: `docs/matching-log.md` "## ps2l1" .. "## ps2l10". Candidates (sizes are instruction counts):
`py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py alchemy/UNIT 0 FFFFFFFF 100 300 --root .`

## ps2l10
- **`sizeof` is 64-bit in this compiler.** The game's `dsll32`/`dsra32 16` around short products came from
  `a->_24 * (a->_08 * sizeof(float[3]))`: `func_002526D0` 157 -> 21, guarded (`build/ps2l10/v1.txt`). Left: its
  `% 2`/`% 3` remainders (the game tests the int and narrows after the branch; row lists 6 tried forms).
- `func_00258890` (GS image upload) written whole, guarded at 203 (`build/ps2l10/g890a.txt`). The game keeps every
  packet-pointer increment as its own `addiu`; ours folds them into store offsets whatever the C shape (`++` chain,
  quadword union, inline helper). `func_00252B70` shows the same (the ps2l9 log line describes the game's side).
  Find that cause first: it likely unlocks 252B70, 258890, 258310 and the 25BE10 packet writers (261710/261BB0).
- `Ps2Sched` (251940) now runs to 0x41: `_34`, `_38` (buffer), `_3C` (qword count), `_40async : 1` at bit 5.
- Scripts `build/ps2l10/`: `mkv2.py`/`mkv4.py` (2526D0 remainder variants), `mkb70.py` (252B70), `mk890.py`,
  `mk890c.py`, `mk890d.py` (258890 pointer shapes), `docs10.py`, `ho10.py`; ps2l9's copied.

## ps2l11 (read first)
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
1. The folding cause (rows 252B70, 258890): try a 16-byte record copy per `*q++` (261BB0's m2c), then 252B70 with `int q`.
2. 25C270 nop-fill (dump `after-nop-fill` stage); 2526D0 remainders (row). Untried: 258310, 259590, 258E80 (pool refill,
   410 lines), 261710/261BB0 (need 1.), 240350/2405C0 (need `Ps2DrawCtx` 0x00-0x174 laid out).
3. Rows: 254CC0, 25B2E0/25B670 nops, 2543B0, 248680, 25CFA0, 260900, 260590, 244350, 249860/249C60, DB90.
4. Waiting: `func_0025DA80`, the data-split ones, VU0 bodies, `func_0023E8F0`.
