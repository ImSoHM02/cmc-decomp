# alchemy_1DDC30 hand-off (after alch362)
Scripts: `build/alch362/` (apply.py, guard.py, regionput.py with R set to alch362's worktree;
mkord.py/mkvar*.py write declaration-order variants, runord.sh N... tries ord/vN.txt each).

alch362
- igSkeleton vfunc54 (752 bytes) guarded at 13 diff, colouring only: modifier and the
  transform/`tm` pointer swap s1/s2 in loop 2. Row in docs/hard-functions.md. What worked:
  `world = &boneCache[i];` in both branches, `((igMatrix44f*)arg)[i]` inline, C89 locals shared
  by both loops at the top with `inv` declared second. Avoid: `tm` declared at the top (worse).
- Its `int arg` is really `igMatrix44f*` (proposed-names, rename batch).

Next good target: func_00201120 (944 bytes), the push twin of func_002014D0 (alch360): the
same simple-light append and findSorted; on a miss it inserts the light sorted into
`_lightAttrAddrs` and `_lightAttrStackAddrs` (func_00226460, func_00116490, func_0013A800:
callee types first), then pushes with an igRef store. Type its parameter `igLightStateAttr*`.

Skip (not C-ready): func_00207370 and func_0022A750 (data placement), func_00212EC0 (VU0
`.word` ops), func_00202500 and func_0022D270 (log only); igVertexArrayHelper vfunc54/5C/60
(slot argument types pending).

Open targets, in order (cands_range 100 256, smallest first; none has a row yet)
1. func_00201120 (twin above).
2. vfunc6C igVertexArrayHelper (196 instr), vfunc68 igCommonTraversal (200), vfunc8C
   igTransformSequence1_5 (212), func_00204750 (216), func_00223150, igAnimationDatabase
   vfunc58, func_002006C0, func_0020A490 (220 each), then the 228+ list.
3. igSkeleton vfunc54 (row: one more spelling, then a dump).
4. vfunc60 igShaderProcessor, igActor vfunc8C, func_0021ED20, func_00220EE0 (dumps / FP).

Rows to read: igSkeleton vfunc54, igShaderProcessor vfunc60, igActor vfunc8C.
