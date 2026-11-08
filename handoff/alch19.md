# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22, alch45 10, alch58 21, alch61 14, alch65 21, alch69 16, alch73 10, alch77 7, alch82 10, alch85 7, alch88 4, alch100 2, alch105 1, alch108 21, alch111 3, alch114 2, alch115 4, alch118 6, alch122 8, alch124 4, alch127 6, alch129 7, alch132 7, alch134 0, alch137 0, alch140 3, alch142 2, alch146 8, alch149 4 exact and linked (`igImage::vfunc8C`, `igPsx2Image::vfunc8C`, `igPsx2PointSpriteExt::vfunc70`, `func_001BE000`). Read `docs/matching-log.md` "## alch149", "## alch146".

## Open targets, in order
1. Static meta tables left: `func_001ADD20` (8 entries, 4 diff, registers; row), `func_001ADDC0` (needs a name for `D_004726F8`). Same pattern near `0x1ADB10`-`0x1ADE10`.
2. `func_001B8370` (2 diff, delay-slot fill from the join; row).
3. `func_001C8800` (guarded, 7 diffs, frame only): read `vfunc60__18igPsx2VertexStreamFv`'s stack temporaries first.
4. `vfunc8C__19igPsx2VisualContextFv` (224 bytes): a 29-entry `switch` on an `int` argument returning constants (one case returns field 0x5C0). Needs the slot retyped to `int vfunc8C(int)` on igVisualContext and igPsx2VisualContext (config rename + `configure.py --split`; check C callers). Bodies in address order follow case order 0-6, 8, 22, 7, 9-17, 23, 21; 18-20 and 24-28 go to the default (0).
5. igPsx2PointSpriteExt `vfunc78` (2 args: a1, a2 passed to `_context` slot 0x110 with 0x1000) and `vfunc84` (4 args, a1 is a counted igVertexArray stored into `_vertexArray`): both need slot retypes on igPointSpriteExt first; siblings of the exact vfunc70/vfunc74.
6. `func_001A3980` (igImage setter, sibling of `func_001A3A70` with `vfunc78(100)` and a final `vfunc4C(_Meta)`): needs igObject slot 0x4C typed with an `igMetaObject*` argument (big change: check every override).
7. `vfunc60__18igPsx2VertexStreamFv`, `vfunc20__19igPsx2VisualContextFi`, `vfunc54`/`vfuncEC__20igVertexArray2HelperFv`; `vfunc318` (row).
8. By size: `build/alch149/targets.txt` style list (`t/targets.py 600` from worker_tools/alch108, `show.py` with your targets path).

## What worked / avoid
- Slot retype: rename in `config/symbol_addrs.txt`, edit the headers and the INCLUDE_ASM names, then run `configure.py --split` AFTER the source edits (the split only writes asm files the source names; running it before the INCLUDE_ASM rename left the build without the .s file).
- A tail call returning a callee's `int` (`j func`): the function returns `int`; `bool` adds `sltu` and a frame.
- igRef assignment from a virtual call (`_vertexArray = _context->vfuncEC();`) is exact through `igRef::operator=(T*)`.
- Register order of pointer/table locals follows declaration and assignment order (0x1B8460, igClut pair).
- `or` operand order follows locals (0x1B8900 alpha).
- `daddiu v0,zero,1` = a `bool` local set in an if/else chain; `else if (x != 5) return false;` ruling pending.

## Skip
- As before: `vfuncA0__20igExternalImageEntryFv`, `vfuncD4__20igPsx2VertexArray1_1FiPC7igVec2f`, `func_001BD2E0`, `func_001BD8A0`, `func_001B0420`, `func_001A3680`/`func_001A3400`, `vfunc420__15igVisualContextFv`, `vfuncF8`, `vfunc174`, `func_001A2F10`, `vfunc12C`, `func_001C8C30`.
- `instantiateVtable` with `igRef` members (hard-functions twins1 rows); `func_00194E30` (igParticleArray arkRegister returning through a copied temporary, v0 = 0); `func_001A75C0` (flag word built from masks and three `func_001A7590` bytes, no 4-bit masks: not a bitfield).

## Tools
- `tools/lane/try.sh UNIT BLOCKS [--keep]`, then gates, then `tools/unguard_loop.sh UNIT build/LANE/report.json`. Write files with the Write tool and run one plain command per git call.
