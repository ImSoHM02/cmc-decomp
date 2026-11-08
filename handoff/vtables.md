# Vtables hand-off (vtab8, 2026-11-08)

vtab8 (from main 4e8d0c6) did items 1-3 of its brief as renames only; see its commit for the
GATES line. Done:
- igGeometryAttr 0x9C is `virtual getPrimLength(int)` (declared between vfunc98 and vfuncA0;
  declaration order is slot order), igGeometryAttr1_5's override 0x116150 is
  `getPrimLength__17igGeometryAttr1_5Fi`.
- `igVisualContext::vfunc2F0` (0x113560) and `igVertexArray::vfunc60` (0x1132C0) moved from the
  Psx2 subclasses (unit, config, subclass declarations dropped).
- 36 of igPsx2VisualContext's 37 `func_` slots are members now: 1027D0 calls them as
  `((igPsx2VisualContext*)context)->igPsx2VisualContext::vfuncNN(...)`, the extern "C" decls
  went, config lines were appended (end of `config/symbol_addrs.txt`), INCLUDE_ASM names in
  1911B0 are the mangled names. Signatures came from 1027D0's extern decls; where the header
  already had one it was kept, except bool: 0x120/0x1C8/0x254/0x340/0x358 had `int` in the
  headers and that changed 5 callers' scheduling, so they are `bool` now (game callers pass
  constants). vfunc320 keeps `(int, igMatrix44f*)` and 1027D0 passes `&_m`.
- igVisualContext's own 0x23C (empty C body, 1911B0) and 0x308 (INCLUDE_ASM) took the new
  signatures too (config renamed).
- Left: 0x1D0 `func_001C30F0` (extern "C" C body in 1911B0, not called from 1027D0).

Open, in order:
1. Gates after the commit: build byte-identical, 0 WARN/HIT, 0 worse, 6893 -> 6893. On a
   signature change that breaks identity, `python build/vtab8/where.py` (names the
   functions with differing bytes from config addresses) and fix the signature type at fault.
2. `tools/unguard_loop.sh` on 1027D0 and 1911B0 (igGeometryAttr, igVisualContext,
   igVertexArray, igVertexArray1_1 getMetas should unguard). Not run by vtab8.
3. `func_00112170` (igGeometrySetAttr render-list builder): C draft not written; the asm calls
   0x2F4/0x2FC/0x300/0x2F8 by jal (qualified calls), `func_00160B00(*it, igGeometryAttr::_Meta)`
   per list item, `setVc` (0x78), then on `_renderListState == 2` calls `_vertexArray->vfunc2C()`
   of each item; else `vfunc2F8(handle)` and state = 0.
4. Same treatment for the mangled extern "C" calls left in 1027D0's decl block
   (`vfunc2B4__19igPsx2VisualContextFi(context, ...)` etc.) and the other func_ decls there.

Scripts: `build/vtab8/slots.py [--apply] [func_...]` (the slot conversion), `where.py`.
