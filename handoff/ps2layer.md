# PS2 layer hand-off (ps2l6; units `alchemy_23DC20` to `alchemy_261EF0`)

Compiler: 3.0.3-020716, `-O4,s -sdatathreshold 1`, `-lang c++`. Handbook §2.9 (alch245-ps2l5 lines).
Log: `docs/matching-log.md` "## ps2l1" .. "## ps2l6". Candidates (sizes are instruction counts):
`py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py alchemy/UNIT 0 FFFFFFFF 100 300 --root .`

## colour11 (read first)
- Linked `func_002482E0`: `n = max < count ? max : count;` (the select block turns the slot filler into copy
  mode; matching-notes bullet under colour9's compound-assignment one).
- Linked `func_00248CF0`, `func_002490C0` (indexed draws): `extern u64 D_0047A8E8;` (as `s64` the shared zext
  took mask's register). `func_002494B0` too (2482E0's body, indexed).
  Still asm: `func_00248680`, `func_00249860` (prim 6, 256), `func_00249C60`.
- `func_00243C20` dumped (row): g's ternary temp must be coloured after r's and b's. Next try per the row.
- Scripts `build/colour11/`: `ins11.py BLOCK OUT` (bare block into a scratch unit for `mwdump --src-override`),
  `guard11.py BLOCK`, `compact.py FILE.s [FROM TO]`, `mk_c*.py`/`mk_g*.py` (variants), blocks `c7.txt`, `g2.txt` (exact with the u64 extern).
- colour9 before: 247040/2473E0/247790/247F20/261FD0 linked (C89 locals in colouring order, `2u`, `t <= 9`);
  ruling pending on 261FD0's loop-1-only `char* name`.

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
3. colour lanes' draw-arrays family and `func_00243C20` (see colour9 above).
4. ps2l4's rows: `func_0024DB90`, `func_0025B000`, `func_0024D8E0`/`func_00256EB0`.
5. ps2l3/ps2l2 lists: `func_002466E0`, `func_0024E050`, `func_00251940`, `func_0024D270`,
   `func_00261A50`/`func_00245BB0`, `func_00245550`/`func_002456F0`, `func_002557A0`, `func_0024D6B0`.
6. Waiting: `func_0025DA80`, the data-split ones, VU0 bodies, `func_0023E8F0`.

## Tooling
- `build/ps2l6/` (gitignored): `guard.py UNIT BLOCK NAME [bare]` (puts a block in guarded, or bare),
  `cols.py CHK OUT` (writes both columns of a try.sh .chk for `diff`), `apply_blk.py`, `cands2.py`.
