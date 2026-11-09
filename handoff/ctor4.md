# ctor4 hand-off (2026-11-09)

Read: `docs/matching-log.md` "## ctor4", "## ctor2"; `handoff/ctor1.md` for the recipe.

## Done
- igFrustCullTraversal (alchemy_1DDC30): `_boundingBox` and `_cd` are `igRef<T>` (`/* hand: ctor4 */`
  in `include/alchemy/igFrustCullTraversal.h`), `instantiateVtable__20igFrustCullTraversalFv`
  (0x1EE8F0) in C with the standard body. Named: `__dt__17igCommonTraversalFv` 0x1EE9B0,
  `__ct__28igRef<19igClippingStateAttr>Fv` 0x1EF120, `__ct__15igRef<7igAABox>Fv` 0x1EF130,
  `__ct__17igCommonTraversalFv` 0x1EF140. INCLUDE_ASM dropped for those and 0x1EF0A0
  (`__dt__28igRef<19igClippingStateAttr>Fv`, already named). Full build byte-identical first try,
  no other code moved.
- The 19 `__dt__<n>igRef<...>Fv` copies 0x1EF210-0x1EFB10 after it (igCommonTraversal's member
  types, emitted after the out-of-line `__dt__17igCommonTraversalFv`) were already named; their
  INCLUDE_ASM lines are dropped and they link from C. Ours emits 21 there: the extra
  `igRef<igStringObjList>` and `igRef<igVisualContext>` destructors are named in other units and
  do not land in this run; the build stays byte-identical.

## Next: igPsx2VisualContext (alchemy_1911B0, ivt 0x1992E0), not started
- The ivt calls, in order: `__ct__15igVisualContextFv`, `igRef<igIntList>` @0x14C (copy 0x1262B0,
  1169E0), igMatrix44f @0x304, igVec4f @0x36C, 0x1999D0 @0x3AC, 0x1999C0 @0x3B0, 0x1999B0 @0x3B4,
  0x1999A0 x12 @0x3CC-0x3F8 (`igRef<igMatrixStack>`), igVec4f @0x520, 0x199980 @0x544
  (`_videoMode`: needs a type with a constructor), igVec4f @0x598.
- Copies after it: 0x1994C0 (base dtor, likely `__dt__15igVisualContextFv`), 0x199880
  `__dt__29igRef<20igPsx2VertexArray1_1>Fv` (so `_pVertexArray` is `igRef<igPsx2VertexArray1_1>`
  in the original, header says `igRef<igVertexArray>`), 0x199900 `__dt__22igRef<13igMatrixStack>Fv`,
  then ctor copies 0x1999A0-0x1999D0, igVec4f, igMatrix44f, `__ct__15igVisualContextFv` 0x199A20.
- Members to convert: `_pTexLoadedList` and the 12 `igMatrixStack*` (0x3CC-0x3F8); `_scissoringExt`
  (0x4D0) is not constructed out of line, leave raw. 138 uses in src/: expect register shifts in
  exact functions; fix with `._ptr` reads (ctor2 ruling).
- Then 1027D0, 1169E0, 1C9820 (refcopy1's list), then the 0x1E6D40 group.

## Watch
- A header change plus symbol change re-splits and rebuilds: about 8 minutes here. Script
  `build/ctor4/b.sh` (configure + ninja, greps errors).
