# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Candidates:
`py -3 build/<lane>/cands2.py 200`, copying the .py tools from build/rename24 (set R in apply.py,
dumpasm.py, guard.py, rowcheck.py). `rowcheck.py LIST LO HI` filters the cands2 output to these
units and marks rows by demangled name (ROW/DONE). PS2 layer 23DC20..261EF0 is out.

rename24 (log "## rename24") applied the batch: igImage/igPsx2Image 0xA8 `int (igFile* file)`,
igVertexArray2Helper 0xB0 `void (int component, int index, unsigned char value)`,
igVisualContext/igPsx2VisualContext 0x128 `int (IG_GFX_LIGHT_TYPE type)` and 0x15C
`void (int lightId, const igVec3f& direction)`, `D_00471B20/30/40/50` to
`igPsx2VertexArray1_1_k_*` (symbol_addrs.txt, type:s32).
Bodies exact: igImage + igPsx2Image::vfuncA8, igPsx2VisualContext::vfunc128, igLightAttr::vfunc58.

Open targets, in order
1. Rows (rename24): igVertexArray2Helper::vfuncB0 (80 diffs, colour-array addresses), igPsx2VisualContext::vfunc15C (137 diffs; `build/rename24/light70.py` retypes light record 0x70 to igVec3f first). One try each.
2. Fresh func_ candidates (no rows): func_001C3C50, func_001C2CC0 (func_001B9200's twin over the list at 0x144: isUsed loop +
   slot 0x200), func_001CC450 (morph loop; 5th/6th args unknown classes), then the 1C9820 morph
   loops (func_001C9A30, C9C90, C9FA0, CA240, CA510 ...).
3. igVisualContext::vfunc41C (398 lines): `_customStates->setObject(i, obj)` after `find(NULL)`
   on both lists, as vfunc424 does. Untried.

What worked
- igLightAttr::vfunc58 calls the context's slots directly: `((igPsx2VisualContext*)context)->
  igPsx2VisualContext::vfuncNNN(...)`, as the other attrs in alchemy_1027D0.
- Switches: write the cases last-first of the target's compare chain (MWCC compares in reverse).
- igPsx2Image::vfuncA8 ends with `igObjectRef::release(file)` (inline refcount drop).

Avoid
- Shell heredocs or several steps in one command (refused): write scripts with Write.

Skip: as before (igCapabilityManager::vfunc58; func_00114110; igRef/igStringRef dtor copies;
func_00103A30; igVec*MetaField vfuncDC; vtable ctors/dtors, instantiateVtable; func_001B0420;
igVec `__as__`; func_001DB710/7E0; func_001ADB90..ADDC0; igPsx2ImageConvert 0x64/0x68;
igPsx2VisualContext vfunc100; func_001D8250, func_001DC0A0 (VU0 in C);
igVertexArray2Helper::vfuncAC; func_001C7DE0).
