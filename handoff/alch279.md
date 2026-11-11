# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Candidates:
`py -3 build/<lane>/cands2.py 80` (copy the .py tools from build/rename19, set R in apply.py,
dumpasm.py, guard.py). The PS2 layer is 23DC20..261EF0; igPsx2* classes in 1911B0 are in scope.

Open targets, in order (rename19 renamed them; blocks in build/rename19, log "## rename19")
1. igPsx2VisualContext::vfunc2B8 (1 diff, b1v2.txt) and igVertexArray2Helper::vfuncAC
   (4 diffs): rows in hard-functions.md with the next tries.
2. First drafts to study: igVisualContext::vfunc42C `int (const char* name)` (b2, 86),
   igVisualContextAttrDefaultManager::vfunc58 (b3, 54), igGeometryAttr1_5::vfunc80
   `(igVec3f* min, igVec3f* max)` (b4, 56; an igVertexArrayLock with _first = _offset; the
   1e20 bounds are D_0046E6F4/F8 in data_46E620).
3. igVisualContext::vfunc424 `igResult (int index)`: each removal is `if (obj) release(obj);`
   then igTDataList::set's checked NULL store, with a redundant second null test: an
   igObjectList inline (release + set(i, NULL)) for the next header batch.
4. Vertex stream 0x60 is still `Fv`: splat turns a function name holding `<>`
   (`F25igRef<16igVertexDataList>...`) into func_ADDR. Needs a tools fix or a ruling. The third
   argument is `igPrimLengthArray*` (`_numStrips` is the count when `_primitive & 0x2000`), so
   igVertexArray's 0x54 `int access` is that pointer too. Blocks igPsx2VertexArray2::vfunc54.
5. Rows, one try each: igVisualContext::vfunc408 (func_001B01B0 already returns
   igRef<igObject>; one cast needs igVertexArray2::_internalBuffer retyped), func_001D7600,
   func_001A7C10, igGeometryAttr1_5 vfunc58, func_001B2270, igPsx2VertexStream::vfunc58.
6. Later rename batch: igVisualContext 0x430 `int (const char* name)` (0x42C's twin over
   `_customFields`), 0x41C (reads a1), igVertexArray family 0x54's third argument.

What worked
- One batch script (build/rename19/rename19.py) and one split; a dropped piece needs a second
  split (about 4 minutes with -j1 here, 2 minutes of it compiling).
- try.sh runs in about 20 s per unit; `-v` writes build/try/UNIT.chk, `grep "^!!"` the diffs.

Avoid
- Function symbols with `<>`; shell heredocs combined with other steps.

Skip: as before (igCapabilityManager::vfunc58; func_00114110; igRef/igStringRef dtor copies;
func_00103A30; igVec*MetaField vfuncDC; vtable ctors/dtors, instantiateVtable; func_001B0420;
igVec `__as__`; func_001DB710/7E0; func_001ADB90..ADDC0; igPsx2ImageConvert 0x64/0x68;
igPsx2VisualContext vfunc100; func_001D8250 (VU0)).
