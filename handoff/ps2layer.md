# PS2 layer hand-off (ps2l7; units `alchemy_23DC20` to `alchemy_261EF0`)

Compiler: 3.0.3-020716, `-O4,s -sdatathreshold 1`, `-lang c++`. Handbook §2.9 (alch245-ps2l5 lines).
Log: `docs/matching-log.md` "## ps2l1" .. "## ps2l6". Candidates (sizes are instruction counts):
`py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py alchemy/UNIT 0 FFFFFFFF 100 300 --root .`

## ps2l7 (read first)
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

## ps2l6
- Nothing linked. Guarded with rows "(ps2l6)" in `docs/hard-functions.md`: `func_00244350` (241750, two
  narrowings the game does not do), `func_00260590` (25BE10), `func_00260900` (25BE10, constants only),
  `func_0025CFA0` (25BE10, one pointer reload after a 64-bit store). Blocks in `build/ps2l6/` (lane dir).
- Worked: `i = 0; do { ...; i++; } while (i < 20);` for a constant-bound loop the game enters without a
  jump (260900); the slot of 260590 in a local register loop (ruling needed); `func_0025C020(t, n)` with an
  unused second parameter puts the neighbour in a1 as the game does (not kept; ruling needed).
- Layout: `Ps2Clamp` (u64 bitfields) at 0x40/0x48 of 25BE10's `Ps2DrawMode`; `Ps2DmaTagHi` moved above
  `func_00244350`; `Ps2TMode`/`Ps2TCount` moved above `func_00260900`.

## Open targets, in order
1. The rows above: 25CFA0 (closest: find a spelling that keeps `D_0047C420` in a0 across the `sd`), 260900
   (dump), 260590 (dump of the two-parameter variant), 244350 (why no narrowing).
2. Fresh, not yet tried: `func_00240350`/`func_002405C0` (156; need `Ps2DrawCtx` fields 0x00-0xE0 and
   0x100-0x174 in 23DC20, 64-bit save/restore of five GS registers around `func_0024DB90`),
   `func_002400B0`, `func_0024E190`, `func_00250B40`. Skip `func_00250E00` (VU0).
3. The 249860/249C60 row (one fix serves both), `func_00248680`.
4. ps2l4's rows: `func_0024DB90` (colour13 dump in row), `func_0025B000`, `func_0024D8E0`/`func_00256EB0`.
5. ps2l3/ps2l2 lists: `func_002466E0`, `func_0024E050`, `func_00251940`, `func_0024D270`,
   `func_00261A50`/`func_00245BB0`, `func_00245550`/`func_002456F0`, `func_002557A0`, `func_0024D6B0`.
6. Waiting: `func_0025DA80`, the data-split ones, VU0 bodies, `func_0023E8F0`.
