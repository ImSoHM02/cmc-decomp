# alchemy_1DDC30 hand-off (after alch365)
Scripts: `build/alch365/` (apply.py, guard.py, regionput.py with R set to alch365's worktree;
mkord.py/runord.sh write and try declaration-order variants; docs*.py append the docs rows).

alch365
- func_00204750 (864 bytes) and func_00223150 (852 bytes, igPlanarShadowShader draw) exact, bare.
  What worked: plain C straight from the asm; the stack local declared before the first call
  that reads another traversal field; typed first parameters (`igPlanarShadowShader*`) with the
  matched caller's cast local retyped; func_002018D0's three-way top pick and func_002099E0's
  pool allocation as templates.
- func_00201120 (940 bytes) guarded at 43 diff (registers and frame slots only). Row in
  docs/hard-functions.md. The twin's `int count = manager->_updateLightAttrs->getCount();`
  before the list local fixed the first append. Avoid: an `insertSorted` inline on
  igTNonRefCountedObjectList (stores the key before the list load; not the original form).
  The push colouring is the same open puzzle as func_00201A90 (wants a mwdump).
- Slot-signature gaps logged in proposed-names (igCommonTraversal vfunc68 and
  igTransformSequence1_5 vfunc8C take an argument; igVertexArrayHelper vfunc6C's int is a list).
  func_00116490's first parameter should be `igTDataList<igObject*>*` (now cast at one site).

Skip (not C-ready): func_00207370 and func_0022A750 (data placement), func_00212EC0 (VU0
`.word` ops), func_00202500 and func_0022D270 (log only); igVertexArrayHelper vfunc54/5C/60/6C,
igCommonTraversal vfunc68, igTransformSequence1_5 vfunc8C (slot signatures pending).

Open targets, in order
1. igAnimationDatabase vfunc58 (220 instr), func_002006C0 (220; an igRef return through slot
   0x54 into 0x9C(sp), then slot 0x74; func_002264F0 first), func_0020A490 (220).
2. Then the 228+ list: `py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py
   alchemy/alchemy_1DDC30 1DDC30 23DC20 100 500`, smallest first, twins first.
3. func_00201120 (row: a mwdump of slot and colouring order, or try count/key as top C89 locals).
4. igSkeleton vfunc54, igShaderProcessor vfunc60, igActor vfunc8C (dumps / colouring).

Rows to read: func_00201120, func_00201A90, igSkeleton vfunc54.
