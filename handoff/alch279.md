# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Candidates:
`py -3 build/<lane>/cands2.py 400 > cands.txt`, then `rowcheck.py cands.txt 0 400` (decimal size
bounds) drops rows and other units. Copy the .py tools from build/rename26 (set R in apply.py,
dumpasm.py, guard.py, rowcheck.py, scan.py). PS2 layer 23DC20..261EF0 is out.

rename26 (log "## rename26"): one batch, byte-identical: igVisualContext/igPsx2VisualContext 0x2A0
`int (int arg1..arg8)`; slot 0xD4 and func_001A6FA0 take `igVec2f` by value (the 12 pair loops pass
`pair` straight, all exact); func_00260390 `(Ps2VramBlock* block, Ps2VramBlock* clut)` and
func_00244D00 `(int handle)` declared once in ps2layer.h. Blocks in build/rename26: a2a0.txt
(vfunc2A0), a354.txt (vfunc354), b2v.txt (vfunc2F8 variant), b4.txt + light70.py (vfunc15C).
Exact (bare, first try): igPsx2VisualContext::vfunc2A0 and vfunc354. Gates: build OK, 4/4,
8583 -> 8585. Not exact: igTextureAttr::vfunc58 (108, row: one kept `beq 1` compare), vfunc2F8 (78).
Not done: light70.py (igPsx2LightEntry _70 retype, for vfunc15C) still queued.

Open targets, in order
1. func_001C9820, func_001C9A30 (row): rotated loop and inlined helpers; getters and weighted adds
   as inline functions above 0x1C9820 in one block. Not tried yet.
2. func_001DACB0 (row, guarded, block l1.txt): an igVec3f normalize()-style inline for the first
   two vectors; twin func_001DAFD0 with the same block once it matches.
3. igTextureAttr::vfunc58 (row, block t58.txt), igVisualContext::vfunc68, then the cands list (132-200 bytes:
   func_001B2DE0, 1B6630, 1B8FF0/1C2AB0, 1C7050, 1C54C0, 1D8EC0).
4. igPsx2VisualContext::vfunc15C (row), vfunc2F8 (row), igVertexArray2Helper::vfuncB0,
   igVisualContext::vfunc41C.

What worked
- A by-value class parameter (`igVec2f`) compiles to a fresh stack copy passed by pointer: when
  every caller copies before the call, retype the parameter rather than writing the copy.
- A generator from the asm for a family (genreg.py); pool code: copy func_001B3BE0 / func_001B3A40.
- Local `extern "C"` prototypes above a body for helpers defined later in 1911B0 (vfunc354).

Avoid
- A guarded body whose constants differ (a missing `andi 0xFF`) draws an equiv_check WARN: leave it
  bare with the block kept in the row instead.
- Shell heredocs or several steps in one command; never `py -3 -`.

Skip: as before (igCapabilityManager::vfunc58; func_00114110; igRef/igStringRef dtor copies
incl. func_00116670/166F0/16770/16960; func_00103A30; igVec*MetaField vfuncDC; vtable
ctors/dtors, instantiateVtable; func_001B0420; igVec `__as__`; func_001DB710/7E0;
func_001ADB90..ADDC0; igPsx2ImageConvert 0x64/0x68; igPsx2VisualContext vfunc100;
func_001D8250, func_001DC0A0; igVertexArray2Helper::vfuncAC; func_001C7DE0).
