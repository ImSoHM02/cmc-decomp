# PS2 layer hand-off (ps2l15; units `alchemy_23DC20` to `alchemy_261EF0`)

Compiler: 3.0.3-020716-bn (hazard2: no block-end load `nop`), `-O4,s -sdatathreshold 1`, `-lang c++`. Handbook §2.9 (alch245-ps2l5 lines).
Log: `docs/matching-log.md` "## ps2l1" .. "## ps2l15" and "## hazard2". Candidates (sizes are instruction counts):
`py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py alchemy/UNIT 0 FFFFFFFF 100 300 --root .`

## ps2l15 (read first)
- Builds at `nice -n 19`, `-j2` (owner's machine; a full build took about 10 minutes at idle priority).
- Linked `func_00240350` (full-screen clear sprite). `Ps2DrawCtx` in alchemy_23DC20 now has fields at 0x00-0xA0 and
  anonymous unions `{ s64; struct {...} _NNNs; }` at 0x100/0x138/0x160/0x170 (no anonymous structs in 3.0.3, so the
  bitfields are `->_138s._138b1` and so on). Lever (ruling asked): the game keeps the `D_0047C420` load across a
  64-bit store; a block-scoped `Ps2DrawCtx* c = D_0047C420;` around those statements gives it.
- `func_002405C0` guarded at 14 diffs (equiv OK): only x0/h swap t0/a3; declaration order does not move them (row).
  First declared local takes a0, then a2, here; `bot, top, n` order gave s0-s2.
- Scripts `build/ps2l15/`: ps2l14's, plus `st1.py`/`st2.py` (struct edits), `g5c0.py` (guard with head externs),
  `docs15*.py`, `ho15.py`; blocks `a2.txt` (240350 exact), `b3.txt` (2405C0 best), `b4.txt`.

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
1. 2405C0 (x0/h registers: dump it), 23FE30 (branch layout), 248680 (registers, colour14 above), then untried
   258310, 258E80, 261710/261BB0. Other draw-context users may now type their fields from the extended `Ps2DrawCtx`.
2. 251FD0 / 260FB0 (dump lines in their rows), the `sltu/xori/bnez` boolean (2466E0, 25F2C0).
3. Rows: 2526D0, 254CC0, 2543B0, 25CFA0, 260900, 260590; the `break`-to-shared-return lever (257CF0) may fit.
4. Waiting: `func_0025DA80`, the data-split ones, VU0 bodies, `func_0023E8F0`.
