# alchemy_1DDC30 hand-off (after alch328)
Scripts: `build/alch328/` (apply.py, guard.py, rowcheck.py with R set; d3.py adds log/handbook/names
lines by key; twinfind.py, cands2.py from alch324). Copy them, then set R with the Edit tool.

Done in alch328 (exact, unguarded):
- func_00204560 (492 bytes): geometry callback of the draw node in D_00473C60 (unit view
  `UnkGeometryDrawNode : igNode`, slot 0x9C, mask at 0xB8); func_00202A00's bit append inlined.
- func_0022B1E0 (488 bytes): timed child switch (unit view `UnkTimedSwitch : igGroup`), doubles.
- igCompileTraversal::vfunc74 (504 bytes): three written-out list clears in their own blocks.

Levers that worked
- `int last = count - 1;` (and `int index = call(...);`) as locals where the target keeps the
  `addiu -1` / the call before the list load; in place the -1 folds into a `-4`/`-8` offset.
- The target's `xor`/`sltiu`/`xori` bool with branches: `if (p) b = !(p->_count == 0); else b = false;`.
- Delay-slot select `x = A; if (n > 1) x = B;` (`n >= 2` and `2 <= n` gave `slti v1`, target `slti at`).
- s-register swap: C89 declaration `unsigned int index;` before `bool textured;`.
- Soft doubles (dpsub/dpdiv/_dpflt/litodp) come out of plain `double` C; `(int)floor(x)` is dptoli.

Open targets, in order
1. func_0021CA90 (igRef by-value return, igFile instantiate; looked at, not started), func_00225B90,
   func_001FF840, func_0022AC30, then cands_range 100-256 upward.
2. igCompileTraversal::vfunc54: blocked on a rename (its a1 goes on to `igTraversal::vfunc54`,
   declared `()`); see docs/proposed-names.md alch328.
3. igEnvironmentMapShader2 vfuncC4 / C8 / A8 / B8 (brief target 2, not started).
4. func_002018D0 (binary search of `_lightAttrAddrs`), func_002143F0 (inline child count; drafts
   m1/m2 in build/alch328): two tries each. alch328 ran m1 once: 87 diff, the count read through
   v1 and `_childList` loaded again (`lw 0x1C(s3)`) before the element; next: an inline
   `getChildCount()` on igGroup in igGroup.h, the count taken through it.

Skip: as alch324's hand-off (alch252's list, func_00219930, func_0022D670, func_0021E480,
func_00222F90, func_002194F0, igGroup::vfunc40, func_0020B8F0).
Constructs for a ruling: `!(stack->_count == 0)` (func_00204560); the view structs
`UnkGeometryDrawNode` and `UnkTimedSwitch`; vfunc74's three written-out clears (an inline
`removeAll`-like member on the object list may be the original).
