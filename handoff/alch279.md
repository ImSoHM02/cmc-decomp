# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Candidates:
`py -3 build/<lane>/cands2.py 80` (copy the .py tools from build/alch287 and set R in apply.py,
dumpasm.py, guard.py). cands2 matches rows by mangled name: check rows by class::name too.
The PS2 layer is alchemy_23DC20..261EF0; igPsx2* classes in 1911B0 are in scope.

Open targets, in order
1. Blocked on a rename batch (mangled `Fv`, the code reads arguments; see log "## alch287"):
   igVertexArray2Helper::vfuncAC (float twin of vfuncB4), igPsx2VisualContext::vfunc2B8
   (colour of 4 floats packed into 0x380), igVisualContext vfunc424/vfunc42C (igResult through
   a0), igGeometryAttr1_5::vfunc80 (a1/a2 read), igVertexStream/igPsx2VertexStream::vfunc60
   `bool (igRef<igVertexDataList>, int count, int access, igVisualContext*)`, which blocks
   igPsx2VertexArray2::vfunc54 (written out in the log shape: stream made once, vertex data list
   via func_001A8A10, `_primitive = flags`, `context->vfunc408(this, 0)`, then vfunc60).
2. Fresh: igVisualContextAttrDefaultManager::vfunc58 (1027D0), igVertexArray2::vfunc54 (big),
   then cands2 smallest first. Check each candidate's asm for a1/a2 use before writing: most
   remaining `Fv` placeholders take arguments.
3. Rows, one try each: igVisualContext::vfunc408 (3 diffs), func_001D7600, func_001A7C10,
   igGeometryAttr1_5::vfunc58, func_001B2270, igPsx2VertexStream::vfunc58, igGeometryAttr1_5
   vfunc8C/vfunc90.

What worked (alch287)
- A switch's `index - 47` folded into the load offset: write `index -= 47;` first.
- Volume functions in 1C9820 take `(igVolume*, igRay*)` / `(igVolume*, igVolume*)` as their
  function-table typedefs (lines ~102-106) and cast inside; concrete parameter types swap s0/s1.
- Allocation tested in v0 then zeroed (`beqz v0; move s1,v0; sw zero..(v0)`): a member
  `operator new(size_t, igMemoryPool*)` over func_0014F440 plus a zeroing constructor
  (Ps2DListEntry in 1911B0); an explicit `if (p)` after the call tests s1 instead.
- igRef returned by value (igTextureInfo::vfunc5C) matched first try in the plain form.

Pending
- func_0025B1F0/func_0025B2E0 prototypes still block-local above vfunc2AC (ps2layer.h later).

Avoid
- Shell heredocs combined with other steps, `find | xargs sh`, `sed -n "$(...)"`.

Skip: as before (igCapabilityManager::vfunc58; func_00114110; igRef/igStringRef dtor copies;
func_00103A30; igVec*MetaField vfuncDC; vtable ctors/dtors, instantiateVtable; func_001B0420;
igVec `__as__`; func_001DB710/7E0; func_001ADB90..ADDC0; igPsx2ImageConvert 0x64/0x68;
igPsx2VisualContext vfunc100; func_001D8250 (VU0)).
Rows: hard-functions.md `igVisualContext::vfunc408`, `func_001D7600`; log "## alch287".
