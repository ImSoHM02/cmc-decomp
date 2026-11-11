# rename33 hand-off

Base fd3fb29a. Slot batch applied in one split, full build byte-identical.

Applied (symbol_addrs, headers with `/* hand: rename33 */`, INCLUDE_ASM names):
- `vfunc400__19igPsx2VisualContextFi` `float (int which)`; igVisualContext.h pure decl; `D_00471F30` `unsigned int[]`.
- `vfuncE4/E8__20igVertexArray2HelperFiPfi` `void (int kind, float* result, int index)`.
- `vfunc5C__7igImageFiiP7igImage` `void (int width, int height, igImage* source)`.
- igAttr 0x74 `int vfunc74(igCapabilityManager*)` on igAttr and 9 overrides (all `manager->vfunc54(cap)`), alchemy_1027D0.c includes igCapabilityManager.h.
- `igQuaternionf` default + member-wise copy constructors (igTypes.h); igTransformSequence1_5 `vfunc8C` uses `igQuaternionf value = q;` (exact).
- `func_002006C0` takes `igMetaObject* meta` (decl after it and the caller's cast in alchemy_1DDC30).

Exact and bare: igPsx2VisualContext `vfunc400` (2744 bytes).

Open targets, in order:
1. `func_002006C0` (guarded, rows): needs igAttrDefaultManager slot 0x54's second parameter `short unitID` -> `int` (rename batch; `vfunc54__20igAttrDefaultManagerFP12igMetaObjects` and overrides; check every caller of slot 0x54 first). The rest of the body already lines up.
2. igImage `vfunc5C` body (not tried; analysis in docs/game-engine.md rename33 line and matching-log rename33). It calls the igImageConvert slot 0x54 converters with four arguments `(dst, src, count, 0)`; `igImageConvertFunc` (igImageConvert.h) is declared with three, so the typedef needs a fourth parameter first (check igImage `vfunc80`'s callers stay exact).
3. igVertexArray2Helper `vfuncE4`/`vfuncE8` (guarded, 31 diff each): only the chain arms' float registers differ.

Avoid: a named float temp in the chain arms (no change); the clamp ternary in func_002006C0 (temp register; the `if` form matches).

Rows: docs/hard-functions.md `vfuncE4__20igVertexArray2HelperFiPfi`, `func_002006C0`. Log: docs/matching-log.md `## rename33`.
Scripts: build/rename33/ (rename33.py, chk74.py, fix3.py, docs33.py; blocks e4b.txt, e8b.txt, f6c0.txt, v400.txt).
