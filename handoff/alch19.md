# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22, alch45 10, alch58 21, alch61 14, alch65 21, alch69 16, alch73 10 exact. Read `docs/matching-log.md` "## alch73" and "## alch69".

## Open targets, in order
1. Write-by-size continues. Copy `build/alch73/lsown.py`, `ts.sh`, `t/` (replace the lane name), refresh with `t/targets.py 100000 > build/<lane>/targets.txt`, then `lsown.py 0 200`. Drop `func_0015F5D0` lines and the `0x...880`/`...900` igRef destructor copies (`dsll32 v0,s0,16; ... __dl__FPv`), and the getMeta copies `0x1C97D0`..`0x1C9810`.
2. Quick ones seen by alch73, not written:
   - `func_001A4030` (nibble packer, 2 register diffs): `int value = src[0] & 0xF; value |= src[1] << 4; *dst = value;`. `func_001A40D0` is its reverse unpacker.
   - `func_001B3D90` (144): mode 0 copies 16 words, mode 1 a permuted copy; owner unknown.
   - `vfunc408__19igPsx2VisualContextFii` is really `(igVertexArray2* array, int index)`: counted store into `_vertexArray2[index]`, then `if (array) vfuncE4(NULL)`. Needs the base igVisualContext 0x408 renamed too, and `_vertexArray2` is a raw-pointer array (use `igRef<T>::addRef`/`release` statics or retype the field).
   - igPsx2VisualContext 0xE4/0xE8/0xF4 setters: counter `D_00471F30[n]++` when unchanged, then a counted store into a raw-pointer field (same field-type question).
   - `vfunc10C__19igPsx2VisualContextFv`: hidden-return 4-byte struct (shape of `igResult`), zeroed then set to `_vMask`.
3. igVertexArray2Helper's open slots are all 224 bytes or more (0x60/0x98 272, 0x9C 304, 0xA4 224, 0xB4 336, ...): read one whole before writing.
4. Skip: `func_001BD2E0` (row), `func_001B0420` and `func_0019E3E0`/`func_0019E6A0` (empty-if shapes: `_fmt == 7` else `_fmt == 5`, both returning 0), `func_001A3680` (bit-test switch, a C `switch` gives a jump table), `vfunc420__15igVisualContextFv` unless a natural form is clear.
5. Larger converters `0x1B8370`..`0x1B87C0`, `func_001B8900`/`8460`/`8840` (register numbering only, from alch58).

## What worked
- Blocks files with `//== NAME`, `t/put.py` to insert, `ts.sh BLOCKS [-v]` to score, `t/unput.py BLOCKS NAME NAME...` (names as separate arguments) to put `INCLUDE_ASM` back.
- A signature change: edit `symbol_addrs.txt`, the `INCLUDE_ASM` names, the header (and the base class's pure slot), rename the block, `configure.py --split`, then score.
- Two-step byte assembly (`x = a; x |= b << 8;`) when the one-expression form swaps load registers.

## Avoid
- **Run `configure.py --split` before `tools/unguard_loop.sh`** whenever an `INCLUDE_ASM` was put back after the last split: the loop otherwise stops at round 1 and leaves vtable users unguarded (restore from `build/unguard/alchemy_1911B0.c.orig`).
- `getMeta` definitions outside `NON_MATCHING`; instantiateVtable bodies; inline copies; the `sw zero,0(a0)` igRef constructors at `0x1999A0`..; the static-list getters `0x1ADB90`..`0x1ADE70`.
- Never run gates while editing the unit.

## Half-done
Nothing uncommitted. No gate proposals.
