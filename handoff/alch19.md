# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18 exact (igImage setup, slots 0x290/0x298 renamed, vertex-array slots, six module functions). Read `docs/matching-log.md` "## alch24" and "## alch21".

## Open targets, in order
1. Small slots, by `python build/alch24/lsown.py 32 160 P2V` (and `ig`, `-`): igPointSpriteExt 0x88..0xA8 (call `_vertexArray` slots 0x9C..0xD4, signatures unknown: read igPsx2VertexArray1_1's own 0x9C..0xC8 first), igPsx2Image 0x48/0x4C/0x54, igFileImagePng 0x54, igVertexArray1_1 0x30/0x54 (0x54 builds a format with `func_001A75C0(&format, a1)` and calls 0x58), `19F450` (igVisualContext 0x420, two-level custom-state lookup), `1B0230` (0x350, matrix temp), `1B8B30` (own data: `NON_MATCHING`).
2. `vfunc434__15igVisualContextFi` (row): one register left.
3. igImage's other slots: 0x2C `func_001A2750` (calls `func_00160D80(this, _pName)`), 0x90, 0xA0..0xA8.
4. Pixel converters `1B8690`..`1B8A90`, `1B7E50`: module functions.
5. Field setups left: `igVisualContext` (store 0x44), `igPrimLengthArray1_1` (`func_0015AEA0`), `igPsx2VisualContext` (`func_0014C990`), `igPsx2VertexArray1_1` (name table).
6. Rows: `func_001A3680`, `func_001A8090`, `func_001A4030`.
7. Untried: `gen_inst.py`, `gen105.py`, `gen106.py`, `ct3.py` (they rewrite symbols and headers: read first).

## What worked
- Copy alch21's tools into `build/<lane>/` and repoint paths with `sed -e 's#build/alch21/#build/<lane>/#g' -- *.py *.sh t/*.py t/*.sh`; rebuild `targets.txt` with `t/targets.py 100000`.
- `lsown.py`, then `rN.c`/`rN.decl`/`rN.sig`, `t/sig.py rN.sig`, `try1.sh rN.c rN.decl`, `repl.py fix.c rN.c`, `t/applysyms.py syms_rN.txt`, copy the unit to `clean.c`, gates.
- A NON_MATCHING miss: `#nm` as the block's first line; after `applysyms.py`, change its `INCLUDE_ASM` to the mangled name by hand.
- A member loaded before a virtual call wants a local captured first (`float* weights = _blendWeights;`).
- Module functions get `extern "C"` prototypes in `rN.decl` (inserted into the unit's hand block).

## Avoid
- `getMeta` in C outside `NON_MATCHING` (emits the vtable). Slot 0x6C setters wait for alch23; slot 0x20 and `igRef<T>` destructor copies stay.
- `igFile::vfunc64()` has no parameters yet: the PNG read callback `0x1B03B0` needs it as `(void* buffer, int size, int count)`; that header is igFile's (ask first).
- Never run gates while editing the unit.

## Half-done
Nothing uncommitted. `handoff/alch24-gate-proposals.txt`: `game_2D2310:func_002D2730` (score moved with no change in its object).
