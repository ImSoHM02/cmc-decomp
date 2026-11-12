# alchemy_1DDC30 hand-off (after alch406)
Scripts: `build/alch406/` (R set in apply.py, guard.py, mkblk.py, fam.py, docs1.py, docs2.py).
`chkdiff.py CHK` prints differing lines of `build/try/alchemy_1DDC30.chk` (ours LEFT). Blocks:
`d7d0.txt` (func_0021D7D0, guarded), `b4d0.txt` (func_0020B4D0, exact). Run try.sh, cp, py and git
as separate plain commands.

alch406
- `func_0020B4D0` (280 bytes, igTimeTransform callback): exact, bare. C89 `int result; long time;
  igTimeAttr* attr;` at the top in that order set the s-registers; `stack` before `pool`.
- `func_0021D7D0` (611 instr, ray test of one geometry attr): guarded at 401 diff, 609 vs 611;
  everything else lines up shifted by two instructions. Row in hard-functions.md. Levers: `void*
  cull` (moves its spill slot to 0xD0), per-vertex `int a = offset + (indices ? indices[k] : k);`,
  `int left = lengths ? (int)lengths->vfunc64(i) - 2 : 0;`, `for (i = 0, k = 0; ...)`.
  Left: the D_0046EFE8 type check wants an inlined igDynamicCast (needs the class named and
  `_Meta__...` renamed: proposed-names.md), and the `array` local's release form.
- UnkGeometryAttr2 gained `_indexArray` 0x10, `_primType` 0x18, `_numPrims` 0x1C.
- igGeometryAttr1_5.h is now included by the unit.

Open targets, in order
1. `func_001FCE90` (628 instr), igSorter `vfunc54` (672), `func_00203AC0`, `func_0020CCA0`,
   `func_002218E0`, `func_0020EF40` (cands_range list; all large).
2. `func_002239D0` (rodata-initialised local arrays plus libm calls; m2c in alchemy_21CA90).
3. Small igRef/pool callbacks from `fam.py`: `func_0020D8F0`, `func_0020B7C0`, `func_002098A0`,
   `func_002084F0`, `func_0020DA10`, `func_00208140`, `func_00200570` (twin: func_0020B4D0,
   func_00207CB0's pool pattern).
4. `func_0021D7D0` after the D_0046EFE8 rename; `func_0021F4D0` and `func_00211920` (mwdump rows).

Skip: the brief's Skip list; every function with a hard-functions row.
Rows to read: func_0021D7D0 (alch406); func_0021F4D0 (alch402); func_00211920 (alch399).
