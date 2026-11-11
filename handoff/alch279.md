# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Size list: `remain.py`
(copy the .py/.txt tools from worker_tools/alch375; set R in apply.py, guard.py, getnm.py and
docs375.py). PS2 layer 23DC20..261EF0 is out. Run the tools with `py -3`, but cmpfn.py with
`build/tools-shared/venv/Scripts/python.exe` (it needs rabbitizer).

alch375 (log "## alch375"): four functions done, two guarded drafts.
- Exact and bare: igImage `vfunc5C` (1204 bytes), `func_00115310` (1048),
  igVisualContextAttrDefaultManager `vfunc58` (416).
- igImage `vfunc58`: guarded, exact (cmpfn, 0 diff) once the slot takes `int width, int height`
  (proposed-names alch375). Rename batch: change igImage.h + symbol_addrs, then unguard.
- `func_001D5100` (ray/triangle): guarded at 152 diff; row says what to try next.

What worked
- vfunc5C: every scalar declared first, C89 style, in spill-slot order; a loop counter declared
  before the row pointer puts the counter in fp and the pointer on the stack.
- Bool-returning static inlines (`v >= lo && v <= hi`) give the target's materialised 1/0 per
  test; several -2 returns sharing one block means one combined `if`.
- Testing a slot signature: edit the header only for the try, run try.sh (scores "not found"),
  then `cmpfn.py UNIT newname oldname`; restore the header before the full build.

Open targets, in order
1. 1C9820/1027D0: `func_001D55A0` (336), `func_0010F4F0` (364), igGeometryAttr1_5 `vfunc88`
   (388) and `vfunc80` (100), `func_001DCC60` (452).
2. 1911B0: vfunc208, func_001C6610, igVertexArray2 vfunc54, func_001A0950 (igImage format
   convert; returns bool, callers mask andi 0xFF), igPointSpriteExt vfunc78.
3. Rows: vfuncAC (4 diff), func_001A7020, func_001A3C90, func_001D43A0, func_001D5100.

Skip: the brief's skip list (vfunc41C, func_001C3E40, arkRegisterFields, vfuncB0, vfunc438,
vfuncD8/E0, vfunc110, igImage vfunc80/vfunc90, the colour3 functions).
Avoid: heredocs, `python -`, shell chains, `sed` with a variable.
Rows to read: `vfunc58__7igImageFP7igImageiiUsUs`, `func_001D5100`.
