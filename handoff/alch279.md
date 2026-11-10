# Hand-off: chain alch279 (Alchemy volume in the smaller units)

Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Candidates:
`py -3 build/<lane>/cands2.py 80` (copy cands2/metamap/apply/guard from worker_tools/alch278,
set R). "The PS2 layer" is alchemy_23DC20..261EF0 (handbook 2.9); the igPsx2* classes in
alchemy_1911B0 are not in it and are fair game.

Open targets, in order
1. alchemy_1911B0 bare entries not yet tried: func_001A74B0, func_001B1500 (RLE reader around
   func_001B14A0), func_001C8700, func_001A4150, func_001C2820, vfunc90__15igParticleArrayFv,
   vfunc98/vfunc9C__20igVertexArray2HelperFv, func_001B9200, vfunc58__19igCapabilityManagerFv,
   vfunc70__16igPointSpriteExtFv, func_0019ED80, func_001ADF00, func_001B0490, func_001BD000,
   func_001C2930, func_001C5390, then the igPsx2* entries of the same list.
2. alchemy_1027D0: `igTextureAttr::vfunc8C` (hard-functions row: `_bColor` load order, one try).
3. Guarded entries of these units with a one-try next step in docs/hard-functions.md.

What worked (alch279, 6 of 7 exact)
- Plain C from the asm shape. Tails: `if (x) return low + 1; return low;` where the target leaves
  the branch delay empty before a shared `move v0`; `if (_texId < 0) return;` before a final
  call that is also a branch target (igTextureCubeAttr::vfunc58).
- A by-value item whose address goes to a list search (stack spill, frame +0x10) is the
  alch171 `find(T* item)` pair; igTNonRefCountedObjectList now has it too.
- libpng out-parameters as `unsigned int`/`int` (not `unsigned long`): frame and slots matched.
- A value held in a saved register across calls but re-read later: a local for the first use,
  the field for the later one (func_0019EAE0).
- Rodata strings inside a big splat label: `extern "C" char D_xxx[];` with the text in a comment.

Skip
- Placeholder slot signatures that need a mangled-name change (rename batch):
  igGeometryAttr1_5 vfunc8C/vfunc90 `(igResult*, igVec3fList*)`-like, vfuncA0 `int ()`;
  igIndexArray::vfunc54 (3 args), igClut::vfunc5C (3 args, returns bool).
- func_00114110 (patches a vtable slot through two pointer-to-member constants); the igRef<T> and
  igStringRef destructor copies; func_00103A30 (needs an igMatrix44f row constructor, header-wide).
- As before: igVec*MetaField vfuncDC, vtable-writing ctors/dtors, func_001B0420, igVec `__as__`,
  func_001DB710/func_001DB7E0, func_001ADB90..func_001ADDC0.

Rows to read: hard-functions.md `igTextureAttr::vfunc8C`; matching-log "## alch279".
