# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Size list: `remain.py`
(copy the .py/.txt tools from worker_tools/alch389 or alch385; set R in apply.py, guard.py,
getnm.py, dumpasm.py, unguard.py). PS2 layer 23DC20..261EF0 is out. Run the tools with `py -3`,
but rng.py with `build/tools-shared/venv/Scripts/python.exe` and the unit as `alchemy/UNIT`.

alch389 (log "## alch389"): nothing linked; one new guarded draft, three rows updated.
- igGeometryAttr1_5 `vfunc88`: guarded at 263 (`build/alch389/v88f2.txt`). The same body with
  `goto done` out of the strip loops is at 73 (`v88g2.txt`, measurement only, goto refused):
  the target keeps `hit` in a stack byte; `break` plus `if (hit) break;` puts it in a register.
  An orchestrator ruling on that exit decides whether the 73 form can go on.
- `cands_range.py` over the four units at 100 to 500 instructions lists only skip-listed bodies.

What worked in vfunc88's goto form
- `for (j = 0, i = 0; ...)` in both triangle loops (the target zeroes j in each arm).
- Declarations `i`, `j`, `indices`, `hit` for s2, s1, s0; the void* parameter cast at each
  call (a `ray` local took s8).

Avoid (no change): swapping loop counter names (colouring follows live ranges); format-field
inlines by value in igVertexArray2 `vfunc54` (by reference: 233); dx/dy/dz locals in
`func_001D5100`; the nulldef2 select or a reordered copy loop in `func_001A0950`.

Open targets, in order
1. igGeometryAttr1_5 `vfunc88`: a ruling on the strip-search exit, then the indexed strip
   branch's spill slots and `mult` operand order (row).
2. igVertexArray2 `vfunc54` (31): a `format` spelling that is not CSE'd across the loop exit.
3. `func_001A0950` (57), `func_001D5100` (152): colouring; rows.
4. igPointSpriteExt `vfunc78`: only with a construct for the null-tested byte clear (row).

Skip: the brief's skip list.
Avoid: heredocs, `python -`, shell chains, `sed` with a variable.
Rows to read: `vfunc88__17igGeometryAttr1_5...`, `vfunc54__14igVertexArray2...`, `func_001A0950`.
