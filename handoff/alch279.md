# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Size list: `remain.py`
(copy the .py/.txt tools from build/alch385 or worker_tools/alch385; set R in apply.py, guard.py,
getnm.py, dumpasm.py, unguard.py). PS2 layer 23DC20..261EF0 is out. Run the tools with `py -3`,
but cmpfn.py and rng.py with `build/tools-shared/venv/Scripts/python.exe`.

alch385 (log "## alch385"): two exact, one new guarded draft.
- New `igRef<T>::instantiate(pool, igTakeReference)` (ruling alch384) in igObject.h.
- igPsx2VisualContext `vfunc208`: exact (tag + the `level == 0` block holds only `_34`).
- `func_001C8C30`: exact (tag at both creates, `igVertexData::setData`, an `indexCount` local
  before the final call, `normals` declared before the `igRef` locals).
- igPointSpriteExt `vfunc78`: guarded at 432 (one-word shift): the target clears the corner array
  with a null-tested byte loop; every initialiser form gives a rodata template copy.

Tools: `rng.py UNIT NAME LO HI` prints ours | target for an instruction range from the objdiff
object; `unguard.py UNIT NAME BLOCK` replaces a guarded region with an exact block.

What worked
- An inline setter where the target reads the argument before the object (`setData`).
- A local for a nested call's result where the target calls it before loading the other args.
- Declaration order of a plain pointer local against `igRef` locals fixes prologue scheduling.

Open targets, in order
1. igGeometryAttr1_5 `vfunc88` (388, many stack locals; not started).
2. `cands_range.py` over the four units, 100 to 500 instructions, smallest first.
3. igPointSpriteExt `vfunc78`: only with a construct for the null-tested byte clear (row).
4. Rows: igVertexArray2 `vfunc54`, `func_001A0950`, `func_001D5100`.

Skip: the brief's skip list.
Avoid: heredocs, `python -`, shell chains, `sed` with a variable.
Rows to read: `vfunc78__16igPointSpriteExtFUiUi`, `func_001A0950`, `vfunc54__14igVertexArray2...`.
