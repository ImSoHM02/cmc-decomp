# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Candidates:
`py -3 build/<lane>/cands2.py 80` (copy the .py tools from build/rename21, set R in apply.py,
dumpasm.py, guard.py). The PS2 layer is 23DC20..261EF0; igPsx2* classes in 1911B0 are in scope.

Done by rename21 (log "## rename21"): vertex stream 0x60 renamed (template name in config, INCLUDE_ASM
`func_001C7DE0`); igVisualContext 0x41C/0x430 typed; vfunc42C and vfunc430 exact (loop inside
`if (list->_count > 0)`, pending a ruling).

Open targets, in order
1. Rulings first: (a) the `if (count > 0) { for ... }` guard of 42C/430; (b) igVertexArray 0x54's
   third argument: flags in the 1_1 family (igPsx2VertexArray1_1::vfunc58 stores it as
   `_usageFlags`), igPrimLengthArray* in the igVertexArray2 family. Blocks igPsx2VertexArray2::vfunc54.
2. Header batch: a counted igObjectList set inline, "if (obj) addRef(obj); old = data[i];
   if (old) release(old); igTDataList::set(i, obj);", used twice in igVisualContext::vfunc41C
   (after `find(NULL)`, both lists) and by vfunc424 (obj NULL). Then write 41C (398 lines; asm in
   asm/nonmatchings/alchemy/alchemy_1911B0/vfunc41C__15igVisualContextFPP8igObjectUiPCc.s) and 424.
3. igPsx2VertexStream 0x60 (func_001C7DE0.s, 440 lines): first draft.
4. Rows: igPsx2VisualContext::vfunc2B8 (2 diffs, build/rename21/w2.txt), igGeometryAttr1_5::vfunc80
   (61: the target re-reads each component before every compare), igVisualContextAttrDefaultManager
   ::vfunc58 (54, b3b), igVertexArray2Helper::vfuncAC (4; 7 forms tried, park it).
5. Rows from before, one try each: igVisualContext::vfunc408, func_001D7600, func_001A7C10,
   igGeometryAttr1_5 vfunc58, func_001B2270, igPsx2VertexStream::vfunc58.

What worked
- One batch script (build/rename21/rename21.py), one split, ninja -j1: about 5 minutes here.
- Several functions per try.sh run (combine.py joins block files); `-v` then `grep -n "^!!"`.
- A loop the target guards with `blez` before its `b` to the condition: the `if (count > 0)` guard.

Avoid
- Shell heredocs combined with other steps; sed for multi-line block edits (write the block file).

Skip: as before (igCapabilityManager::vfunc58; func_00114110; igRef/igStringRef dtor copies;
func_00103A30; igVec*MetaField vfuncDC; vtable ctors/dtors, instantiateVtable; func_001B0420;
igVec `__as__`; func_001DB710/7E0; func_001ADB90..ADDC0; igPsx2ImageConvert 0x64/0x68;
igPsx2VisualContext vfunc100; func_001D8250 (VU0)).
