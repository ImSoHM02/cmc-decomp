# Hand-off: colour (after colour7)

Done in colour7: igAnimationDatabase `vfunc58` (alchemy_1DDC30, 872 bytes) is exact in the base
object and in try.sh's full-build check with `(void)igObjectRef(found); return found;` (a
full-expression temporary). It is committed GUARDED until the orchestrator rules on the construct;
if accepted, unguard it and move its row to docs/hard-functions-done.md.

Lesson (docs/matching-notes.md 3.0b52, colour7 bullet): two reads of a named local's frame slot
are CSE'd by the optimiser; reads of a compiler temporary's slot are not (the temporary's
destructor re-reads `_ptr` after the decrement store).

Open targets, in order:
1. igVertexArrayHelper `vfunc90` (alchemy_1DDC30, one load short) and igGeometryAttr1_5
   `vfunc8C`/`vfunc90` (alchemy_1027D0): the format slot is read twice (`sw; lw; andi; lw; ori`),
   the temporary pattern above. Look for a form where slot 0x5C's format is held in a compiler
   temporary or reached through an inline member's `this`, not a plain named local.
2. `func_0020A490` (alchemy_1DDC30): the dump shows the push's `_attrStack` is the pick's CSE
   temp already at code selection (function 1015, `dmove r4, r51`): the cause is before the
   backend. `._ptr` on the push and a static inline pick: 183 each. Needs two loads in the IR.
3. `func_001C3E40` (alchemy_1911B0, 6): psm as an argument again is worse (57). Arg 0 must load
   after args 1 and 2 in the loop calls; find a matched caller with that order.
4. igVertexArray2Helper `vfuncAC` (4): `component + data->_componentSize * index` unchanged.
5. `func_00188020`, `func_00189B90` (alchemy_1169E0), igPsx2VisualContext `vfunc20`: not reached.

What worked
- `python tools/mwdump.py SRC FUNC --src-override VARIANT.c --out F:/dcw/work/<lane>/dN` dumps a
  variant without touching src; with same-named functions pick the largest
  `capture/*-after-code-selection.txt`.
- build/colour7/vsrc.py UNIT OUT OLD NEW (variant source), mkb.py UNIT NAME OUT OLD NEW (blocks
  file), rowapp.py KEY TEXTFILE (append to a row's last cell). R is set to the colour7 worktree.
- A blocks file without the `#nm` line makes try.sh check the body bare, full build included.

Rows: docs/hard-functions.md vfunc58__19igAnimationDatabaseFPCc, func_0020A490,
igVertexArrayHelper `vfunc90`, func_001C3E40, vfuncAC__20igVertexArray2HelperFii.
