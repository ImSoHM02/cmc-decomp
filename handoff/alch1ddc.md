# alchemy_1DDC30 hand-off (after alch368)
Scripts: `build/alch368/` (apply.py, guard.py with R set to alch368's worktree; mk.py SRC DST OLD NEW
copies a blocks file with one replacement, `~` for a newline; Git Bash rewrites an argument that
starts with `//`, so edit block headers with the Edit tool; docs1.py/docs2.py append the rows).

alch368 (nothing linked; three drafts guarded with rows, all functionally the same C)
- igAnimationDatabase vfunc58 (872 bytes) at 4 diff: only the tail's counted temporary
  (`return igObjectRef(found);`); the target returns the plain pointer s0 and re-reads the
  temporary into v1. `#include <string.h>` is now in the unit (strlen/strncmp).
- func_0020A490 (880 bytes, igShader multi-pass draw) one instruction short: the target re-loads
  `traversal->_attrStack` for the `_matrixOptimization` push after the model-view top pick; ours
  CSEs it. C89 `list`/`k`/`j` at the top of the inherit block fixed that loop's colouring.
- func_00215A90 (904 bytes, igIniShaderFactory data pump) one instruction short: the nested
  `if (dpi) { ... } return true;` fixed all parameter registers; both meta tests want the
  isof1/alch347 negated inlines (`sltu; xori 1`). Retry with `igObject::isNotOfType` and
  `igMetaObject::isNotSubclassOf` defined inline next to the unit's `func_00160B00` /
  `func_0015DE80` declarations (a try with them inside the block printed `not found (base)`).
- func_002006C0 not written: igAttr slot 0x74 is called with `_capabilityManager` and returns an int
  count; header says `bool vfunc74(igVisualContext*)`. Logged in proposed-names; waits for that.

Skip (not C-ready): as before (func_00207370, func_0022A750, func_00212EC0, func_00202500,
func_0022D270, igVertexArrayHelper vfunc54/5C/60/6C, igCommonTraversal vfunc68,
igTransformSequence1_5 vfunc8C), plus func_002006C0 until the slot 0x74 signature lands.

Open targets, in order
1. func_00215A90 (isNotOfType retry above; likely exact), then func_0020A490, vfunc58 (rows).
2. The 228+ list from `cands_range.py alchemy/alchemy_1DDC30 1DDC30 23DC20 100 500`, smallest
   first: igVertexArrayHelper vfunc90 (228), vfunc68 (236), func_002363E0 (236), func_0021F110 (240),
   func_00231CC0 (240), func_0020E680 (244), func_0020AD20 (252).
3. func_00201120, igSkeleton vfunc54, igShaderProcessor vfunc60, igActor vfunc8C (rows).

Rows to read: func_00215A90, func_0020A490, vfunc58__19igAnimationDatabaseFPCc.
