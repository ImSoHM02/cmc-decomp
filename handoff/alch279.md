# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Size list: `remain.py`
(copy the .py/.txt tools from build/alch382 or worker_tools/alch379; set R in apply.py, guard.py,
getnm.py, dumpasm.py). PS2 layer 23DC20..261EF0 is out. Run the tools with `py -3`, but cmpfn.py
with `build/tools-shared/venv/Scripts/python.exe`.

alch382 (log "## alch382"): one exact, one guarded at 1 diff.
- Exact and bare: `func_001C6610` (1612 bytes), from the sibling `func_001C6C60`.
- igPsx2VisualContext `vfunc208`: guarded at 1 diff, only the take-over tag byte before
  `temp.instantiate(NULL)` (same as func_001C8C30, igref3). Needs a ruling, not more tries.
  Slot 0x208 now returns bool in both headers.

What worked
- `static inline bool isMeta(igObject* object, igMetaObject* meta) { return meta == object->getMeta(); }`
  (in alchemy_1911B0 above func_001C6610): an inline's parameter spills with `sw`, the plain
  expression `X::_Meta == d->getMeta()` spills with `sq`; `hasMeta` reverses the `bne` operands.
  Use it wherever a meta-test chain spills the loaded meta with `sw`.
- One reused local for repeated lookups (`vdata = func_001A8850(...)` four times) gives the
  target's s-register order; separate locals did not.
- `int flag = 1; if (x == K) flag = 0;` after loading the other argument into a local, for a
  `li 1` / `move 0` pair around a `bne` (a ternary or `!=` folds to `sltu`).
- igPsx2TexEntry `_20`/`_24` must stay unsigned (freeTexture's `multu`); cast for a sign test.

Open targets, in order
1. igVertexArray2 `vfunc54` (440), igPointSpriteExt `vfunc78` (480), `func_001A0950` (452,
   returns bool; the prototype in alchemy_1911B0 at line ~4848 is already bool).
2. igGeometryAttr1_5 `vfunc88` (388, many stack locals).
3. `cands_range.py` over the four units, 100 to 500 instructions, smallest first.
4. Rows: func_001D5100, func_001A7020, func_001A3C90, func_001D43A0, func_001D55A0.

Skip: the brief's skip list; vfunc208 (ruling).
Avoid: heredocs, `python -`, shell chains, `sed` with a variable.
Rows to read: `vfunc208__19igPsx2VisualContextFiP7igImagei`, `func_001C8C30`.
