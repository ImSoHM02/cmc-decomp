# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Size list: build/alch310/rc.txt
(instruction counts). Copy the .py/.txt tools from build/alch313 (apply.py, guard.py set R; the
newer scripts find the worktree themselves). PS2 layer 23DC20..261EF0 is out.

alch313 (log "## alch313"): func_001DBAC0, func_001A2180, func_001DB3E0 exact; igImage slot 0x98
now returns bool. Guarded with rows: igPsx2ParticleArray::vfunc5C (33), igPsx2VertexArray1_1::vfunc64 (134).

Open targets, in order (rc.txt, smallest first, rows and Skip removed)
1. func_001C25B0 (156; igStringRef string building, a registry walk, two igRef releases),
   func_001C7750 (160), igPsx2VisualContext::vfunc110 (168) (vfuncA0 needs its slot typed),
   vfunc11C (172), igImage::vfunc54 (172), then on up rc.txt.
2. igVertexArray2Helper::vfuncA8: needs `(int component, int index, float value)` first
   (proposed-names "alch313"); vfunc1E0 likewise ("rename29"). Next rename batch.
3. Rows: vfunc5C (the size test's register), vfunc64 (`lock->_first` re-read vs the local).

What worked
- Standard algorithms first: the matrix-to-quaternion and the Graphics Gems adjoint with
  `igDet3x3` both matched on the first build. Look for the textbook shape before m2c.
- A matched twin's body on another receiver (igPsx2Image::vfunc98 inside func_001A2180).
- Stack-slot order: locals declared first get the highest slots (`int skipped; unsigned int bits;`).
- `if (call() == false)` keeps the `andi 0xFF` of a bool slot; `_arrayIndex <= count` gives `sltu at`.
- Matrix code: `if (trace >= 0.0f)` for `c.lt.s`+`bc1t`; a `switch` on 0..2 compares last-first.

Avoid
- igXxxMetaField::vfuncDC family (1C9820): igIntMetaField's unfolded igStringRef null test.
- Heredocs, `python -`, multi-step shell chains (the harness refuses them); write scripts.
Skip: rows; igCapabilityManager::vfunc58; func_00114110; igRef dtor copies; func_00103A30;
vtable ctors/dtors; func_001B0420; igVec `__as__`; func_001DB710/7E0; func_001ADB90..ADDC0;
igPsx2ImageConvert 0x64/0x68; igPsx2VisualContext vfunc100; func_001D8250, func_001DC0A0,
func_001C7DE0, igVertexArray2Helper::vfuncA8/AC/B0, igVisualContext::vfunc41C,
func_001C9820/9A30, func_001DACB0, igTextureAttr::vfunc58, vfunc2F8, vfunc1E0.
