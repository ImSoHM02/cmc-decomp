# PS2 layer hand-off (ps2l4; units `alchemy_23DC20` to `alchemy_261EF0`)

Compiler: 3.0.3-020716, `-O4,s -sdatathreshold 1`, `-lang c++`. Handbook §2.9 (alch245-ps2l4 lines).
Log: `docs/matching-log.md` "## ps2l1" .. "## ps2l4". Candidates:
`py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py alchemy/UNIT 0 FFFFFFFF 60 256 --root .`
(the 60-140 range is nearly empty now: what is left are the rows below).

## ps2l4
- Guarded (rows in `docs/hard-functions.md`, "(ps2l4)"): `func_0024D8E0` (78 diffs), `func_0024DB90` (49,
  registers only), `func_00256EB0` (107), `func_0025B000` (32). No new exact function.
- Type changes: `D_0047D578` is `s64` (251940); 246400's `Ps2Sched` has `unsigned int _28`, and
  `Ps2DrawCtx` starts with `s64 _000[0x24]` (GS register mirror indexed by register number).

## Levers found here
- The `lq`/`sq` template copy needs no special type: a plain struct copy of a 16-byte aligned global
  into a local gives it. A struct of `u64` bitfields (`u64 _0 : 60; u64 _7hi : 4; s64 _8;`) gives the
  game's `ld`/`sd` pair copy into the packet and the `lbu`/`sb` NREG write.
- 64-bit constants: write `-1LL`, `0xELL` (a `u64` -1 is built the long way; an `int` negative into a
  `u64` field becomes `0xFFFFFFxx`).
- Earlier levers (ps2l1-ps2l3) still hold: decl order, ternary clamps, `x - 1U`, bottom-test loops.

## Open targets, in order
1. `func_0024DB90` (registers only: try a separate `n * 4` local or the regs pointer advanced another
   way, then the declaration order of `p`/`tp`/`tag`).
2. `func_0025B000` (s0/s1 swap on the two param field addresses; `D_0047D580 = -1` store placement).
3. `func_0024D8E0`, `func_00256EB0`: the game keeps `p += 0x20` as a real `addiu` and walks a second
   pointer; ours folds into offsets. Try a shared `static inline` packet helper or a `char** pp` cursor.
   `func_00256EB0` also loads its eight shorts with `lh` before `sb` (ours `lb`).
4. ps2l3's rows: `func_002466E0` (bit test as a value), `func_0024E050`; then `func_00251940`
   (adjugate), ps2l2's list (`func_0024D270`, `func_00261A50`/`func_00245BB0`,
   `func_00245550`/`func_002456F0`, `func_002557A0`), `func_0024D6B0`, `func_00260C20`.
5. Waiting: `func_0025DA80`, the data-split ones, VU0 bodies, `func_0023E8F0` (as in the brief).

## Tooling
- `build/ps2l4/` (gitignored): ps2l3's scripts plus docs_l4.py, sw2.py, mk_c2.py. Blocks: a1-a5
  (24D8E0), b1-b3 (25B000), c1/c2 (256EB0), d1-d3 (24DB90); the guarded bodies are a5, b3, c1, d3.
- `guardput.py UNIT BLOCK NAME` puts a block in guarded; check the NON_MATCHING side compiles with
  `tools/cc.py --base <mwcc> <as> src/... out.o ... -DNON_MATCHING` (full paths to the tools).
