# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Candidates:
`py -3 build/<lane>/cands2.py 400 > cands.txt`, then `rowcheck.py cands.txt 0 400` (decimal size
bounds) drops rows and other units. Copy the .py tools from build/alch300 (set R in apply.py,
dumpasm.py, guard.py, rowcheck.py, scan.py). PS2 layer 23DC20..261EF0 is out.

alch300 (log "## alch300"): nothing exact; three rows updated (0x1C9820, 0x1DACB0, igTextureAttr
vfunc58) and one rename-batch entry (igVisualContext slot 0x70, docs/proposed-names.md).

Open targets, in order
1. The cands list (132-200 bytes): func_001B6630, 1B8FF0/1C2AB0, 1C7050, 1C54C0, 1D8EC0
   (func_001B2DE0 is ~520 bytes, args unclear: a2 an object with slot 0x8C, 0x364 list stride
   0x30; leave it for a lane with time), then `cands2.py 400` for more.
2. igVisualContext::vfunc68 (0x1AFAF0, frame-rate counter): after the slot 0x70 retype in a
   rename batch; the body is plain globals (D_00471E10/18/20/28/30, D_003F3130 min, D_00471EA8
   max, sprintf into D_00471E40).
3. func_001C9820/9A30 (row): the target's loop preheader (end, `sltu at` guard, `b` to the
   bottom test) sits after the epilogue branch; 7 source shapes failed. Match a loop of
   func_001D8510 (same end-placed preheaders) first to learn the construct.
4. func_001DACB0 (row): an inline igVec3f::normalize() for f and u changed nothing; s still
   gets cached addresses in ours. Try s through a copy (row's next step).
5. igTextureAttr::vfunc58 (row): check `_source` writers before a no-default switch.
6. igPsx2VisualContext::vfunc15C (light70 retype), vfunc2F8, igVertexArray2Helper::vfuncB0,
   igVisualContext::vfunc41C.

What worked (earlier lanes)
- A by-value class parameter (`igVec2f`) compiles to a fresh stack copy passed by pointer.
- A generator from the asm for a family (genreg.py, gen8.py); pool code: copy func_001B3BE0.
- Local `extern "C"` prototypes above a body for helpers defined later in 1911B0.

Avoid
- A guarded body whose constants differ draws an equiv_check WARN: leave it bare, block in row.
- No heredocs or multi-step commands; never `py -3 -`. Header experiments: revert before gates.
Skip: as before (igCapabilityManager::vfunc58; func_00114110; igRef/igStringRef dtor copies
incl. func_00116670/166F0/16770/16960; func_00103A30; igVec*MetaField vfuncDC; vtable
ctors/dtors, instantiateVtable; func_001B0420; igVec `__as__`; func_001DB710/7E0;
func_001ADB90..ADDC0; igPsx2ImageConvert 0x64/0x68; igPsx2VisualContext vfunc100;
func_001D8250, func_001DC0A0; igVertexArray2Helper::vfuncAC; func_001C7DE0).
