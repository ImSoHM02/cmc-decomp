# Hand-off: colour (after colour3)

Open targets, in order:
1. igPsx2VisualContext `vfunc20` (alchemy_1911B0, guarded, 10 diff): only the first of the twelve
   inlined pushes still has stack s2 / index s1. Cause (dump `vfunc20__19igPsx2VisualContextFi-1`,
   function 725): the inline's `this` is numbered before its `index` at each site. The function-level
   `igMatrixStack* stack;` reused at all sites makes sites 2..12 split webs (fixed); the first web
   keeps the variable's low number. Needs a real earlier use of `stack` (none visible in the target
   before 0xEC); a use added only to move the web is refused (ruling colour2).
2. igMallocMemoryPool `vfuncF4` (alchemy_1169E0, guarded, 8 diff): block order solved with the `== 0`
   lever; left: the pad-byte `lbu` is scheduled before the masked size's `and` (v0/v1 swapped in the
   sum). Next: `--sched` dump of that block. The sum's operand order changes nothing.
3. igArenaMemoryPool `vfunc164` (alchemy_1169E0, guarded, alch377's unit): same block-order puzzle;
   try `if (chunk->_isLarge == 0) return small; return large;` first.
4. igVertexArray2Helper `vfuncE4`/`vfuncE8` (alchemy_1911B0, 31 each): not started (float registers
   in the vec2/vec3 arms of the kind 5/9 fallback chain); one dump of vfuncE4 first.
5. func_00189B90 (4), func_00188020 (4): see colour2's notes in their rows.

What worked
- `x == 0` instead of `!x` keeps an if/return/return in source order: the front end turns `!x ? a : b`
  (all spellings) into `x ? b : a` before code selection; `== 0` is left alone. Look for other rows
  with "bnez on a flag to the arm written second" (igMallocMemoryPool vfunc164/13C linked).
- A function-level local reused at each inlined call site (split webs) for "inline `this` vs local"
  register swaps.

Avoid: block-scoped locals per site (same as the inline's own numbering, no change).

Rows: docs/hard-functions.md vfunc20__19igPsx2VisualContextFi, vfuncF4__18igMallocMemoryPoolFPv,
vfunc164__17igArenaMemoryPoolFPv; docs/matching-notes.md 3.0b52 (the two colour3 bullets before
"Reading a dump"). Scripts (build/colour3/): gen20.py, put20.py (vfunc20 variants), ext.py (guarded
body to a #nm block), fgen.py (vfuncF4), m5.txt, f1.txt.
