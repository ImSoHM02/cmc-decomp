# Hand-off: colour (after colour6)

Done in colour6 (bare, full build OK): igSkeleton `vfunc54` (alchemy_1DDC30, 752 bytes). Lever from
the dump: the inline `modifiers->get(j)` result temp is numbered after every named local, so it
outranked the inner block's `tm`; `igAnimationModifier* modifier = ((igAnimationModifier**)modifiers->_data)[j];`
(a block local, the unit's usual direct read) numbers it among the named locals. Row moved to
docs/hard-functions-done.md; new bullet in docs/matching-notes.md 3.0b52 (colour6).

Open targets, in order:
1. igAnimationDatabase `vfunc58` (alchemy_1DDC30, 4): dump of `return igObjectRef(found);` shows
   one slot read after the addRef block serving both the return and the destructor's test; the
   target returns `found` (s0). A named `result` + `return found;` returns s0 but its destructor
   reads `_ptr` once (no re-read after the decrement store): 21. Next: dump d too and compare why
   the named local's second read is CSE'd across the store.
2. `func_001C3E40` (alchemy_1911B0, 6): pre-allocation scheduler dump: the three argument loads
   tie exactly (earliest, deadline, height), code selection emits arg 0 first. Locals for px/py
   and a static inline for the data change nothing (both 6). Next: psm back as an argument (an
   inline call among the args) to see how code selection orders the remaining args.
3. `func_00189B90`, `func_00188020` (alchemy_1169E0, 4 each), igPsx2VisualContext `vfunc20`
   (alchemy_1911B0, 10): not reached; only a real C-level cause counts (ruling colour2).
4. igVertexArray2Helper `vfuncAC`, `func_0020AD20`: see colour5's notes in their rows.

What worked
- `python tools/mwdump.py SRC FUNC --out F:/dcw/work/<lane>/dN`; with same-named functions pick
  the number by the largest `capture/*-after-register-allocation.txt` and pass `--function N`.
- `tools/mwdump_read.py DIR --function N --class GPR`, `--sim --target vA=sX,vB=sY` (lists the
  single renumberings that give it), `--sched` (ties: same earliest/deadline/height go to
  code-selection order).

Scripts (build/colour6/): mkb.py UNIT NAME OUT (guarded region to a #nm block), putbare.py,
mvrow.py, rownotes.py, notes.py (R set to this worktree).
Rows: docs/hard-functions.md vfunc58__19igAnimationDatabaseFPCc, func_001C3E40, func_00188020,
func_00189B90, vfunc20__19igPsx2VisualContextFi.
