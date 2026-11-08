# alch14 chain hand-off (alchemy_1DDC30), after alch135

Read `docs/matching-log.md` "## alch135" and "## reread2"; rows in hard-functions.md for
`func_00231A20` and `func_00201D50` (both new, alch135).

## Done by alch135 (exact, linked)
- `vfunc74__19igInterpretedShaderFv`, `func_0022EC60`, `func_00229AA0`.
- igSorter.h: typed fields 0x0C-0x28 (`_lightAttrs`/`_firstAttrs` at 0x24/0x28).
- Of `worker_tools/alch130/callers.txt`, these are now exact: vfunc78, vfunc7C, vfunc20
  (earlier lanes) and the three above.

## Open targets, in order
1. `func_00231A20` (guarded, 9 diffs, registers only): `last` must share s0 with `arg`
   and `found`. Next: allocator dump with `reread2/t.sh`, or one variable for last/found.
2. `func_0022AA20` (70 lines, not started): `(igSorter* sorter, ? a1, igAttrStackManager* m)`
   from `func_0020A850(traversal, a1)`: top of the igModelViewMatrixAttr stack (slot
   `m->_attrStackIndexTable[igModelViewMatrixAttr::_Meta->_id]`, top = count ? data[count-1]
   : 0) appended to `sorter->_lightAttrs->_contents`, then
   `func_0013A8E0(sorter->_lightAttrs->_contents, a1->0x1C->_count, a1->0x1C->_data)`.
   Find a1's type first (func_0020A850's second argument).
3. `func_0020DF70`, `func_00201EF0`, `func_0022AB20`, then callers.txt by size.
4. `func_00201A90` / `func_00201D50` / `func_00201B60` (attr spilled to 0x5C): an inline
   `push(const T&)` does not take the parameter's address (row); look for the real cause.

## What worked
- An append whose value comes from a field: load the value into a local before the
  reread2 pair (`igAttr* attr = s->_lightAttrs; int index = ...getCount(); list = ...;`).
- A field pointer used for a store and then a member call: a local (`igBitMask* mask`),
  else the store forces a reload.
- `setCount(0, 4)` folds to the target's `cap < 0` test; written-out `set` with
  `index >= 0` when the index is not constant.

## Avoid
- Compound shell commands with `&&` and python/heredocs (the worktree guard refuses them);
  run commands one by one.
- `func_00201EF0` / `func_00201D50` / `func_00201A90` are declared with
  `igMatrixOptStateAttr*` at the top of the unit; a block with `igAttr*` will not compile.

## Half-done
Nothing uncommitted besides gitignored blocks in `build/alch135/`.
