# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22, alch45 10, alch58 21, alch61 14, alch65 21, alch69 16, alch73 10, alch77 7 exact. Read `docs/matching-log.md` "## alch77" and "## alch73".

## Open targets, in order
1. Write-by-size continues. Copy `build/alch77/lsown.py`, `ts.sh`, `t/` (replace the lane name), refresh with `t/targets.py 100000 > build/<lane>/targets.txt`, then `lsown.py 0 200`. Drop `func_0015F5D0` lines and the 128-byte igRef destructor copies (`dsll32 v0,s0,16; ... __dl__FPv`), and the getMeta copies `0x1C97D0`..`0x1C9810`.
2. Quick ones seen, not written:
   - `vfuncD4__20igPsx2VertexArray1_1FiPC7igVec2f` (missed once): target loads both components, then `_vdata[15]`, then builds 0.5f late. Try `igVec2f v = *value;` then scale, or a scale helper.
   - `func_001A76A0` is igPsx2VertexArray1_1 slot 0x54: `(unsigned int flags, int count, int access, igVisualContext* context) { unsigned int format; func_001A75C0(&format, flags); vfunc58(&format, count, access, context); }`. Needs igVertexArray's pure 0x54 retyped; check igVertexArray2/igMorphBase/igVertexArray2Helper headers declare their own unrelated `vfunc54()` first.
   - `vfunc10C__19igPsx2VisualContextFv`: hidden-return 4-byte struct (zeroed, then `_vMask`): the vertex-format struct type, unknown yet.
   - `func_001B3D90` (144): mode 0 copies 16 words, mode 1 a permuted copy; owner unknown.
   - `func_001B01B0` (48): returns an igRef by value from field 0xC of its second argument; owner unknown.
3. igVertexArray2Helper's open slots are all 224 bytes or more: read one whole before writing.
4. Skip: `func_001BD2E0` (row), `func_001BD8A0` (its sibling), `func_001B0420` and `func_0019E3E0`/`func_0019E6A0` (empty-if shapes), `func_001A3680`/`func_001A3400` (bit-test switches), `vfunc420__15igVisualContextFv` unless a natural form is clear, the vec copies `0x1A4CD0`/`0x1BE960`.. (inline copies).
5. Larger converters `0x1B8370`..`0x1B87C0`, `func_001B8900`/`8460`/`8840` (register numbering only, from alch58).

## What worked
- Blocks files with `//== NAME`, `t/put.py` to insert, `ts.sh BLOCKS [-v]` to score (diffs in `build/<lane>/diff.txt`), `t/unput.py BLOCKS NAME...` to put `INCLUDE_ASM` back (only if the body is unchanged since put; else edit by hand).
- A signature change: edit `symbol_addrs.txt`, the `INCLUDE_ASM` names, the header and the base class's slot, `configure.py --split`, then score.
- When a derived class's vtable holds the base function in a slot (see the header's slot list), delete the derived class's placeholder declaration of that slot when retyping the base.
- Counted fields: retype raw pointers to `igRef<T>` when a setter shows addRef then release; assignment through `igRef::operator=` matches.

## Avoid
- Run `configure.py --split` before `tools/unguard_loop.sh` whenever an `INCLUDE_ASM` was put back after the last split.
- `getMeta` definitions outside `NON_MATCHING`; instantiateVtable bodies; inline copies; the `sw zero,0(a0)` igRef constructors at `0x1999A0`..; the static-list getters `0x1ADB90`..`0x1ADE70`.
- Never run gates while editing the unit.

## Half-done
Nothing uncommitted. No gate proposals.
