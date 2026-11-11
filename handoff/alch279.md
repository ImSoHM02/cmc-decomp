# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Candidates:
`py -3 build/<lane>/cands2.py 400` (copy the .py tools from build/rename17 and set R). cands2
matches hard-functions rows by mangled name, so it still lists functions that have a row: check
the row by class::name. alchemy_18D5C0 has no bare candidates left. The PS2 layer is
alchemy_23DC20..261EF0; igPsx2* classes in 1911B0 are in scope.

Open targets, in order
1. Unblocked by rename17, not yet written: igVisualContext::vfunc410 (int index; 47-case jump
   table of `_Meta` loads, then the custom list at 0x134 from index 47), igVisualContext::vfunc408
   (calls `array->vfunc54(0, 0, 0, NULL)` now typed), igTextureInfo::vfunc5C (1027D0; returns
   `igRef<igTextureAttr>` through a0; see the log for the body shape), igVertexArray2::vfunc54
   and igPsx2VertexArray2::vfunc54 (big; the base is a copy loop per vertex kind).
2. Fresh, by size: 1911B0 igPsx2VisualContext vfunc2B8, vfunc2F4, igVisualContext
   vfunc42C/vfunc424, igVertexArray2Helper vfuncAC (float twin of vfuncB4: try vfuncB4's shape);
   1C9820 func_001D4890, func_001D7600; 1027D0 igGeometryAttr1_5 vfunc80,
   igVisualContextAttrDefaultManager::vfunc58.
3. Rows, one try each: func_001A7C10, igGeometryAttr1_5::vfunc58, func_001B2270,
   igPsx2VertexStream::vfunc58, igGeometryAttr1_5 vfunc8C/vfunc90.
4. VU0 functions (func_001D8250 and similar): low priority.

What worked (rename17)
- Plain C from the asm first: vfunc2AC matched first try once the slot signatures were right.
- A colour element copied byte by byte (`colour[0] = src[0]; ...`) for interleaved lbu/sb;
  a struct copy (array or x,y,z members) loads all bytes first, then stores.
- `int offset = a + b * c; return bytes[offset];` for the target's `base + (a + b*c)`.
- Vtable sizes: trailing zero words up to a 16-byte boundary are padding, not pure slots
  (`build/rename17/vtalign.py`); the carve supplies them when the C vtable is shorter.

Pending
- func_0025B1F0/func_0025B2E0 prototypes are block-local above vfunc2AC; move them to
  ps2layer.h with the next header change.

Avoid
- Shell heredocs combined with other steps, `find | xargs sh`, and `sed -n "$(...)"` are refused
  by the harness; write scripts with the Write tool and run them as separate commands.

Skip: as before (igCapabilityManager::vfunc58; func_00114110; igRef/igStringRef dtor copies;
func_00103A30; igVec*MetaField vfuncDC; vtable ctors/dtors, instantiateVtable;
func_001B0420; igVec `__as__`; func_001DB710/7E0; func_001ADB90..ADDC0; igPsx2ImageConvert
0x64/0x68; igPsx2VisualContext vfunc100).
Rows: hard-functions.md `func_001A7C10`, `func_001B2270`, `igGeometryAttr1_5::vfunc58`; log "## rename17".
