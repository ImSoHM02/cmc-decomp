# rename37 hand-off

Base ed1b76f1. Slot batch applied in one split, full build byte-identical.

Applied (symbol_addrs, igIndexArray.h with `/* hand: rename37 */`, the base bodies in alchemy_1911B0):
- igIndexArray 0x5C/0x60 `(int mode, unsigned int index, int count)`: `...FiUi` -> `...FiUii`.
- igIndexArray 0x64 `void (void* data, int mode, unsigned int index, int count)`: `...Fv` -> `...FPviUii`.
  slot.py finds only the base vtable (igPsx2IndexArray inherits).
- `func_00160A90(igObject* object, int mode)` returning `igObject*` (declarations in 1169E0, 1911B0,
  1C9820, 1DDC30, 238790; igMemoryRefMetaField vfunc88's object-ref copy now `igObject**`).
- Not applied: igVertexArrayHelper 0x68/0x6C list element type (still not shown by any body or caller).

func_002211F0 (alchemy_1DDC30, 1028 bytes): guarded at 180 diff, row in docs/hard-functions.md.
- Block build/rename37/pm3.txt is the kept one. `UnkFadeGeometry` now has the LOD fields 0x2C..0x46
  and a `UnkLodData` view (source, above the struct).
- Worked: no `lod` local (re-read `geometry->_lod`), `vertexCounts->get(n - 1)`, `a > b` spellings for the
  target's load order, increments in the `for` headers after `i++`.
- Avoid: splitting declarations from the loads (pm4, worse).
- Left: loop 1's inner while is rotated in the target (4 instructions short), s4/s5 geometry/attr swap,
  a1/a3 max/vertexCounts swap.

Open targets, in order:
1. func_002211F0's loop-1 rotation (row's next step), then a mwdump for the s-register order.
2. rename34's body list: igImage `vfunc5C` (alchemy_1911B0), igIGBFile `vfunc6C` (alchemy_1169E0),
   igVertexArrayHelper `vfunc90`/`vfunc84` (alchemy_1DDC30; rows in docs/hard-functions.md).
3. igVertexArrayHelper slot 0x68/0x6C list element type when a body shows it.

Scripts: build/rename37/ (rename37.py index|clone, docs37.py, pm1..pm4.txt; guard.py/apply.py R set).
Log: docs/matching-log.md `## rename37`.
