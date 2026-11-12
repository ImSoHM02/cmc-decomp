# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. PS2 layer 23DC20..261EF0
is out. Tools: copy the .py files of worker_tools/alch389 (or build/alch398 in this branch) and set
R in apply.py, guard.py, getnm.py, dumpasm.py, unguard.py with the Edit tool. Run them with `py -3`.

alch398 (log "## alch398"): two large functions linked, both written whole from the asm.
- igFileImagePng `vfunc7C` (2400 bytes), igVisualContext `vfunc08` (2496 bytes).
- `cands_range.py` at 500..900 instructions: alchemy_1C9820 and alchemy_1027D0 list nothing;
  alchemy_1911B0 has four left (below).

What worked
- Plain C from the asm with the m2c draft for control flow; the libpng prototypes as `void*`.
- A separate counter where the target keeps its own induction (`i++, j += 4`).
- C89 declaration of the late loop counter first to rotate the s-register numbering.
- A plain local for a call result that the target keeps in a register, copied into the
  address-taken local just before it is passed.

Open targets, in order (instruction counts)
1. igTgaLoader `vfunc54` (624, 0x1B1760): TGA header read into an 18-byte stack record,
   palette conversion switch, row switch over the image types, vertical flip with
   func_0029BA08. Helpers func_001B1360..func_001B15F0 are already exact. The header record
   wants an `Unk` struct at the top of the function; D_003F313F/D_003F3170/D_003F3180 tables.
2. igParticleArray `vfunc68` (636, 0x1A4D80): not looked at.
3. igPsx2VisualContext `vfunc78` (688, 0x1B4840): render-destination pick, registry reads
   (func_0023DA10/func_0023DA20 with rodata strings as D_ externs), returns an igResult by
   pointer (a0). Long but flat.
4. igVertexArray2Helper `vfunc54` (872, 0x1A92C0): not looked at.
5. Older open targets from alch389: igGeometryAttr1_5 `vfunc88` (ruling on the strip exit),
   igVertexArray2 `vfunc54`, `func_001A0950`, `func_001D5100`, igPointSpriteExt `vfunc78`.

Skip: the brief's skip list and every function with a hard-functions row.
Avoid: heredocs, `python -`, shell chains and `for` loops, `sed -i` with a variable (the
harness refused a `for f in ...; sed -i` loop).
Rows to read: `vfunc88__17igGeometryAttr1_5...`, `vfunc54__14igVertexArray2...`, `func_001A0950`.
