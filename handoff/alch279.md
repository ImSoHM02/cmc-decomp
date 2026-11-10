# Hand-off: chain alch279 (Alchemy volume in the smaller units)

Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Candidates:
`py -3 build/<lane>/cands2.py 80` (copy cands2/metamap/apply/guard/dumpasm from
worker_tools/alch279, set R). "The PS2 layer" is alchemy_23DC20..261EF0 (handbook 2.9); the
igPsx2* classes in alchemy_1911B0 are not in it and are fair game.

Open targets, in order
1. alchemy_1911B0 bare entries not yet tried: vfunc98/vfunc9C__20igVertexArray2HelperFv,
   func_001B9200, vfunc70__16igPointSpriteExtFv, func_0019ED80, func_001ADF00, func_001B0490,
   func_001BD000, func_001C2930, func_001C5390, then the igPsx2* entries of the same list.
2. func_001C2820 (alchemy_1911B0): resets a 0x88-byte record of igPsx2VisualContext's list at
   +0xC (func_001C3100 indexes it); needs that record's struct first (two igRefs at 0x30/0x34).
3. alchemy_1027D0 rows: `igGeometryAttr1_5::vfunc8C`/`vfunc90` (format re-read), `vfuncA0`
   (load order), `igTextureAttr::vfunc8C` (`_bColor` load order). One try each.

What worked (rename10, 5 of 5 tried in alchemy_1911B0 exact first try)
- Plain C from the asm shape. A matched twin is the best template (func_001C8700 is
  igVisualContext::vfunc308's loop). A sparse `switch` whose compares run in reverse source
  order: write the cases in the bodies' layout order (func_001A4150).
- igRef<T> fields compare and assign directly (`sprites->_vertexArray == _internalVertexArray`).
- Renames: a matched caller with a no-argument call to a slot you retype fails to compile; retype
  the forwarding slot too (igClut 0x58 forwards a1..a3 to 0x5C). Check callers' `t0` before
  trusting an argument count from the body (igIndexArray 0x54 has a 4th, ignored argument).

Renames for a later batch
- igCapabilityManager::vfunc58 takes an argument (a1 kept in s1, passed to func_0013C940 for each
  of 27 capabilities with a sprintf'd name): needs its type, then a rename.
- igIndexArray::vfunc58: same 4 arguments as 0x54 (it forwards a1..t0 to 0x54).

Skip
- func_00114110 (vtable slot patched through pointer-to-member constants); the igRef<T> and
  igStringRef destructor copies; func_00103A30 (needs an igMatrix44f row constructor).
- As before: igVec*MetaField vfuncDC, vtable-writing ctors/dtors, func_001B0420, igVec `__as__`,
  func_001DB710/func_001DB7E0, func_001ADB90..func_001ADDC0.

Rows to read: hard-functions.md `igGeometryAttr1_5::vfunc8C`, `vfuncA0`, `igTextureAttr::vfunc8C`;
matching-log "## rename10".
