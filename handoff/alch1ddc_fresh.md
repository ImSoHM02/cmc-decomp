# alchemy_1DDC30 fresh functions (after alch441)

alch437, alch439 and alch441 took the bare functions of `cands_range.py alchemy/alchemy_1DDC30
0x1DDC30 0x238790 40 600` largest first. Scripts and blocks: `build/alch441/` (`fam.py`,
`cands_range.py`, `docs3.py`-`docs5.py` for the doc edits, blocks `a1` (func_002138D0), `b1`-`b7`
(func_001FCC20), `c1` (func_0020BB60), `d1` (igSorter vfunc58)). Run try.sh, py and git as separate plain commands;
`tools/lane/try.py put UNIT BLOCKS` needs the venv python (rabbitizer).

What worked (alch441)
- A static meta-field registration: `igRef<igObjectRefMetaField> field(factory(pool), igTakeOver)`
  (the target's field in a stack slot, released at the end), the igStringRef argument from a char
  array, the class's registered check written out (func_002138D0).
- igLongTimer::vfunc54's seconds expression as a call argument; `igRef<igNode> child(call)` for a
  counted local (func_0020BB60).
- func_001FCC20: an `animation` local set before the inner loop took it from 40 to 15 diff lines.

Avoid
- Declaration order for func_001FCC20's `transitions` (no effect; see its row).
- The inlined list append where the target colours the list below the count (func_002094E0,
  func_0022AA20).

Open targets, in order
1. igVertexArrayHelper `vfuncB0` (84); `func_0020FE20`, igNode `vfunc78` (80);
   then the 40-80 group of alch441's brief (`func_001FE5F0`, `func_00224930`, ...).
2. Skipped, need a decision first: igTransformSequence1_5 `vfuncEC` (Fv placeholder: rename),
   `func_002028B0` (a .rodata zero `D_003F6740` read in its loop: data placement).
3. `func_0022AA20` (10 diffs): mwdump the append, then apply to `func_002094E0`;
   `func_001FCC20` (15): dump b4's `transitions`.
4. `func_002277B0`, `func_00213190`: only with ruling alch439's inline members.
Rows to read: func_001FCC20, func_0022AA20, func_002094E0, func_002277B0, func_00213190.
