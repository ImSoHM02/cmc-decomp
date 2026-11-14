# Alchemy small units hand-off (alch463: 1911B0, 1C9820, 1027D0, 30-80 instructions)

Read `docs/matching-log.md` "## alch463" and the `func_001C9140` row in `docs/hard-functions.md`.

Done (linked): igPsx2ImageConvert `vfunc64`/`vfunc68`, igPsx2VertexStream `vfunc58` (1911B0),
`func_00103A30` (1027D0, through the new four-row `igMatrix44f` constructor in `igTypes.h`).

Open targets, in order
1. `func_001C9140` (1911B0, guarded, 27 diff, registers only): the `indexCount` parameter must
   colour s0 below the three locals; block `build/alch463/b4.txt` (in the lane's worktree).
2. Nothing else in the 30-80 band of these three units is open without a ruling or a rename:
   - `igCapabilityManager::vfunc58`: two 27-word `.data` tables copied to the stack (the unruled
     table-copy case; needs the data owned by the unit first).
   - `igVertexArray2::instantiateVtable`: 1 diff, the 0x109260 destructor name (rename block).
   - the MetaField `vfuncDC` bodies (Vec2f/3f/4f/4uc, Matrix44f): igIntMetaField's row wall.
   - `func_00114110`, igTextureAttr `vfunc8C`: hand-off alch1027 avoid list / row.
   - every 32-instruction function in these units is an igRef destructor copy or a template body.

What worked
- `!(a == 2 || a == 3)` gives MWCC's `addiu -2; sltiu at,2` range test; `!=`/`&&`, switch and an
  unsigned-cast subtraction don't.
- A multiply's operand order: a named local declared before the other operand's local, assigned
  after it (`int elementSize; unsigned int size = ...; elementSize = f();`).
- Block-top C89 declarations `unsigned int pixel; unsigned int swapped; int i;` in one branch of a
  two-loop body fixed a t0/t1 swap that the `for (int i...)` form gave.

Scripts: `build/alch463/apall.py UNIT BLOCKS NAMES...` (unit argument added), `apg.py` (set to
1911B0), `cands_range.py`, `docs1.py`.
Half-done: nothing uncommitted.
