# alch239 hand-off (Alchemy volume, smallest unwritten first)

List: `py -3 build/alch239/cands2.py 40` from the worktree root (copy the script from this
branch's `build/alch239/` if it is gone; it is game76's cands.py pointed at `src/alchemy/`,
skipping the PS2 layer `alchemy_23DC20`..`alchemy_261EF0` and template members, `<` in the label).
After this lane: about 46 under 20 instructions, about 253 under 40.

Done (alchemy_1169E0, exact, unguarded): func_0013FE00, func_0014DF40, func_00145180,
func_001451D0, func_00145200, func_00145220, func_00145270, func_00145290, func_001452E0,
func_00145300. Exact but guarded (vtable without an address): getMeta__6igFileFv,
getMeta__12igMemoryFileFv.

What worked
- Batch several small functions in one `try.sh` block file, then `--keep`, gates once, and one
  `unguard_loop.sh UNIT REPORT --only A B C ...` run (it takes many names).
- Bit-field setters: `(kind << s) | (flags & ~(3 << s))` (other order swaps the `or` operands).

Open targets, in order (all alchemy_1169E0 unless noted)
1. func_00163A30 / func_00163A40 (`p->_x08->_count`, `p->_x0C->_data[i]`; called from
   alchemy_1DDC30 func_002196D0 with `_Meta__11igIntObject` nearby: find the class first);
   func_0021CE00 (1DDC30) is the same shape at 0x74.
2. func_0015BEE0 (`p->_x0C->_x08`), func_0016BFD0 (`func_0014F610(p->_x10)`),
   func_0018CAD0 (returns `D_0046FAE8`: probably an unnamed class's getMeta, check the vtables
   data), func_00186A40/50 (virtual tail calls through slots 0x10/0x20), func_0016B000
   (argument swap tail call to func_0016B0C0), func_0010FC50 (1027D0, `func_00161F10(p->_x0C)`).
3. alchemy_238790 func_0023DA10/20/30 (tail jumps), 1911B0 func_001C4FA0 (`a[i + 0x21C]` byte).
Avoid: `__as__7igVec*` operator= copies and vfunc58/64 of igObjectDirEntry (weak or odd copies);
the 4-word `vfunc58__..TObjectList<..>` getters are template members (excluded).
Rows: none written by this lane.
