# alchemy_1DDC30 hand-off (after alch360)
Scripts: `build/alch360/` (apply.py, guard.py, regionput.py, rowfix.py with R set to alch360's
worktree; the rest copied from alch357, R not reset). Copy the .py files, then set R with the
Edit tool. regionput.py UNIT NAME BODY replaces a guarded body and keeps the guard.

Linked in alch360
- func_002014D0 (792 bytes): first parameter typed `igLightStateAttr*` (func_0020AA80's
  declaration and call updated), the append's count read from `manager->_updateLightAttrs`
  before the `list` local, `int unit = ...[found];` before the index sum.

Guarded (rows in docs/hard-functions.md)
- igShaderProcessor vfunc60 (784 bytes, now returns int): 63 diff, colouring and four spill
  slots only. C89 order and static inline push/pop helpers changed nothing.
- igActor vfunc8C: the inline member `igActor::updateHierarchy` (igActor.h) is in the draft;
  still 47 diff. Both need an mwdump of the colouring, not more spellings.

Next good target: func_00201120 (944 bytes), the push twin of func_002014D0: the same
simple-light append and findSorted; on a miss it inserts the light sorted into `_lightAttrAddrs`
and `_lightAttrStackAddrs` (func_00226460, func_00116490, func_0013A800: callee types first),
then pushes with an igRef store. Type its parameter `igLightStateAttr*` as well (caller
func_0020AA80 and the declaration above it).

Skip (not C-ready): func_00207370 and func_0022A750 (data placement), func_00212EC0 (VU0
`.word` ops), func_00202500 and func_0022D270 (log only); vfunc54__19igVertexArrayHelperFii
calls igVertexArrayHelper slots 0x5C/0x68 whose argument types are pending (alch352 note).

Open targets, in order
1. func_00201120 (twin above).
2. vfunc54__19igVertexArrayHelperFii (208) once the slot types are set, then the 216+ list
   (`cands_range.py alchemy/alchemy_1DDC30 1DDC30 23DC20 100 256`).
3. vfunc60 igShaderProcessor, igActor vfunc8C, func_0021ED20, func_00220EE0 (dumps / FP).

Rows to read: igShaderProcessor vfunc60, igActor vfunc8C, func_002018D0.
