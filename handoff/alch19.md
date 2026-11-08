# alch19 chain hand-off (alchemy_1911B0)

Done: alch19 106, alch21 58, alch24 18, alch31 11, alch34 2, alch42 22 exact. Read `docs/matching-log.md` "## alch42" and "## alch34".

## Open targets, in order
1. igPointSpriteExt 0xA0 (`0x1A6D20`) and igPsx2PointSpriteExt 0xA0 (`0x1BF5F0`): still `()` placeholders. Read both: a corner flag `a1`, an index `a2`, a float pair `a3`; six texcoord writes through vertex-array 0xC0/0xC4 (signatures set). Set the slot in both headers, rename both symbols and `INCLUDE_ASM` lines (as `build/alch42/ren.py` does).
2. igPsx2VertexArray1_1 0xA0 (`0x1C5D90`, float colour to packed GS colour, unsigned float-to-int casts), 0xA8 (`0x1C5F70`, the reverse), 0xC4 (`0x1C60D0`, calls slot 0x5C twice before the read). Signatures are set.
3. Unowned point-sprite helpers next to the slots: `0x1A6F80` (tail call of vertex array 0xCC), `0x1A6FA0` (copies a vec2 to the stack, calls 0xD4). Find their slot in igPointSpriteExt's vtable before writing.
4. Search helpers `0x1A87E0`/`0x1A8810` and list loops `0x1A8850`/`0x1A88C0` (owner unknown; callers igPsx2VertexStream 0x58/0x60). Find the element class (fields 0x10, 0x14, 0x1C) first.
5. igImage 0x54 body (`0x19FC70`), then by size: `python build/alch42/lsown.py 8 160` (needs `build/alch42/targets.txt` from `t/targets.py 100000`). Unowned getters `0x1AED90`..`0x1AEDF0` need their class.
6. Earlier rows: `func_001A3680`, `func_001A8090`, `func_001A4030`; field setups for igVisualContext, igPrimLengthArray1_1, igPsx2VisualContext, igPsx2VertexArray1_1.

## What worked
- Copy scripts file by file into `build/<lane>/` (alch34's `t434.sh`, `t/chk.py`, `t/put.py`, `t/targets.py`, `lsown.py`, `inc2.py`), `sed -i 's/alch34/<lane>/g'`.
- Signature changes across classes: `build/alch42/sigs.py` (header lines) then `ren.py` (symbol_addrs by old name, `INCLUDE_ASM` lines, bodies). `t434.sh BLOCKS` with a file of `//== mangledname` lines scores them without a gate run.
- Point-sprite forms: `if (_vertexArray->_usageFlags & 0x10) { [return] _vertexArray->vfuncXX(args); } else { [return] igPointSpriteExt::vfuncYY(args); }`; `int slot = unit + 11;` for texcoord arrays.

## Avoid
- `getMeta` definitions outside `NON_MATCHING`; the instantiateVtable bodies (lane ivt4).
- Never run gates while editing the unit. No compound `$(...)`/heredoc-into-python commands.

## Half-done
Nothing uncommitted. No gate proposals, no hard-functions rows (no misses).
