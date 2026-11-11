# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Candidates:
`py -3 build/<lane>/cands2.py 400` (copy the .py tools from build/alch285 or
worker_tools/rename16 and set R). cands2 matches hard-functions rows by mangled name, so it
still lists functions that have a row: check the row by class::name. alchemy_18D5C0 has no
bare candidates left. The PS2 layer is alchemy_23DC20..261EF0; igPsx2* classes in 1911B0 are
in scope.

Open targets, in order
1. Fresh, by size: 1911B0 igPsx2VisualContext vfunc2B8, vfunc2F4, igVisualContext vfunc42C/vfunc424,
   igVertexArray2Helper vfuncAC; 1C9820 func_001D4890, func_001D7600; 1027D0 vfunc80 of
   igGeometryAttr1_5, igVisualContextAttrDefaultManager::vfunc58.
2. Blocked on a symbol rename (signature differs from the mangled name; batch them):
   igVertexArray2Helper::vfuncB4 (int, int), igTextureInfo::vfunc5C (sret + two pointers),
   igVertexArray2::vfunc54 (4 args; unblocks igVisualContext::vfunc408), igVisualContext::
   vfunc410 (int index; a 47-case meta-field switch). Log "## alch285".
3. Rows, one try each: func_001A7C10 (26, a `_vdata` reference per free block),
   igGeometryAttr1_5::vfunc58 (65), func_001B2270 (66),
   igPsx2VertexStream::vfunc58, igGeometryAttr1_5 vfunc8C/vfunc90.
4. VU0 functions (func_001D8250 and similar): only with the owner's 2026-11-11 VU0 asm
   exception, low priority.

What worked (alch285)
- A record's implicit assignment `*dst = *src` gives the out-of-line `__as__7igVecNf` calls.
- Twin first: func_001AC0D0 gave func_001ABF80 on the first try (one `||` chain).
- A count re-read before the second loop (`count = list->_count;`) for a loop bound kept in
  a register; an inline isUsed copied onto a local record for the same header shape.
- Calls through igPsx2VisualContext from attributes: `ctx->igPsx2VisualContext::vfuncXX()`.

Avoid
- Shell heredocs combined with other steps are refused by the harness; write scripts with
  the Write tool and run them as separate commands.

Skip: as before (igCapabilityManager::vfunc58; func_00114110; igRef/igStringRef dtor copies;
func_00103A30; igVec*MetaField vfuncDC; vtable ctors/dtors, instantiateVtable;
func_001B0420; igVec `__as__`; func_001DB710/7E0; func_001ADB90..ADDC0; igPsx2ImageConvert
0x64/0x68; igPsx2VisualContext vfunc2AC and vfunc100).
Rows: hard-functions.md `func_001A7C10`, `func_001B2270`, `igGeometryAttr1_5::vfunc58`; log "## alch285".
