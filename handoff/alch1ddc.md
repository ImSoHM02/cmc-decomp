# alchemy_1DDC30 hand-off (after alch432)
Scripts: `build/alch430/` (R set in apply.py, guard.py, mkblk.py, mkea.py, dumpvar.sh; dumpvar writes
its scratch copy to build/alch430, the dump where its third argument says). `opdiff.py
build/try/alchemy_1DDC30.chk` prints only differing opcode runs. alch432's block edits:
`build/alch432/mk18*.py`. m2c drafts: `build/tools-shared/m2c/alchemy/<split>/` (func_0020CCA0/C600/
EA50/EF40 in `alchemy_20C350`; func_002218E0, func_002253A0, func_002234B0 in `alchemy_21CA90`;
func_00201FF0, func_00203400 in `alchemy_200290`). Run try.sh, cp, py and git as separate plain
commands. A block for a guarded function needs `#nm` as its second line. Rebuild the objdiff base
object before equiv_check (`ninja build/objdiff/src/alchemy/alchemy_1DDC30.c.o`); equiv_check needs
the venv Python.

alch432 (nothing linked; rows updated)
- `func_0020CCA0` (124): the target's flag sets are `daddiu s3,zero,1`. Only `bool found = false;`
  (an initialised declaration) gives daddiu here, but it hoists the clear into the prologue (135-168).
  `int found`: no change.
- `func_002218E0` (794 committed, 585 without the pass guard but equiv WARN): the frame's extra 0x10
  is in the spill area (two `more` spills vs one, plus the target's `next*4` spill), not the locals.
  The target's search-loop entry (pass-count re-read, `slti 2`, hoisted `_attrLists`) sits after the
  return; `while`, a `lists` local and a fresh counter all leave it inline.
- `func_0020EA50` (121): dump `build/alch432/dea50`; `--sim` finds no clean renumbering for
  graph s1 / traversal s0 / group s2; group C89: no change.

Open targets, in order
1. `func_0020EF40` (911 vs 929): mwdump the transform loop for s8; the bool tests as inline members.
2. `func_0020CCA0`: a spelling that clears an initialised bool after the `_trigger` return.
3. `func_002218E0`: dump the loop stages of `build/alch432/f18e0j.txt` for the out-of-line entry.
4. `func_0020EA50`: check the target's loop-temp registers, then a lever that colours group last.
5. `func_0020C600` (10); igVertexArrayHelper `vfunc70` (row, `build/rename42/v70.txt`).
6. alch418's list: `func_002281E0`, `func_00205030`, igAnimationCombiner `vfunc58`,
   `func_00203400`, `func_002234B0` (about 20 untyped globals D_00473DF0..E98: type them first),
   `func_002253A0`, `func_00218DD0`, `func_00224CF0`, `func_00201FF0`.
7. The push numbering (row func_00201A90), then `func_0020B1A0`, `func_00208A10`, `func_00225DF0`.

Skip: the brief's Skip list; every function with a hard-functions row except the ones above.
Rows to read: func_0020EF40 and func_0020EA50, func_002218E0, func_0020CCA0 (all with alch432 notes).
