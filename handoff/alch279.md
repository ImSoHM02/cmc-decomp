# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Size list: `remain.py`
(copy the .py/.txt tools from build/alch384 or worker_tools/alch382; set R in apply.py, guard.py,
getnm.py, dumpasm.py). PS2 layer 23DC20..261EF0 is out. Run the tools with `py -3`, but cmpfn.py
with `build/tools-shared/venv/Scripts/python.exe`.

alch384 (log "## alch384"): no exact; two new guarded drafts with rows.
- `func_001A0950`: guarded at 57 diffs, s-register colouring only. `func_001A0890` now takes the
  converter as a by-value `igRef<igImageConvert>` (bytes unchanged, build OK).
- igVertexArray2 `vfunc54`: guarded at 31 diffs (i/j colouring in the 0xF00/0xF0000 nested loops,
  one format reload). New inline `igVertexArray2Helper::setVertexArray` (object kept as base).
- igPsx2VisualContext `vfunc208`: the alch382 ruling's tagged-temporary assignment is 326 diffs
  (operator=(const igRef&) adds addRef + the temporary's release; the call runs before the
  release). Still guarded at 1. `func_001C8C30` would get the same extra code: not tried.

What worked
- `(unsigned int)(x - K) <= N` gives the target's `sltiu at` + `bnez at`; `< N+1` gives
  `sltiu v0`; `>=`/`<=` on the enum gives signed `slti`.
- `(unsigned short)a | ((unsigned short)b << 16)` for `lhu` loads of 32-bit fields.
- Out-parameter slot order: declare in the target's address order (higher slot first).
- An inline setter on the callee's class where the target stores through `12(s0)` from the
  object pointer instead of a field address.

Open targets, in order
1. igPointSpriteExt `vfunc78` (480 instructions; not started).
2. igGeometryAttr1_5 `vfunc88` (388, many stack locals).
3. `cands_range.py` over the four units, 100 to 500 instructions, smallest first.
4. Rows: func_001D5100, func_001A7020, func_001A3C90, func_001D43A0, func_001D55A0.
5. The new rows (func_001A0950, vfunc54) only with a new idea from the row's "next".

Skip: the brief's skip list; vfunc208 and func_001C8C30 (need a ruling on a tagged instantiate).
Avoid: heredocs, `python -`, shell chains, `sed` with a variable.
Rows to read: `func_001A0950`, `vfunc54__14igVertexArray2...`, `vfunc208__19igPsx2VisualContextFiP7igImagei`.
