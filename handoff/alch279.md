# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Candidates:
`py -3 build/<lane>/cands2.py 256 > cands.txt`, then `rowcheck.py cands.txt 100 256`. Copy the
.py/.txt tools from build/alch310 (set R in apply.py, guard.py, rowcheck.py, scan.py, genreg.py,
dumpasm.py). PS2 layer 23DC20..261EF0 is out.

alch310 (log "## alch310"): igGeometryAttr1_5::vfunc40 exact (516 bytes); func_001B2DE0 guarded
at 6 (ushort masks); igVertexArray1_1::vfunc4C guarded at 125; vfunc174 and func_001C54C0 tried.

Open targets, in order (100-256 candidate list, smallest first, rows and Skip removed)
1. igPsx2VisualContext::freeTexture (136), func_001DBAC0 (136, 1C9820), vfunc1E0 (140),
   func_001A2180, igPsx2ParticleArray::vfunc5C (148), igVertexArray2Helper::vfuncA8,
   func_001DB3E0 (152), then up the list in build/alch310/rc.txt.
2. igPsx2VisualContext::vfunc1F0 (132, texture bind; returns bool, header says void: fix the
   return type, same mangled name). Not started.
3. func_001B2DE0 (row): the unmasked int -> ushort argument puzzle.
4. vfunc174 (row; next: read an mwdump dump of build/alch306/w1.txt).
5. func_001C54C0 (row; dump in build/alch310/dump of the c4 form, unread: tools/mwdump_read.py).
6. func_001B6630 (row, 102).

What worked
- Plain C from the asm on a class with matched siblings (vfunc40 from vfunc8C/90's shape):
  igRef `_field = NULL;` gives the target's release-then-store-zero sequence.
- A matched sibling of the same class is the best template (igIndexArray::vfunc54 for _memPool).

Avoid
- vfunc32C/vfunc330 of igPsx2VisualContext: placeholder `()` signatures, need the rename batch
  (docs/proposed-names.md, alch310) before they can match.
- igXxxMetaField::vfuncDC family (1C9820): igIntMetaField's unfolded igStringRef null test.
- Heredocs and `python -`; write files with the Write tool.
Skip: rows; igCapabilityManager::vfunc58; func_00114110; igRef dtor copies; func_00103A30;
vtable ctors/dtors; func_001B0420; igVec `__as__`; func_001DB710/7E0; func_001ADB90..ADDC0;
igPsx2ImageConvert 0x64/0x68; igPsx2VisualContext vfunc100; func_001D8250, func_001DC0A0,
func_001C7DE0, igVertexArray2Helper::vfuncAC/B0, igVisualContext::vfunc41C, func_001C9820/9A30,
func_001DACB0, igTextureAttr::vfunc58, vfunc2F8.
