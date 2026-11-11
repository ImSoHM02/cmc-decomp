# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Candidates:
`py -3 build/<lane>/cands2.py 256 > cands.txt`, then `rowcheck.py cands.txt 100 256`. Copy the
.py/.txt tools from build/rename29 (set R in apply.py, guard.py, rowcheck.py, scan.py, genreg.py,
dumpasm.py). PS2 layer 23DC20..261EF0 is out.

rename29 (log "## rename29"): the slot batch applied (0x32C/0x330 `(int, const igMatrix44f*)`,
0x2A4 `igImage*`, 0x1F0 bool); vfunc32C, vfunc330, freeTexture, vfunc1F0 exact.

Open targets, in order (100-256 candidate list, smallest first, rows and Skip removed)
1. func_001DBAC0 (136, 1C9820; matrix to quaternion, `sqrt.s`), func_001A2180,
   igPsx2ParticleArray::vfunc5C (148), igVertexArray2Helper::vfuncA8, func_001DB3E0 (152),
   func_001C25B0, igPsx2VertexArray1_1::vfunc64 (156), then up build/alch310/rc.txt.
2. igPsx2VisualContext::vfunc1E0 (140): needs its signature first (proposed-names "rename29":
   `(int texture, int red, int green, int blue, int alpha)` returning bool). Next rename batch.
3. func_001B2DE0 (row): the unmasked int -> ushort argument puzzle.
4. vfunc174 (row), func_001C54C0 (row), func_001B6630 (row, 102).

What worked
- A matched sibling as template: freeTexture's free-list tail is func_001B3A40's, word for word.
- Register order: declare the local wanted in the lowest s register last (vfunc1F0: `int handle
  = -1` after `slot` gave handle s0, slot s1, result s2).
- Two-instruction swap of `move s0,v1` and an `addu`: compute from the field first, then copy it
  (`slot = &list->_data[entry->_68]; handle = entry->_68;`).
- A `negu` + sign-extend + `daddu` on a 64-bit global: `int size = ...; D += -size;`.
- A bool materialised before an `&&` test: keep it as a named local (`bool isTarget = ...`).

Avoid
- igXxxMetaField::vfuncDC family (1C9820): igIntMetaField's unfolded igStringRef null test.
- Heredocs and `python -`; write files with the Write tool.
Skip: rows; igCapabilityManager::vfunc58; func_00114110; igRef dtor copies; func_00103A30;
vtable ctors/dtors; func_001B0420; igVec `__as__`; func_001DB710/7E0; func_001ADB90..ADDC0;
igPsx2ImageConvert 0x64/0x68; igPsx2VisualContext vfunc100; func_001D8250, func_001DC0A0,
func_001C7DE0, igVertexArray2Helper::vfuncAC/B0, igVisualContext::vfunc41C, func_001C9820/9A30,
func_001DACB0, igTextureAttr::vfunc58, vfunc2F8.
