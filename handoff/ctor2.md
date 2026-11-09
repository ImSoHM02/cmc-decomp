# ctor2 hand-off (2026-11-09)

Read: `docs/matching-log.md` "## ctor2" and "## ctor1"; `handoff/ctor1.md` for the recipe.

## Done
- igCommonTraversal converted: its 24 raw reference members are `igRef<T>` (`/* hand: ctor2 */`
  lines in `include/alchemy/igCommonTraversal.h`), `instantiateVtable__17igCommonTraversalFv`
  (0x1F26D0) in C with the standard body, the 24 constructor copies named in
  `config/symbol_addrs.txt`, 20 INCLUDE_ASM lines dropped (0x1F2980-0x1F2AA0 and
  `__ct__11igTraversalFv`). No member left raw.
- The only code the change shifted was exact `func_00209080` (0x209080). Fixed by reading the held
  pointer directly: `igAttrStackManager* manager = traversal->_attrStack._ptr;`. Through
  `operator T*()` MWCC 3.0b52 gives `manager` s0 instead of s2 (s0/s1/s2 rotate). Swapping the
  declaration order of `manager` and `target` only swaps the two loads; registers stay wrong.
  `._ptr` reads already appear about 118 times in `src/`; the spelling is up for a ruling.
- The full build stayed byte-identical with no other change, igFrustCullTraversal included.

## Next
1. igFrustCullTraversal (derives from igCommonTraversal; after this lane).
2. What ctor3 doesn't take of refcopy1's list: igSorter, igCompiledGraph (0x1F0BA0),
   igPsx2EnvironmentMapShader (0x1FBBF0) are ctor3's.
3. The `0x1E6D40` group (`__ct__7igGroupFv` 0x1E6E60), emitter still open.

## Watch
- Five copies named here sit earlier in the image and keep INCLUDE_ASM under their `func_` names
  (0x1262B0, 0x1E19C0, 0x1F0EB0, 0x1F1BE0, 0x1F1BF0); the split kept the `func_` asm files and
  the build links. ctor1 renamed 0x1999E0's line; not needed here.
- A header change recompiles most Alchemy units: a full build is about 3 minutes, an
  unchanged-header rebuild of one unit about 40 s. `build/ctor2/cmp.sh START STOP` diffs a range.
