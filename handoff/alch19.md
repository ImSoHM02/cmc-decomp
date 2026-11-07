# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11 exact (extension setters 0x6C, `_vertexFormat` as `unsigned int`, vfunc434, igImage 0x2C and its overrides, igPsx2Image 0x48/0x4C). Read `docs/matching-log.md` "## alch31" and "## alch24".

## Open targets, in order
1. PNG read callback `0x1B03B0`: needs igFile slot 0x64 as `(void* buffer, int size, int count)`. That changes `vfunc64()` in igFile, igMemoryFile and igProgramFile (alch30's unit), so it waits for the orchestrator. An overloaded second virtual would add a slot: never.
2. Slot 0x54 of igImage is a copy, `vfunc54(igImage* other, bool ...)` (`0x19FC70`: `if (other == this)` makes the pixels local, else copies fields). Giving it parameters renames `vfunc54__7igImageFv` and every override in the igImage family; then igFileImagePng 0x54 (`0x1B0440`) and igPsx2Image 0x54 (`0x1B7080`) are `parent::vfunc54(other, ...); other->vfunc50();`.
3. igPsx2PointSpriteExt 0x88..0xA8 (`0x1BF410`..`0x1BF780`): `if (_vertexArray->_usageFlags & 0x10) _vertexArray->vfuncXX(...); else igPointSpriteExt::vfuncYY(...);`. Arguments pass through untouched, so the signatures of igVertexArray 0x6C/0x70/0x9C..0xA8/0xC4 and igPointSpriteExt 0x88..0xA8 must be read first (igPsx2VertexArray1_1's own bodies).
4. By size, `python build/alch31/lsown.py 8 160 P2` (and `ig`, `-`). Owner-less (`-`) small bodies are mostly non-virtual helpers without names.
5. Earlier rows: `func_001A3680`, `func_001A8090`, `func_001A4030`; field setups for igVisualContext, igPrimLengthArray1_1, igPsx2VisualContext, igPsx2VertexArray1_1.

## What worked
- Copy `build/alch31/` into `build/<lane>/` (but keep the lane's own `gates.sh` and `report_start.json`: copying over them breaks the baseline; rerun `gates.sh --baseline` if it happens), repoint with sed, refresh `clean.c` from the unit and `targets.txt` with `t/targets.py 100000`.
- `rN.c`/`rN.decl`, `try1.sh rN.c rN.decl`, `t/applysyms.py syms_rN.txt`, copy the unit to `clean.c`, gates.
- A guarded function already in the unit: edit it in place and score with `t434.sh BLOCKS` (a blocks file naming it).
- Renaming a `func_` that other C in the unit calls by name: applysyms does not warn for the same unit; grep the unit and replace those calls (here `func_001A2750()` became `igFileImage::vfunc2C()`), and drop the old `extern "C"` lines.
- Early `return` beat the flag-return form for vfunc434.

## Avoid
- `getMeta` in C outside `NON_MATCHING`; the instantiateVtable bodies (lane ivt2).
- Never run gates while editing the unit.

## Half-done
Nothing uncommitted. No gate proposals this lane.
