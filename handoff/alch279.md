# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Candidates:
`py -3 build/<lane>/cands2.py 200`, copying the .py tools from build/alch293 (set R in apply.py,
dumpasm.py, guard.py, rowcheck.py, docs/names scripts). `rowcheck.py LIST LO HI` filters the cands2
output to these units and marks rows by demangled name (ROW/DONE). PS2 layer 23DC20..261EF0 is out.

Done by alch293 (log "## alch293"): func_001B15F0, igGeometryAttr1_5::vfunc7C,
igPsx2VertexArray1_1::arkRegisterFields in C; func_001D9B90 and func_001D9D70 as hand-written
asm functions (VU0 + mtsab/qfsrv; `s2asm.py FILE.s` writes the body, `mk.py` wraps it).

Open targets, in order
1. igVisualContext::vfunc41C (398 lines): `_customStates->setObject(i, obj)` after `find(NULL)`
   on both lists, as vfunc424 does. Untried.
2. Fresh func_ candidates (no rows): func_001A6970 (igPointSpriteExt projection, FP heavy),
   func_001C3C50, func_001C2CC0 (inline "handle in use" loop + slot 0x200), func_001CC450
   (morph loop; 5th/6th args unknown classes: t1 has an igObject ref at 0x18 and slot 0x88,
   t0 slot 0x6C), then the 1C9820 morph loops (func_001C9A30, C9C90, C9FA0, CA240, CA510 ...).
3. After the rename batch in docs/proposed-names.md (alch293): igImage/igPsx2Image::vfuncA8,
   igVertexArray2Helper::vfuncB0, igLightAttr::vfunc58 (needs igPsx2VisualContext 0x128/0x15C).
   Most igPsx2VisualContext `Fv` candidates take arguments: check a1-a3 before starting.
4. Rows from the alch291 list (one try each), igPsx2VertexStream 0x60 (a lane of its own).

What worked
- Register order of locals: C89 declarations at the top, first declared gets the highest s-reg
  (vfunc7C: `data; i; format;` gave s3/s2/s1).
- Store order before a branch: swap the two statements to move which one fills the delay slot.
- Switch cases are laid out in source order; write them in the target's order.
- arkRegisterFields: the igVertexArray1_1 twin form; unnamed slot variables defined as D_ names
  (the bss .s defines them too; the build stays byte-identical).
- Hand-written VU0 routines (no frame, alignment test, mtsab/qfsrv) are asm functions; MWCC
  assembles the MMI ops as written. func_001DC0A0/func_001D8250 are compiled C with VU0: skip.

Avoid
- Shell heredocs or several steps in one command (refused): write scripts with Write.
- Bitfields for the vertex format.

Skip: as before (igCapabilityManager::vfunc58; func_00114110; igRef/igStringRef dtor copies;
func_00103A30; igVec*MetaField vfuncDC; vtable ctors/dtors, instantiateVtable; func_001B0420;
igVec `__as__`; func_001DB710/7E0; func_001ADB90..ADDC0; igPsx2ImageConvert 0x64/0x68;
igPsx2VisualContext vfunc100; func_001D8250, func_001DC0A0 (VU0 in C);
igVertexArray2Helper::vfuncAC).
