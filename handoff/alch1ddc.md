# alchemy_1DDC30 hand-off (after alch428)
Scripts: `build/alch428/` (R set in apply.py, guard.py; copy dumpvar.sh from alch425 and set its R).
`opdiff.py CHK` prints only differing opcode runs; `ed*.py` are one-off block edits (examples).
m2c drafts: `build/tools-shared/m2c/alchemy/<split>/` (func_0020CCA0/C600/EA50/EF40 in
`alchemy_20C350`; func_002218E0, func_002253A0, func_002234B0 in `alchemy_21CA90`; func_00201FF0,
func_00203400 in `alchemy_200290`). Run try.sh, cp, py and git as separate plain commands.
Careful: `tools/lane/try.py put` with a block without a `#nm` line puts the body in bare; use
guard.py for guarded drafts, and `git checkout` the unit before a new try if a draft is still put in.
Rebuild the objdiff base object before equiv_check (`ninja build/objdiff/src/alchemy/alchemy_1DDC30.c.o`).

alch428
- `func_002218E0` (igMultiTextureShader optimiser, 3312 bytes) written whole, guarded at 794
  (equiv NOTE only). Best score 585 is block `f18e0c.txt` without the `if (passes >= 2)` search
  guard, but that draws a WARN. Levers that worked: `data[next++]` x4, an `int` flag, one counter
  `j` shared by three loops. Left: frame 0x160 vs 0x150 (one slot too many), the search's entry
  block at the function end, inner-loop spills. `(int)image->_pz >= 4` needs a ruling.
- igVertexArrayHelper `vfunc98`: two more tries, still 15 (row).

Open targets, in order
1. `func_002218E0`: dump the frame slots (row), then the `setObject` temporary spelling.
2. `func_0020EF40` (1013 lines, two inline VU0 matrix multiplies: owner exception 2026-11-11
   allows the VU0 asm blocks; nothing written yet).
3. `func_0020CCA0` (guarded 124, block `build/alch425/cca0e.txt`): one dumpvar dump of found/attr.
4. `func_0020EA50` (121, registers), igVertexArrayHelper `vfunc70` (row, `build/rename42/v70.txt`).
5. `func_0020C600` (10): a spelling that numbers the second append's count below its list.
6. alch418's list: `func_002281E0`, `func_00205030`, igAnimationCombiner `vfunc58`,
   `func_00203400`, `func_002234B0`, `func_002253A0`, `func_00218DD0`, `func_00224CF0`, `func_00201FF0`.
7. The push numbering (row func_00201A90), then `func_0020B1A0`, `func_00208A10`, `func_00225DF0`.
8. `func_00203AC0` (row alch420); igSorter `vfunc54` (row alch417); `func_0020DF70` (row).

Skip: the brief's Skip list; every function with a hard-functions row.
Rows to read: func_002218E0 (alch428), func_0020CCA0 (alch425), vfunc98 (rename42/alch428).
