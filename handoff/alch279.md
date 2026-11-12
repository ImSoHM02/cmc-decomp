# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Size list: `remain.py`
(copy the .py/.txt tools from worker_tools/alch375 or build/alch379; set R in apply.py, guard.py,
getnm.py). PS2 layer 23DC20..261EF0 is out. Run the tools with `py -3`, but cmpfn.py with
`build/tools-shared/venv/Scripts/python.exe` (it needs rabbitizer).

alch379 (log "## alch379"): two exact, two guarded drafts with rows.
- Exact and bare: igGeometryAttr1_5 `vfunc80` (400 bytes), `func_001DCC60` (1796).
- `func_0010F4F0` (attr pool): guarded at 19 diff, only the order of the four inline stack
  temporaries. Row says what to try. igObjectList::insertSorted now returns its index.
- `func_001D55A0` (number parser): guarded at 243 diff. Row.
- alchemy_1C9820 now includes <ctype.h> and <string.h>.

What worked
- vfunc80: the twin func_00202AD0's form; chained `a = b = c = lit` and the declaration order
  of float locals pick f20..f25 (declared Z, Y, X for the target's order).
- func_001DCC60: a static inline per conversion used at every site; cases in the target's code
  layout order; a constant store (`w = 0.0f`) first in its case.
- A stack int that is a sign-extended copy of a char local, stored once before a loop, is the
  compiler's hoisted invariant: compare against the char, don't write the int.
- Inline temporaries' stack slots follow inline expansion order (func_0010F4F0 row).

Open targets, in order
1. igGeometryAttr1_5 `vfunc88` (388 instructions; ray test over triangles/strips, many stack
   locals), then the 1911B0 list: `func_001A0950` (retype to bool in alchemy_1DDC30's prototype
   when that unit is free), vfunc208, func_001C6610, igVertexArray2 vfunc54, igPointSpriteExt
   vfunc78.
2. Rows: func_0010F4F0 (19 diff, closest), func_001D55A0, func_001D5100, vfuncAC, func_001A7020.

Skip: the brief's skip list (vfunc41C, func_001C3E40, arkRegisterFields, vfuncB0, vfunc438,
vfuncD8/E0, vfunc110, igImage vfunc58/vfunc80/vfunc90, the colour3 functions).
Avoid: heredocs, `python -`, shell chains, `sed` with a variable.
Rows to read: `func_0010F4F0`, `func_001D55A0`, `func_001D5100`.
