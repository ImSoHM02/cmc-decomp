# PS2 layer hand-off (ps2l9; units `alchemy_23DC20` to `alchemy_261EF0`)

Compiler: 3.0.3-020716, `-O4,s -sdatathreshold 1`, `-lang c++`. Handbook §2.9 (alch245-ps2l5 lines).
Log: `docs/matching-log.md` "## ps2l1" .. "## ps2l9". Candidates (sizes are instruction counts):
`py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py alchemy/UNIT 0 FFFFFFFF 100 300 --root .`

## ps2l9 (read first)
- Linked `func_00257D90` (251940, 317): C89 declarations, `n = 0;` assigned before the slot address (keeps the
  scaled index in `a0` as the game does; dump `build/ps2l9/d2`). `Ps2Attr` (251940) now 0x3C bytes.
- Left: `func_002526D0` (157, row: the game sign-extends short products/remainders ours drops), `func_00252B70`
  (132: the game never folds `q++` into offsets and does not narrow `_24 * _08`; log ps2l9).
- `func_00254CC0` dumped: the nop-fill copies B17's `li t1,5`; row says what to look for.
- Scripts `build/ps2l9/`: `putcopy.py UNIT BLOCK OUT` (unit copy with a block in place, for mwdump
  --src-override), `d0.py`/`b70.py`/`d90.py`/`cc9.py` (variants), `docs9.py`, `ho9.py`.

## ps2l8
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
1. 2526D0 (row: sign extensions), then 252B70 (pointer folding/narrowing; same Ps2Attr).
2. Untried in 251940: 258310/258890 (GS packet siblings), 259590, 258E80, 2546F0 (irreducible).
   In 23DC20: 240350/2405C0 (`Ps2DrawFrame` bitfields); in 25BE10: 261710, 261BB0, 25C270 (cands_range 1..900).
3. Rows: 254CC0, 25B2E0/25B670 nops, 2543B0, 248680, 25CFA0, 260900, 260590, 244350, 249860/249C60, DB90.
4. Waiting: `func_0025DA80`, the data-split ones, VU0 bodies, `func_0023E8F0`.
