# alch212 hand-off

Units `alchemy_1911B0`, `alchemy_1DDC30`. Read `docs/matching-log.md` "## alch212" and the hard-functions rows of
`vfunc420__15igVisualContextFiUi` and `func_001FC970`. Scripts (gitignored, this worktree's `build/alch212/`):
`b1.txt`..`b5.txt` blocks for `tools/lane/try.sh UNIT BLOCKS`, `row.py ANCHOR ROWFILE` (adds a hard-functions row).
Triage and guard: `build/tools-shared/worker_tools/alch206/small.py`, `.../alch208/guard.py UNIT BLOCKFILE`.

Done:
- Renamed `vfunc420__15igVisualContextFv` to `vfunc420__15igVisualContextFiUi` (symbol, header slot
  `igCustomState* vfunc420(int collectionIndex, unsigned int stateIndex)`, INCLUDE_ASM); build byte-identical.
- vfunc420 body guarded at 18 diffs (four forms tried; row written). The collection sits in v1 and each failure
  has its own zero store: looks like two inlined bounds-checked getters.
- `func_001FC970` body (the alch206 form, 36 diffs; block in `build/alch212/b5.txt`) under the gates draws
  only the `sltu` bool WARN (fp `9261987a2491`); reverted to INCLUDE_ASM. Once the orchestrator accepts the
  proposed `gate_known` line, put it back with `guard.py alchemy_1DDC30 build/alch212/b5.txt`.

Open, in order:
1. The bare 1DDC30 functions small.py lists are mostly out-of-line constructors, which need a rename and a
   ctor convention from the orchestrator before C can be written:
   `func_001F2AB0` = `__ct__11igTraversalFv` (igObject ctor, vtable, `_travProcs` = 0),
   `func_001E6E60` = `__ct__7igGroupFv`, `func_001E7F00` = `__ct__9igAttrSetFv`.
2. `func_0021CE00` (24 bytes: `((T**)obj->_74->_data)[i]`) and `func_00203180` (bounding box of a
   `D_00473000`-meta node: `if (node->_60) node->vfunc94(arg); func_001D43A0(box, &node->_20); return true;`)
   need their classes from `func_002098A0` and `func_00203400`.
3. Target 3 of alch212's brief not reached: `func_001BEC20`, `func_0021D1D0`, `func_00200C80` (one attempt each).
4. `func_00219A10`, `func_00225D90`, `func_00220BB0` still need their classes.

Avoid: editing the source while the gates run; heredocs, compound lines and `for` loops (the worktree guard).
