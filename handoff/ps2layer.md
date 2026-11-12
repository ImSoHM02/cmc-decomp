# PS2 layer hand-off (colour13; units `alchemy_23DC20` to `alchemy_261EF0`)

Compiler: 3.0.3-020716, `-O4,s -sdatathreshold 1`, `-lang c++`. Handbook §2.9 (alch245-ps2l5 lines).
Log: `docs/matching-log.md` "## ps2l1" .. "## ps2l6". Candidates (sizes are instruction counts):
`py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py alchemy/UNIT 0 FFFFFFFF 100 300 --root .`

## colour13 (read first)
- Linked `func_00243C20` (576 bytes): each case's FBMSK terms in block-scoped locals declared `bm, rm, gm, am`
  and assigned g, r, b, a. Function-level locals split into webs at the 2nd-4th sites, numbered in assignment
  order (first assigned highest); block-scoped locals give each site its own numbers (reverse of declaration).
- Guarded `func_00249860` (prim 6) and `func_00249C60` (indexed twin), one row: the `D_0047A950` CSE temp is
  numbered below the `D_0047A960[0] ? 4 : 0` select and loses v1; locals/inline/`&&` spellings do not move it.
- `func_0024DB90` row: the `n * 4` CSE temp is numbered just above the arguments and takes s1; the game's
  value is a late temp (sim). Three spellings in the row.
- Not started: `func_00248680` (408 instructions, strip batching with a 16-entry stack array), `func_0025B000`.
- Scripts `build/colour13/`: `mk11.py` (243C20 variants), `mka.py`/`mk5.py`/`mk6.py` (249860/249C60),
  `mke.py` (DB90), `ins11.py`/`ins13.py BLOCK OUT` (bare/guarded block into a scratch unit for mwdump).

## colour11
- Linked 2482E0 (ternary min: copy-mode slot filler), 248CF0/2490C0/2494B0 (`extern u64 D_0047A8E8`).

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

## Tooling
- `build/ps2l6/` (gitignored): `guard.py UNIT BLOCK NAME [bare]` (puts a block in guarded, or bare),
  `cols.py CHK OUT` (writes both columns of a try.sh .chk for `diff`), `apply_blk.py`, `cands2.py`.
