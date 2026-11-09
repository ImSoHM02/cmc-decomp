# ctor8 hand-off (2026-11-09)

Read: `docs/matching-log.md` "## ctor8"; `handoff/ctor7.md` for the recipe.

## Done (each byte-identical on its first full build)
- 0x100270 named `__construct_array` (symbol_addrs, runtime.c, the four game units that called
  `func_00100270`). `func_003229E0`'s gate entry refingerprinted (`build/ctor8/oldname_fp.py`
  gives the old fingerprint with the old callee name).
- igTextureCubeAttr (1027D0): `_cubeImage` as `igRef<igImage>[6]` (`/* hand: ctor8 */`), ivt in C,
  0x105200/0x105280/0x105300 linked from C; 0x105300 `__dt__13igTextureAttrFv`, 0x1054E0
  `__ct__15igRef<7igImage>Fv` named; 0x105460/0x1054E0 keep their INCLUDE_ASM stubs.
- igDirectory (1169E0): ivt in C (it inlines its own ctor/dtor; no copies after it).
- 1911B0: igPsx2UserUCodeExt (0x19BB30 `__dt__14igUserUCodeExtFv`, 0x19BC30/0x19BCB0 from C),
  igPointSpriteExt (0x194770 `__dt__12igContextExtFv`), igCustomStateCollection, igPsx2ScissorExt,
  igPsx2MultiTextureExt, igPsx2DisableExt, igPsx2DecalExt, igPsx2BlendEquationExt,
  igPsx2PointSpriteExt (0x19C350 `__dt__16igPointSpriteExtFv`).

## Left
1. igVertexArray2 (1911B0, 0x192800): not converted. Its `_internalBuffer` (igRef<igObject>) dtor
   call goes to 0x109260, named `__dt__20igRef<11igLightAttr>Fv`; igDataPump (238790) does the
   same. Matching-log line ~1797 (0x109260 test): renaming it `__dt__16igRef<8igObject>Fv` makes
   1027D0 keep an igRef<igObject> copy at 0x102A70 (after igVisualContextAttrDefaultManager::
   arkRegister). Retyping `_internalBuffer` as igRef<igLightAttr> is not natural. Open: what that
   arkRegister's `igObjectRef` local really was in the original.
2. igPsx2VertexArray1_1 (1911B0): calls func_0019B390 (INCLUDE_ASM right after it, probably the
   base class's dtor copy): check its body, name it, drop it, convert.
3. Other asm ivts in 1169E0 / 1027D0 / 1C9820: `build/ctor8/jals.py UNIT CLASS...` lists each
   ivt's calls and the line after it; classes with only inlined calls convert directly
   (`ivt_src.py CLASS UNIT [DROPS]`), copies after them get names via `syms.py SPEC`.

## Scripts (build/ctor8/)
`fb.sh` full build, `ivt_src.py`, `syms.py`, `jals.py`, `batch.sh`, `ca_rename.py`, `tc_ivt.py`,
`oldname_fp.py`, `known_fix.py`.
