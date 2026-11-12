# PS2 layer hand-off (ps2l8; units `alchemy_23DC20` to `alchemy_261EF0`)

Compiler: 3.0.3-020716, `-O4,s -sdatathreshold 1`, `-lang c++`. Handbook §2.9 (alch245-ps2l5 lines).
Log: `docs/matching-log.md` "## ps2l1" .. "## ps2l6". Candidates (sizes are instruction counts):
`py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py alchemy/UNIT 0 FFFFFFFF 100 300 --root .`

## ps2l8 (read first)
- Nothing linked. Guarded with "(ps2l8)" rows: `func_00254CC0` (2: one delay slot on the `mode == 7` test),
  `func_0025B2E0` (145: two extra `nop`s after `lh D_0047A4A8` shift it; loop load order), `func_0025B670`
  (151: same nops, `D_0047D540++` scheduled late). `func_002543B0` row extended with the dump (9, no lever).
- Worked: `Ps2RegQ* r;` declared before `p` (a0/v1 swap in 254CC0); `D_0047D548 > D_0047D540 + D_0047D598`
  for the `slt at` loop branch; `extern volatile int D_0047D560` (game reloads it); `func_00244560()` with no
  argument (the `li a0,1` is ED0's, hoisted); `__int128` copies for the `lq`/`sq` to `D_0047CD30`.
- Layout: `Ps2DrawFrame` (251940) has `_0A0`, `_0B0lo : 2` and `_160f` (`Ps2Fbp`, 9-bit FBP) in an anonymous
  union with `_160` (ruling asked). `D_0047C448`/`D_0047C450` are `Ps2Fbp` in 251940's guarded block.
- Scripts `build/ps2l8/`: `gen43.py V OUT` (2543B0 variants), `edcc0.py`/`edcc1.py`/`edcc2.py` (254CC0),
  `edb2.py` (25B2E0), `ed670.py` (25B670 without the helper), `guard.py UNIT BLOCK`.

## ps2l7
- Linked `func_00252230` (251940): `*(*pp)++ = x` writer; first/last word as `q = *pp; *pp = q + 1; *q = X;`
  (ruling asked). `Ps2DrawFrame` (251940) now has `_030/_038/_068/_070/_110/_118` and size 0x1C0.
- Guarded with "(ps2l7)" rows: `func_002543B0` (9 diff: `D_0047CA60`/`has10` a0/a1 swapped; dump it first),
  `func_00251940` (159: adjoint, minor fusion order; dump the locals version).
- `func_002566B0` (131, not kept): game keeps `lw` for `D_0047C6F8 + 3` into an `sh` (same no-narrowing puzzle as
  244350) and does not fold `p += 2`; `func_00257BB0` gets a second argument (unused-parameter ruling covers it).
- Untried in 251940 (cands_range 100..900): 254CC0 (u64 GS bitfields), 25B2E0, 252B70, 25B670, 2526D0, 258890, ...
  then 25BE10 (10) and 23DC20 (7), then ps2l6's fresh list (2400B0, 24E190, 250B40).
- Scripts `build/ps2l7/`: `gen940.py`/`gen940b.py` (adjoint blocks), `guard.py UNIT BLOCK`, `apply_blk.py SRC BLOCK`.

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
1. The nop puzzle shared by 25B2E0/25B670 (mwdump 25B2E0's nop fill), then 254CC0's last delay slot.
2. Untried in 251940 (cands_range 100..900): 252B70 (VIF unpack setup, 244), 2526D0, 258890, 259590,
   257D90, 258310, 2546F0, 258E80; then 25BE10 (10) and 23DC20 (7); `func_00251940` (adjoint, ps2l7 row).
3. Older rows: 2543B0, 248680, 25CFA0, 260900, 260590, 244350, 249860/249C60, DB90.
4. Waiting: `func_0025DA80`, the data-split ones, VU0 bodies, `func_0023E8F0`.
