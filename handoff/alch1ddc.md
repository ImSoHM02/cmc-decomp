# alchemy_1DDC30 hand-off (after alch397)
Scripts: `build/alch397/` (R set in apply.py, guard.py, mkblk.py, putp2.py, mvglob*.py, docs*.py).
`compact.py ASM` prints an asm file with every inline igRef release folded to one `RELEASE` line
and `%hi` loads tagged `[D_x]`: the igRef-heavy builders read in a third of the lines.
chkdiff.py CHK prints the differing lines of `build/try/alchemy_1DDC30.chk` (ours LEFT).
Run try.sh, cp, py and git as separate plain commands; write scripts with the Write tool.

alch397 (four exact, 4256 bytes, all bare)
- igEnvironmentMapShader2 `vfuncC4` (2000 bytes): `_field = igRef<T>(T::instantiateFromPool(
  func_00160E30(this)), igTakeOver);` then setters through the field; registry read in vfunc28's
  twin form (`igRegistry* registry = ...; bool value = true; ...(&value, value, 1)`).
- igEnvironmentMapShader2 `vfuncBC`/`vfuncC0`: `D_00473D40/48/50` are plain pointers (raw store,
  `if (p) { igObjectRef::release(p); p = NULL; }`), `D_00473D68` an igRef (`instantiate`, `= NULL`).
- igPsx2EnvironmentMapShader `vfuncBC` (1616 bytes): base slot then `if (!D) { D.instantiate(...);
  setters }` blocks; exact on the first build.
- `func_00202E70` (240 bytes): `igRef<igAABox> box(..., igTakeReference());` (igTakeOver lacks
  the 3.0b52 tag byte), `return kind <= 0;` (asks a ruling).
- `func_00202F60` (twin): guarded at 5 diff (two frame slots swapped), row written.
Lesson: the igRef builder families go exact when written straight from the compacted asm.
`build/alch397/fam.py` lists the unit's bare functions that call instantiateFromPool, by size.

Open targets, in order
1. `cands_range.py alchemy/alchemy_1DDC30 1DDC30 23DC20 500 900`, smallest first:
   `func_00211920` (540, cube-texture image builder: `igRef<igImage> images[6]` with array
   destructors at each early return; looked at, not written), `func_0021B890`, `func_0021F4D0`,
   `func_00214EE0`, `func_0021D7D0`, `func_001FCE90`, igSorter `vfunc54`, ...
2. `func_002239D0` (300).
3. Other igRef builder families: grep the INCLUDE_ASM list for `instantiateFromPool` callers.

Skip: the brief's Skip list; igPsx2EnvironmentMapShader `vfuncB8` (slot signature, see
proposed-names alch397) and `vfuncAC` (function-local static matrix: data placement); every
function with a hard-functions row.
Rows to read: func_00202F60; func_00209FF0; igMorphInstance vfunc64; igVertexArrayHelper vfunc68.
