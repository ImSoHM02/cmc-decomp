# alchemy_1DDC30 hand-off (after alch344)
Scripts: `build/alch344/` (apply.py, guard.py, mkov.py with R set; docs_a.py writes a row and
log; log_b.py appends a log text file). Copy them, then set R with the Edit tool.

Done in alch344
- func_00204D80 (568 bytes) exact on the first build: geometry-class callback swap around a
  traversal (`igTraversalFunction saved[32]`, two object-list clears in their own blocks,
  `func_0015DFD0`/`func_0015DF00` prototypes in the body's block).
- func_00232410 (560 bytes) guarded, 87 diff (row): only the loop temporaries differ. Levers:
  `int j = i + 1;` (unfolds the second read and gives `(i + 1) >> 1`), count local before the
  loop with `getCount()`/`getCapacity()` in the three inline appends.

Open targets, in order
1. func_00209BA0 (144 instr): attr-set style push/pop over the node's list at 0x20 with the
   traversal's attr stack manager at 0x34 (0x44 index table, 0x10 stacks), func_00201EF0 after
   each push and pop, pointer-walking loops (`sltu` on an end pointer in fp), bool at 0x24,
   func_00200E70/func_0013A8E0 then func_0022ED40; returns 0 unless the traversal result is 2.
   Read so far (not built): `(igCommonTraversal* t, igAttrSet* set)`; per attr the stack index
   as func_00201A90, `_cachedOverride` (0x18) set to `_count` when negative, then the inline
   `stack->push(attr)` (attr spilled to 0xAC: the `push(&item)` form); then pops in reverse
   (as func_00201E30, override reset to -1) behind a `beqz` on the end pointer.
2. func_00200A30, func_00202500, then cands_range 100-256 on (smallest first; twinfind first:
   the only 1.00 twins in range are the weak dtor copies `__dt__10igGeometryFv` /
   `__dt__10igUserInfoFv`, which are not C targets yet, see ivt2 ruling).
3. func_001FF030 (224 instr), igEnvironmentMapShader2 vfuncC4/C8/A8/B8.
4. Colouring dumps (mwdump): func_00232410's loop temporaries, func_00201A90 /
   igCommonTraversal::vfunc54, func_002018D0, func_002082C0.

Avoid: on func_00232410, a `data` local or a new inline `igTDataList<T>::get(int)` for the pair
read (both fold `i + 1` into `lw 4(a0)`, 117-123 diff); moving j before/after a data local.

Skip: as alch342's list (alch252's list, func_00219930, func_0022D670, func_0021E480,
func_00222F90, func_002194F0, igGroup::vfunc40, func_0020B8F0, func_00225B90, func_0021CA90,
func_00214650, func_0022AC30) and every row.
Rows to read: func_00232410, func_002082C0, func_002018D0.
Constructs for a ruling: `int j = i + 1;` in func_00232410's guarded draft (a named second
index the target keeps as a value).
