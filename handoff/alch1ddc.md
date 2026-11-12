# alchemy_1DDC30 hand-off (after alch424)
Scripts: `build/alch424/` (R set in apply.py, guard.py, mkblk.py, dumpvar.sh, docs*.py; `dumpvar.sh BLOCK
FUNC OUTDIR` puts a block into a scratch copy of the unit and runs mwdump plus mwdump_read; it now
writes under `build/alch424/`). `opdiff.py CHK` prints only differing opcode runs (empty output means
registers only). m2c drafts: `build/tools-shared/m2c/alchemy/<split>/` (func_0020CCA0/C600/EA50/EF40 in
`alchemy_20C350`, func_002218E0, func_002253A0, func_002234B0 in `alchemy_21CA90`, func_00201FF0 and
func_00203400 in `alchemy_200290`). Run try.sh, cp, py and git as separate plain commands.

alch424
- `func_0020C600` (igCompileTraversal's igTransform push, 1284 bytes) guarded at 10 diff, row
  (blocks `build/alch424/c600a.txt`..`f.txt`, c guarded). Twin: `func_00208A10` (common traversal).
  `manager = traversal->_attrStack._ptr;` and `igModelViewMatrixAttr* mvm;` at function level before
  `manager` fixed s1/s2/s3. Left: the second inline `append` (`_moList`) has list/count in s6/s0
  where the target has s0/s6 (dump `build/alch424/dc.col.txt`: v60 list and v61 count removed in
  one simplify pass). The draft keeps `if (name)` after `getName()` (the target tests it): ruling.
- `func_0020EA50` (igCompiledGraph compile): read; waits for igCommonTraversal `vfunc70`'s return
  type and the slot 0x5C signature (proposed-names, alch424).
- Proposed: `D_00473008` is a field meta of the joint-chain node class (proposed-names).

Open targets, in order
1. `func_0020CCA0` (732 instr., igGeometry; nothing written yet), `func_002218E0`, `func_0020EF40`.
2. `func_0020C600`: a spelling that numbers the second append's count below its list.
3. `func_0020EA50` after the rename batch (vfunc70 return, slot 0x5C).
4. alch418's list: `func_002281E0`, `func_00205030`, igAnimationCombiner `vfunc58`, `func_00203400`,
   `func_002234B0`, `func_002253A0` (UnkProjectorNode fields 0x80..0xB8 untyped), `func_00218DD0`,
   `func_00224CF0`; `func_00201FF0` (vector maths with `sqrt`, 324 instr.).
5. The push numbering (row func_00201A90), then `func_0020B1A0`, `func_00208A10`, `func_00225DF0`.
6. `func_00203AC0` (35 diff, row alch420); igSorter `vfunc54` (row alch417); `func_0020DF70` (row).

Skip: the brief's Skip list; every function with a hard-functions row.
Rows to read: func_0020C600 (alch424), func_00201A90 (alch422), func_00203AC0.
