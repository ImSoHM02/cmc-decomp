# ctor5 hand-off (2026-11-09)

Read: `docs/matching-log.md` "## ctor5"; `handoff/ctor4.md` for the 1911B0 map.

## igPsx2VisualContext (alchemy_1911B0, ivt 0x1992D0; the symbol starts at 0x1992D0, not 0x1992E0)
- Header `igPsx2VisualContext.h` (`/* hand: ctor5 */`): `_pTexLoadedList` `igRef<igIntList>`, the 12
  matrix stacks `igRef<igMatrixStack>`, `_pVertexArray` `igRef<igPsx2VertexArray1_1>` (vfuncE4 now
  casts its `igVertexArray*` argument), `_videoMode` an `igPsx2VideoMode` with an inline constructor
  (the old `func_00199980` body; copy named `__ct__15igPsx2VideoModeFv`, name guessed).
- Base `igVisualContext.h`: its 11 raw reference members (0x18-0x38, 0x130, 0x134) are `igRef<T>`:
  the original base destructor copy 0x1994C0 (`__dt__15igVisualContextFv`, 0x3C0 bytes) releases
  them inline. twins1's user-declared `igVisualContext()` stays: with it the derived ivt still calls
  every member constructor out of line, and the base constructor 0x199A20 stays INCLUDE_ASM.
- `__destroy_arr` (0x100200) renamed from `func_00100200` in `src/cw/runtime.c` and 4 game files:
  MWCC's array destructor call uses that name. `__dt__23igRef<14igVertexArray2>Fv` named at
  0x10A4D0 (template name, so `func_0010A4D0` keeps working through cc.py's stub alias).
- `alchemy_1911B0.c` includes `igContextExtInfoList.h` and `igContextExtList.h` (igContext's igRef
  members need complete types once its destructor is instantiated).

## Next
- FIRST: gates are not clean. `vfunc318__19igPsx2VisualContextFi` fell 99.69% -> 97.84%: give it
  the `._ptr` stack reads `vfunc320` got (`build/ctor5/ptr.py`, change the function name). The WARN
  on game_31DE60 `func_00321470` and the 0.03% drop of game_317E20 `func_00317FB0` come from the
  `__destroy_arr` rename (gate_known.txt:199 fingerprint): orchestrator to re-key or rule.
- 0x199A20 base constructor: try dropping twins1's declaration later (the implicit one must call
  `func_001D9A20` for the two matrices at 0x6C/0xAC, so probably not).
- Other ivts in 1911B0 still asm: `igVertexArray2` (1229), `igPointSpriteExt`, `igCustomStateCollection`,
  `igPsx2UserUCodeExt` (copies 0x19BB30-0x19BCB0).

## Scripts (build/ctor5/)
`b.sh` (configure + ninja), `cmp.sh START STOP`, `syms.py SPEC`, `hed.py`, `hed2.py`, `sed.py`, `ren.py`.
