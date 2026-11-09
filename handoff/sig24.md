# Hand-off: sig24 (one declaration per function)

Merge sig24's last commit. Read `docs/matching-log.md` "## sig24".

## Done
- `include/alchemy/igPsx2VisualContext.h` now holds the one `extern "C" {}` block for igPsx2VisualContext's
  free functions that alchemy_1027D0 calls: `func_001BC9C0`, `func_001BCAC0`, `func_001BD000`, `func_001BD340`,
  `func_001BD3B0`, `func_001BE2B0`, `func_001C4F20`. All take `igVisualContext*` except `func_001BC9C0`.
  Bodies (`func_001BD340`, `func_001BE2B0`, `func_001C4F20`) start with
  `igPsx2VisualContext* context = (igPsx2VisualContext*)visualContext;` and are unchanged below.
- `func_001BC9C0` keeps `igPsx2VisualContext*`: a cast in its body moved context from s2 to s1 (whole-body local)
  or made the compiler keep `&_texgenMat` instead of the context (cast at each use, 0x100 -> 0xF0 bytes). Its one
  caller (`igTexGenMatrixAttr::vfunc58`) casts. Needs a ruling (caller-side cast).
- `D_004FE090` is `igVec4f` in the new `include/game/orient.h` (both game_312140 and game_36DCC0 include it;
  game_36DCC0's `func_001DD370` source parameter is now `const igVec4f*`).
- `igTraversalFunction` typedef moved to `include/alchemy/igTraversalFunctionList.h` (hand lines).

## Open, in order
1. More functions declared with different types in two alchemy units (`python build/sig24/decls.py . alchemy`;
   output in `build/sig24/decls_alch.txt` if still there): `func_0013B8E0` (igDirectory/igInfo against
   igObject), `func_00160BA0`/`func_00160BE0`/`func_00160D80` (igObject* owner against void*; 1911B0 uses `int`
   size/align for BE0), `func_00161BB0` (igObjectList against igDataList), `func_00163120` (igMetaField* against
   const char* value), `func_001D5D70` (reference against pointer), `func_0015E090` (function-pointer types),
   and the 1911B0/23DC20/246400/25BE10 driver calls (`func_0023F1C0` has 7 against 4 parameters; check the body).
   Run the script without the `alchemy` filter for alchemy-against-game splits (many; game units use Unk types).
2. `func_00312240` is declared three ways (game_312140 asm, game_32B1C0 `UnkVec4 (UnkVec4*)`, game_36DCC0
   `void (UnkVec3*, UnkVec3*)`): it belongs in `game/orient.h` once its body is read. `D_004FE090` has 0x20 bytes
   of bss; only x, y, z are read, so the second 16 bytes may be another object.
3. `vfunc190__17igArenaMemoryPoolFv`: unchanged (sig23 item 2; class of `D_00470B60` still unknown).
4. sig23 items 3-4 unchanged.

## Avoid
- Edits during `tools/lane/setup.sh`: its first build uses the working tree, and a failed first build leaves no
  `report_start.json` (sig24 copied the main checkout's `build/report.json` as the baseline).
