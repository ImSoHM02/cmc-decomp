# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Candidates:
`py -3 build/<lane>/cands2.py 400 > cands.txt`, then `rowcheck.py cands.txt 0 400` (decimal size
bounds) drops rows and other units. Copy the .py tools from build/alch299 (set R in apply.py,
dumpasm.py, guard.py, rowcheck.py, scan.py, genreg.py). PS2 layer 23DC20..261EF0 is out.

alch299 (log "## alch299"): func_001D3FB0/5D90/6C10 (volume function tables) and
igPsx2VisualContext::createRenderDestination exact. Gates: build OK, 4/4, 8571 -> 8575.
Open targets, in order
1. func_001C9820, func_001C9A30 (row): rotated loop and inlined helpers; make the getters and
   weighted adds inline functions above 0x1C9820 in one block, then gates. Not tried by alch299.
2. igPsx2VisualContext::vfunc354 (~100 words, a flat list of calls after igVisualContext::vfunc354;
   needs prototypes for func_001C5090, 1BABC0, 1BDB80, 1B5990, 1BE000, 1BDFA0, 1BE0D0, 1BE130,
   1BE160, 1BE280 (a long), 1BD440, 1B2B80; the matrix is `igMatrix44f m;` plus func_001D9A20(&m)).
3. func_001DACB0 (row, guarded): only the side vector's normalization is left; twin
   func_001DAFD0 untried, take it with the same block once 0x1DACB0 matches.
4. igPsx2VisualContext::vfunc2F8 (row, bare): one `andi 0xFF` after the isUsed join.
5. igVisualContext::vfunc68, igTextureAttr::vfunc58, then the cands list (sizes 132-200 bytes:
   func_001B2DE0, 1B6630, 1B8FF0/1C2AB0 (same start), 1C7050, 1C54C0, 1D8EC0).
6. igVertexArray2Helper::vfuncB0, igPsx2VisualContext::vfunc15C, igVisualContext::vfunc41C.

What worked
- A generator from the asm for a family (genreg.py: setter, meta loads, registerClass markers).
- The class-registration check is written in place (no inline getClassMeta exists; the out-of-line
  call is shorter than the target).
- Pool code: copy func_001B3BE0 / func_001B3A40 (CLUT list) for any of the 0x364/0x3C0 pools.

Avoid
- A guarded body whose constants differ (a missing `andi 0xFF`) draws an equiv_check WARN: leave it
  bare with the block kept in the row instead.
- Shell heredocs or several steps in one command; never `py -3 -`.

Renames for a later batch: igPsx2VisualContext::vfunc2A0 is `Fv` but takes eight parameters.
Skip: as before (igCapabilityManager::vfunc58; func_00114110; igRef/igStringRef dtor copies
incl. func_00116670/166F0/16770/16960; func_00103A30; igVec*MetaField vfuncDC; vtable
ctors/dtors, instantiateVtable; func_001B0420; igVec `__as__`; func_001DB710/7E0;
func_001ADB90..ADDC0; igPsx2ImageConvert 0x64/0x68; igPsx2VisualContext vfunc100;
func_001D8250, func_001DC0A0; igVertexArray2Helper::vfuncAC; func_001C7DE0).
