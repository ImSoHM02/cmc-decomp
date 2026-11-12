# PS2 layer hand-off (ps2l5; units `alchemy_23DC20` to `alchemy_261EF0`)

Compiler: 3.0.3-020716, `-O4,s -sdatathreshold 1`, `-lang c++`. Handbook §2.9 (alch245-ps2l5 lines).
Log: `docs/matching-log.md` "## ps2l1" .. "## ps2l5". Candidates (sizes are instruction counts):
`py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py alchemy/UNIT 0 FFFFFFFF 100 300 --root .`

## colour11 (read first)
- Linked `func_002482E0`: `n = max < count ? max : count;` (the select block turns the slot filler into copy
  mode; matching-notes bullet under colour9's compound-assignment one).
- Guarded, 22 each, rows "(colour11)": `func_00248CF0`, `func_002490C0` (s-registers right; left: zext of the
  count v35 coloured before `mask` v34, `mwdump_read --sim --what renum:v34:v35` fixes all). Find what puts
  the game's mask above the zext; eight spellings ruled out in the rows.
- `func_00243C20` dumped (row): g's ternary temp must be coloured after r's and b's. Next try per the row.
- Scripts `build/colour11/`: `ins11.py BLOCK OUT` (bare block into a scratch unit for `mwdump --src-override`),
  `guard11.py BLOCK`, `compact.py FILE.s [FROM TO]`, `mk_c*.py`/`mk_g*.py` (variants), blocks `c7.txt`, `g2.txt`.
- colour9 before: 247040/2473E0/247790/247F20/261FD0 linked (C89 locals in colouring order, `2u`, `t <= 9`);
  ruling pending on 261FD0's loop-1-only `char* name`.

## ps2l5
- Nothing linked. Guarded, rows "(ps2l5)" in `docs/hard-functions.md`: `func_00247040` (7 diffs, loop
  registers only), `func_002473E0` (9, same), `func_00261FD0` (about 7), `func_00243C20` (one schedule
  difference that shifts everything). `Ps2DrawRegs` (241750) has `_164`/`_16B`/`_16C` now.
- Lever: a table read written twice (`D_004742F0[D_0047A9D0] >> 27`, later `>> 22`) instead of a `flags`
  local: the CSE temp is coloured after later loads (fixed an a1/a2 swap in 247040).
- `static inline flushState(int mask)` (`if (D_003F94D8) { func_002543B0(mask); func_002546F0(mask); }`)
  gives the game's `li a0, 0x1FF` in the `beqz` delay slot; 16 functions call `func_002543B0`.
- Needs a ruling: `if (D_0047A8E0 ^ noColors)` for the game's `xor`/`beqz` (`!=` and `bool` give `beq`).
- Avoid: one big `beginDraw` inline helper for the whole 247040 prologue (drops 46 instructions).

## Open targets, in order
1. The draw-arrays family in 246400: the siblings (`func_00247790`, `func_00247B40`, `func_00247F20`,
   `func_002482E0`, `func_00248CF0`, `func_002490C0`...), which should reuse `setPrim`/`countPrims`/
   `flushState` and the p9 body (`build/ps2l5/p9.txt` in the lane dir; the guarded body in the source).
2. (done) `func_00261FD0`.
3. `func_00243C20` (delay-slot hoisting into the PSM dispatch).
4. ps2l4's rows: `func_0024DB90` (registers only), `func_0025B000`, `func_0024D8E0`/`func_00256EB0`.
5. Fresh, not yet tried: `func_00244350` (132), `func_00240350`/`func_002405C0` (156), `func_002400B0`,
   `func_0024E190`, `func_00250B40`, `func_00260590`, `func_00260900`, `func_0025CFA0`. `func_00250E00`
   is VU0 `madd`/`adda` FPU work (skip unless the ruling covers it).
6. ps2l3/ps2l2 lists: `func_002466E0`, `func_0024E050`, `func_00251940`, `func_0024D270`,
   `func_00261A50`/`func_00245BB0`, `func_00245550`/`func_002456F0`, `func_002557A0`, `func_0024D6B0`,
   `func_00260C20`.
7. Waiting: `func_0025DA80`, the data-split ones, VU0 bodies, `func_0023E8F0` (as in the brief).

## Tooling
- `build/ps2l5/` (gitignored): ps2l4's scripts plus `runp.sh N...` (try.sh on `pN.txt` blocks in
  246400), `perm.py`, `mk8.py`/`mk10.py`/`mk13.py` (247040 variants), `mkh*.py` (261FD0), `mkk3.py`,
  `docs5.py`. `guardput.py UNIT BLOCK NAME` guards a one-function block.
