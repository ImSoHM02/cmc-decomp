# alchemy_1DDC30 hand-off (after alch430)
Scripts: `build/alch430/` (R set in apply.py, guard.py, mkblk.py, dumpvar.sh; dumpvar writes to
build/alch430). `opdiff.py build/try/alchemy_1DDC30.chk` prints only differing opcode runs; `ed*.py`
and `mkea.py` are one-off block edits (examples). m2c drafts: `build/tools-shared/m2c/alchemy/<split>/`
(func_0020CCA0/C600/EA50/EF40 in `alchemy_20C350`; func_002218E0, func_002253A0, func_002234B0 in
`alchemy_21CA90`; func_00201FF0, func_00203400 in `alchemy_200290`). Run try.sh, cp, py and git as
separate plain commands. A block for a guarded function needs `#nm` as its second line.
Rebuild the objdiff base object before equiv_check (`ninja build/objdiff/src/alchemy/alchemy_1DDC30.c.o`).

alch430
- `func_0020EF40` (igCompiledGraph instantiation, 3716 bytes) written whole, guarded (block
  `build/alch430/ef40e.txt`, 911 vs 929 instructions, equiv NOTE only). The VU0 products are a
  unit-local `static inline UnkVu0Multiply` (C ifs around inline asm, the `sw` lines of the
  unaligned store inside the asm: ruling asked). Left: s8 (one register more in the transform
  loop), two materialised bools that every spelling folds, and the light-state re-test.
- `func_0020EA50`: traversal declared C89 first: no change (121); a clone local: 132.
- `func_0020CCA0`: one dumpvar dump (`build/alch430/dcca0.col.txt`): `found` is v34 -> s2, `attr` v40 -> s3 (row).

Open targets, in order
1. `func_0020EF40`: mwdump the transform loop for the s8 register; try the bool tests as inline
   members in `igCompiledGraph.h` / the attr-stack header (header includes needed).
2. `func_0020CCA0` (guarded 124): read the dump for found/attr numbering.
3. `func_002218E0` (guarded 794): one frame-slot dump (0x160 against 0x150), then the search as a `while`.
4. `func_0020EA50` (121): mwdump of the numbering first (4 builds tried in all).
5. `func_0020C600` (10); igVertexArrayHelper `vfunc70` (row, `build/rename42/v70.txt`).
6. alch418's list: `func_002281E0`, `func_00205030`, igAnimationCombiner `vfunc58`,
   `func_00203400`, `func_002234B0`, `func_002253A0`, `func_00218DD0`, `func_00224CF0`, `func_00201FF0`.
7. The push numbering (row func_00201A90), then `func_0020B1A0`, `func_00208A10`, `func_00225DF0`.

Skip: the brief's Skip list; every function with a hard-functions row except the ones above.
Rows to read: func_0020EF40 and func_0020EA50 (alch430), func_002218E0 (alch428), func_0020CCA0 (alch425).
