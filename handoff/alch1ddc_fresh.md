# alchemy_1DDC30 fresh functions (after alch465)

Band: `cands_range.py alchemy/alchemy_1DDC30 0x1DDC30 0x238790 30 80 --root WT`, largest first.
Scripts: `build/alch465/` (cands_range.py, fam.py, unguard_out.py, docs_add.py; blocks a1-e1).
Run try.sh, py and git as separate plain commands; `tools/lane/try.py put` needs the venv python.

Done: alch460 eight (1900 bytes); alch465 `func_00219930`, `func_002087A0`, `func_00205670`,
`func_0022B160` (exact, 604 bytes), igCommonTraversal `vfunc58` guarded (8 diff, row).

What worked
- A matched twin as the template, written whole: func_00204560 for the model-view top lookup,
  func_00208730 for the morph callback. Four of four first tries this lane.
- A by-value igRef result built in place: `igRef<T> x = f(...);` where the target passes the
  local's address straight to the call (no NULL init).
- Callee defined later in the unit: `extern "C"` prototype (and `struct X;`) above the caller.

Avoid
- The inline `igAttrStackManager::pop`/`push` in this unit are defined after most callers, so
  they do not inline there; and the pop's register numbering is the open func_0020B1A0 puzzle.
- Function-local statics the target keeps in .data (vfuncAC): code exact, relocations not.

Open targets, in order
1. Guarded with rows: igCommonTraversal `vfunc58`, `func_00228DB0`, `func_00213700`.
2. Data placement first: igPsx2EnvironmentMapShader `vfuncAC` (row), func_00207370, func_0022A750.
3. Destructors `__dt__10igGeometryFv`, `__dt__10igUserInfoFv`: need `~T()` declarations in the
   class headers (a ruling on adding them); the 32-instruction band is mostly out-of-line
   `igRef<T>` deleting destructors (compiler-generated, not written as C).
4. `func_00204BF0` (60): its family takes `char* object`; needs a class view first.
5. Rename or ruling first: igTransformSequence1_5 `vfunc90`/`vfuncEC`, igTraversal `apply`,
   igNode `vfunc78`.
