# rename34 hand-off

Base f7200a8a. Slot batch applied in one split (plus one follow-up split for slot 0x58), full build byte-identical.

Applied (symbol_addrs, headers with `/* hand: rename34 */`, INCLUDE_ASM names):
- igAttrDefaultManager 0x54 and 0x58 `int unitID` (base, igGeneric..., igVisualContext... overrides). 0x54 alone as `int` narrowed a3 before the `short` 0x58 call (+16 bytes); 0x58 must be `int` as well.
- `igImageConvertFunc` fourth parameter `igClut* clut` (header only).
- igIGBFile 0x6C `int vfunc6C(const char* fileName)` (returns `_count`, or -1 from func_0014BC00).
- igProgramFile/igElfFile 0x68 `igResult vfunc68(igSymbolTable* table, int flag)`.
- igVertexArrayHelper 0x90 `void vfunc90(igGeometryAttr* attr)`.

Exact and bare: `func_002006C0` (alchemy_1DDC30, 880 bytes; rename33's draft unchanged).

Open targets, in order (all bodies, none tried yet):
1. igImage `vfunc5C` (alchemy_1911B0, about 1200 bytes; converters now callable as `convert(dst, src, count, 0)`).
2. igElfFile `vfunc68` (alchemy_1169E0, 0x17FF60, 177 lines of asm; table in s3, flag in s2).
3. igIGBFile `vfunc6C` (alchemy_1169E0, 0x14BD70, 1520 bytes; sprintf(D_00470960, D_00429F00, fileName) first, then a chain of reads each `== D_0042B278` -> `return func_0014BC00(this)`).
4. igVertexArrayHelper `vfunc90` (0x234B40, 912 bytes) and `vfunc84` (INCLUDE_ASM name `func_00231CC0` is right: the splitter keeps `func_<addr>` file names for labels with `<`/`>`).
5. igVertexArrayHelper slot 0x68 rename: a3 is a data list (0x08 count, 0x10 data, elements to the attr's slot 0x9C); int vs unsigned not shown yet.

Rows: docs/hard-functions-done.md `func_002006C0`. Log: docs/matching-log.md `## rename34`.
Scripts: build/rename34/ (rename34.py, r58.py, docs34.py; f6c0.txt).
