# Hand-off: chain alch279 (Alchemy volume in the smaller units)

Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Candidates:
`py -3 build/<lane>/cands2.py 80` (copy cands2/metamap/apply/guard/dumpasm from
worker_tools/rename10 or build/alch281, set R). "The PS2 layer" is alchemy_23DC20..261EF0
(handbook 2.9); the igPsx2* classes in alchemy_1911B0 are not in it and are fair game.

Open targets, in order
1. alchemy_1911B0 igPsx2* bare entries (cands2 list): igPsx2ImageConvert vfunc54/64/68,
   igPsx2VisualContext vfunc3F0/3A0/100, igPsx2ParticleArray vfunc60/68, igPsx2VertexStream
   vfunc58, func_001BA280, then onward smallest first.
2. alchemy_1027D0 rows: `igGeometryAttr1_5::vfunc8C`/`vfunc90` (format re-read: a small format
   struct local with inline bit accessors), `vfuncA0` (`switch (primType)`, strip cases sharing
   the loop), `igTextureAttr::vfunc8C` (`_bColor`'s declared type). One try each; not tried yet.

What worked (alch281: 8 of 8 exact, alchemy_1911B0)
- Plain C from the asm shape; a matched twin as template (igPsx2ClutList::isUsed gave the light
  list's; vfunc1C8 gave func_001BD000).
- Records local to the unit are structs at the top of alchemy_1911B0.c (igPsx2TexEntry,
  igPsx2LightList): add fields there, no header rebuild.
- A value kept in a saved register across a loop test: `while ((meta = *metas) != NULL)`.
- A result preset at the prologue (`v0 = -1` before the switch): `int result = -1; ... break;`.
- By-value class return (hidden pointer in a0, v0 = 0): `extern "C" igStringRef f(...)`.
- Shared `case 3: case 2:` written in the target's compare order.

Renames for a later batch
- igVertexArray2Helper::vfunc98 `(int index, igVec4uc colour)` (4-byte struct by value in a2),
  vfunc9C `(int index, int arg)` (stores func_001DC8D0(arg, 1)). Both need new mangled names.
- From before: igCapabilityManager::vfunc58 (one argument), igIndexArray::vfunc58 (4 args).

Skip
- vfunc98/vfunc9C until renamed; func_00114110; the igRef<T>/igStringRef destructor copies;
  func_00103A30; igVec*MetaField vfuncDC; vtable-writing ctors/dtors; func_001B0420; igVec
  `__as__`; func_001DB710/func_001DB7E0; func_001ADB90..func_001ADDC0.

Rows to read: hard-functions.md `igGeometryAttr1_5::vfunc8C`, `vfuncA0`,
`igTextureAttr::vfunc8C`; matching-log "## alch281".
