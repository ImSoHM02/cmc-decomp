# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Candidates:
`py -3 build/<lane>/cands2.py 80`, copying the .py tools from build/alch291 (set R in apply.py,
dumpasm.py, guard.py). The PS2 layer is 23DC20..261EF0; igPsx2* classes in 1911B0 are in scope.
cands2 only skips mangled names found in hard-functions.md: grep the demangled
`Class::vfuncNN` in the rows before you start on a "fresh" candidate.

Done by alch291 (log "## alch291"): igPsx2VertexArray2::vfunc54 and igVisualContext::vfunc424
exact; igObjectList::setObject (counted set, ruling rename21) is in the header now;
func_001A8A10 takes `igRef<igVertexDataList>` by value. Guarded (rows updated):
igGeometryAttr1_5 vfuncA0/8C/90, igPsx2VisualContext::vfunc2B8.

Open targets, in order
1. igVisualContext::vfunc41C (398 lines; asm in asm/nonmatchings/alchemy/alchemy_1911B0/
   vfunc41C__15igVisualContextFPP8igObjectUiPCc.s): use `_customStates->setObject(i, obj)`
   after `find(NULL)` for both lists, as 424 does.
2. igPsx2VertexStream 0x60 (func_001C7DE0.s, 440 lines): a lane of its own.
3. Rows, one try each: igGeometryAttr1_5::vfuncA0 (inline vertex-count helper),
   vfunc8C/90 (format class with inline getter/setter), vfunc80, igVisualContext::vfunc408,
   func_001D7600, func_001A7C10, igGeometryAttr1_5 vfunc58, func_001B2270,
   igPsx2VertexStream::vfunc58, igVisualContextAttrDefaultManager::vfunc58.

What worked
- A field set from a creating call: a named take-over local, then `_field = local;` (a
  temporary re-reads itself in its release).
- An igRef copy the caller makes and releases around a call: the callee takes the igRef by value.
- A bool slot result `andi`-ed in the call's delay slot: store it in an `int` local.
- `bne s5,v1` vs `bne v1,s5`: swap the compare's operands.
- Gates run in about a minute here even after a header change.

Avoid
- Shell heredocs or several steps in one command (refused): write scripts with Write.
- Bitfields for the vertex format (worse: byte tests, FPR copies).

Skip: as before (igCapabilityManager::vfunc58; func_00114110; igRef/igStringRef dtor copies;
func_00103A30; igVec*MetaField vfuncDC; vtable ctors/dtors, instantiateVtable; func_001B0420;
igVec `__as__`; func_001DB710/7E0; func_001ADB90..ADDC0; igPsx2ImageConvert 0x64/0x68;
igPsx2VisualContext vfunc100; func_001D8250 (VU0); igVertexArray2Helper::vfuncAC).
