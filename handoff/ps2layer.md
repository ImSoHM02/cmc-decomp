# PS2 layer hand-off (ps2l3; units `alchemy_23DC20` to `alchemy_261EF0`)

Compiler: 3.0.3-020716, `-O4,s -sdatathreshold 1`, `-lang c++`. Handbook §2.9 (alch245-ps2l3 lines).
Log: `docs/matching-log.md` "## ps2l1" .. "## ps2l3". Candidates:
`py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py alchemy/UNIT LO HI 60 256`.

## ps2l3
- Exact in place: `func_0024A0E0` (246400, VIF UNPACK writer), `func_00251BA0` (251940, 4x4 inverse).
- Guarded (row): `func_002466E0` (channel shutdown). `Ps2Sched` in 246400 gained `_10`, `_1C`,
  `Ps2Sched* _34` (ring link), bits `_40b3`/`_40b4`; `D_0047A5A0` there is now `Ps2Sched*[]`.
- Row only: `func_0024E050` (VIF code quads; the zero code is an inline byte loop with a null test).

## Levers that worked here
- Float locals: 3.0.3 gives f20 (and the lowest spill slot) to the first declared local, so the
  declaration order is the reverse of the game's register order (`float m33, m23, m13, m03; ...`).
- Bottom-test loops (`i = 0; do { ... } while (i < N);`) where the game has no jump to the test.
- A `short` the game does not re-sign-extend is an `int` parameter.
- A guarded callee needs its prototype in the matched body's block, or the full build fails.
- ps2l1/ps2l2 levers still hold (ternary clamps, `x - 1U`, ruled `mfc0`/`sync`/`ei`, decl order).

## Open targets, in order
1. The `lq`/`sq` template family: `func_0024D8E0`, `func_0024DB90`, `func_0025B000` copy a 16-byte
   (`func_00256EB0` writes a 0x30-byte GS packet, then copies its 3 quads to `D_0047CD00`.. with `lq`/`sq`;
   (or 24-byte) data template into the stack with `lq`/`sq`, then edit bitfields (GIF tag NREG at
   byte 7 bits 4-7). Find the type first: a 16-byte aligned struct (an `__int128` member, see
   alchemy_23DC20.c) with byte bitfields.
2. `func_0024E050` row (try a constructor/inline clear helper), `func_002466E0` row (bit test as a
   value).
3. `func_00251940` (adjugate, 152 instructions: `func_00251D90` inlined 16 times with `mula`/`madd`).
4. ps2l2's list: `func_0024D270`, the `lui at` question (`func_002611A0`, `func_00260B90`,
   `func_00261070`, `func_00246910`), `func_00261A50`/`func_00245BB0`, `func_00245550`/`func_002456F0`,
   `func_002557A0`; then 246400's 140-256 candidates (`func_00250E00`, `func_0024E190`, ...).
5. Waiting for the data split / VU0 / later lanes: as in the brief (`func_0025DA80`, `func_0023E8F0`).

## Tooling
- `build/ps2l3/` (gitignored): ps2l2's scripts plus docs_l3.py, ed1.py, fix_h5.py, fix_h6.py.
  Blocks: e1-e5 (24E050), f3 (24A0E0, exact), g2 (2466E0), h5/h6 (251BA0, exact).
- Write variants with the Write tool or a script file; sed one-liners are fine for single-line swaps.
