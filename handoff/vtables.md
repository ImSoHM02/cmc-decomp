# Vtables hand-off (vtab9, 2026-11-08)

vtab9 (from main 9e3b004): 453 of 456 vtables match; the 3 left are template vtables
(igImageMipMapList, igCustomStateCollection, igAnimationCombinerList: `igTObjectList<T>` 0x58),
which the brief said to leave. Read `docs/matching-log.md` "## vtab9".

Done: 5 getMetas linked (igGeometryAttr, igVisualContext, igVertexArray, igVertexArray1_1,
igPsx2VisualContext); 0x1D0 is a member (`vfunc1D0__19igPsx2VisualContextFUiUiiiii`);
0x2F4 returns int; `func_00112170` is exact C.

Open, in order:
1. The template vtables: need a ruling on how `igTObjectList<T>` declares slot 0x58 (the original
   names `func_00116590`, `func_002383C0`, and igObjectList's own 0x58 for igCustomState).
2. 1027D0's remaining extern "C" mangled-name calls (`vfunc2B4__19igPsx2VisualContextFi(context,
   ...)` style) and other func_ decls in its decl block: same qualified-call treatment.
3. `handoff/alch1027.md` open targets 2, 4-6 (vtab9 did 1 and 3 only).

Tools: `build/vtab9/vtfix.py diag` (vtable rows to build/vtab9/vtdiag.txt),
`build/vtab9/odiff2.sh UNIT SYMBOL START STOP` (object vs original disassembly).
Avoid: changing a bool return or parameter to int (callers' scheduling moves).
