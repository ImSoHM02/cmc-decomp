# Vtables hand-off (vtab10, 2026-11-08)

vtab10 (from main 8855459): 456 of 456 vtables match (`build/vtab10/vtfix.py diag`). Read
`docs/matching-log.md` "## vtab10".

Done: 0x116590 / 0x2383C0 named as `igTObjectList<igImage>` / `<igAnimationCombiner>`::vfunc58
(symbol_addrs only; the bodies are the template's one-load `return T::_Meta`).
igCustomStateCollection now derives from `igTObjectList<igCustomState>` (base vtable 0x466FC0;
hand edit, `tools/alchemy_meta.py` misses that instance; teach it if the header is regenerated).
1027D0: nine mangled-name igPsx2VisualContext calls are qualified member calls.

Open, in order:
1. 0x360 (`vfunc360__19igPsx2VisualContextF21IG_GFX_ALPHA_FUNCTION`) stays an extern "C" call in
   1027D0: with the enum parameter the field load moves after `move a0`. The enum parameter is
   an invented signature; next try: the slot takes `unsigned int` (or `int`) in igVisualContext
   and igPsx2VisualContext (rename the symbol, `configure.py --split`, check every caller).
2. Six non-virtual igPsx2VisualContext functions still called as `func_` with the context first
   (0x1BD000, 0x1BD340, 0x1BD3B0, 0x1BC9C0, 0x1BE2B0, 0x1C4F20): propose member names.
3. `tools/unguard_loop.sh` on 1027D0, 1911B0, 1DDC30 with a fresh report (not run by vtab10).

Tools: `build/vtab10/vtfix.py diag`; vtab9's `odiff2.sh UNIT SYMBOL START STOP`.
Locate a byte break fast: `cmp -l build/SLUS_209.40 orig/SLUS_209.40`, vaddr = offset-1 + 0xFFF80.
Avoid: changing a bool return or parameter to int; enum parameters on qualified calls.
