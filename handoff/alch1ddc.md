# alchemy_1DDC30 hand-off (after alch422)
Scripts: `build/alch422/` (R set in apply.py, guard.py, dumpvar.sh; `dumpvar.sh BLOCK FUNC OUTDIR`
puts a block into a scratch copy of the unit and runs mwdump plus mwdump_read). `opdiff.py CHK`
prints only the opcode runs that differ in `build/try/alchemy_1DDC30.chk`. m2c drafts are under
`build/tools-shared/m2c/alchemy/<split>/` (func_0020CCA0/C600/EA50/EF40 in `alchemy_20C350`,
func_002218E0 in `alchemy_21CA90`, func_00203AC0 in `alchemy_200290`, the igVertexArrayHelper ones
in `alchemy_225B90`). Run try.sh, cp, py and git as separate plain commands.

alch422
- `func_0020CBA0` EXACT (244 bytes): a list local before the inline `find(T*)` sets its store order.
- `func_0020DF70` 14 diff, INCLUDE_ASM, row (best block `build/alch422/v2/df70c.txt`).
- Push numbering (`func_00201A90`, row): named locals, the inline push's `count` included, are
  numbered in source order before any temp; a local with two definitions takes temp numbers. The
  target needs manager < count < stack < index: the index reuse gives index s0 (11 diff, block
  `build/alch422/v2/a.txt`), but `stack` must also be numbered after `count`, which no
  single-definition named outer local is. `get(index)` is coalesced into the named `stack` (no change).
- igVertexArrayHelper `vfunc70`/`vfunc8C`/`vfunc94`/`vfunc98`/`vfuncAC` are `Fv` placeholders
  whose bodies take arguments: they wait for a rename batch (proposed-names, alch422 entry).
- func_0020CCA0 (igGeometry), func_0020C600 (igTransform) and func_0020EA50 are igCompileTraversal
  code: fields in `igCompileTraversal.h` (0x1D8 `_mvmList`, 0x1DC `_xformInfoList`, 0x1E8 `_bound`,
  0x1EC `_transformList`); `func_00108120` = igModelViewMatrixAttr, `func_001F2270` =
  igCompiledTransform, `func_001D3CE0` = igAABox `instantiateFromPool`; `func_0020D810`/`D820` are
  the out-of-line igVec3f `operator[]`. Twin for the sorter/push tail: `func_00209FF0`.

Open targets, in order
1. `func_0020CCA0` (732 instr.), `func_0020C600` (324), `func_002218E0`, `func_0020EF40`,
   `func_0020EA50`, using the types above.
2. The push numbering (row func_00201A90): a spelling where `stack` is numbered late without a
   refused construct; then `func_0020B1A0`, `func_00208A10`, `func_00225DF0`, igCommonTraversal `vfunc54`.
3. alch418's list (from alch419's hand-off): `func_002281E0`, `func_00205030`, igAnimationCombiner
   `vfunc58`, `func_00203400`, `func_002234B0`, `func_002253A0`, `func_00218DD0`, `func_00224CF0`
   (the igVertexArrayHelper ones wait for the rename batch).
4. `func_00203AC0` (35 diff, row alch420); igSorter `vfunc54` (row alch417); `func_001FCE90`
   (behav HIT, row alch414); `func_00208140`/`func_002082C0` (mwdump, rows).
5. `func_00223E80` waits for `func_002239D0` (data placement).

Skip: the brief's Skip list; every function with a hard-functions row.
Rows to read: func_00201A90 (alch422), func_0020B1A0, func_00203AC0, igSorter `vfunc54`.
