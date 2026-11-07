# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106 exact, alch21 58 more (gate 5619 -> 5677). Read `docs/matching-log.md` "## alch21" and "## alch19".

## Open targets, in order
1. `igImage::arkRegisterFields` (`gen2.py`: its `_Meta` is named now). igImage's other slots: 0x2C `func_001A2750` (declared `extern "C"` without arguments in the unit), 0x90 `vfunc90__7igImageFv`, 0xA0..0xA8.
2. Small slots left, by `python build/alch21/lsown.py 32 128 P2V` (and `ig`, `-` for module functions): igPointSpriteExt 0x88..0xA8 (calls into `_vertexArray` slots 0x9C..0xD4, signatures unknown), igPsx2VertexArray1_1 0xD4/0xD8/0xE8/0xEC, igPsx2Image 0x48/0x4C/0xAC, `1B0230` (slot 0x350, matrix temp), `19F450`/`19FB90` (0x420, 0x434), `1B8B30` (table `D_004356C0`, own data: `NON_MATCHING`).
3. Pixel converters `1B8690`..`1B8A90`, `1B7E50` (loops over bytes, no class): module functions.
4. Field setups left: `igVisualContext`, `igPrimLengthArray1_1`, `igPsx2VisualContext`, `igPsx2VertexArray1_1`.
5. Rows: `func_001A3680`, `func_001A8090`.

## What worked
- `lsown.py MIN MAX CLASS` lists owned bodies a C file does not call by name; read 30-60, write `rN.c`, `rN.decl`, `rN.sig` (`t/sig.py`; a 4th field `add` declares an override in one class). `try1.sh rN.c rN.decl` scores in 20 s; `repl.py fix.c rN.c` swaps blocks for retries. 54 of 57 first-pass or second-pass exact.
- Then `t/applysyms.py syms_rN.txt` (read every line), copy the unit to `clean.c`, gates.

## Avoid
- Never define `getMeta` in C outside `NON_MATCHING`: it emits the class's vtable (`multiple definition of __vt__`). Defining a slot makes the vtable reference every slot: name the placeholders (see `build/alch21/fiximg.py`).
- `applysyms.py` SKIP lines: turn those blocks back to `INCLUDE_ASM` (`build/alch21/revert1.py` shows how) or the link fails.
- The extensions' `vfunc6C(context)` setters need `igContextExt::vfunc6C()` in `alchemy_1169E0.c` changed first (not this unit's).
- Never run gates while editing the unit.

## Half-done
Nothing uncommitted. `handoff/alch21-gate-proposals.txt`: one unconfirmed line for `game_2D2310:func_002D4DB0`, whose score moved without a change in its file.
