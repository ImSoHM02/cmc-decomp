# alchemy_1DDC30 fresh functions (after alch439)

alch437 and alch439 took the bare functions of `cands_range.py alchemy/alchemy_1DDC30 0x1DDC30
0x238790 40 600` largest first. Scripts: `build/alch437/` (`cands_range.py`, `fam.py`); alch439's
blocks in `build/alch439/` (`a2.txt`, `b2x.txt`, `b3x.txt` exact; `c1.txt`/`c2.txt`, `d1.txt`/`d2.txt`
the rows' tries). Run try.sh, py and git as separate plain commands; `tools/lane/try.py put UNIT
BLOCKS` puts a block in (`#nm` second line: guarded).

What worked (alch439)
- A component compare the target reads again from memory: `(*v)[k]` (igVec3f::operator[]) where
  `v->x` was CSE'd with an earlier copy (func_00212650).
- `igTakeReference()` where the target stores a zero byte for the tag; igVec3f arrays filled with
  `set` (a braced float table becomes a .rodata copy loop) (func_00224B80).
- A switch whose cases each set `result` first, then `if (!query) { ... }` (func_00221680).

Avoid
- The inlined list append where the target colours the list below the count (func_002094E0,
  func_0022AA20).
- func_002277B0 and func_00213190: rows written; both look like inline members the headers
  lack (an igBitMask bit setter, an attr-stack top getter). Try them only with that idea.

Open targets, in order
1. `func_002138D0` (meta-field registration with a static, stack-spilled field: look for a
   sibling first), `func_001FCC20` (flag-heavy loop nest), `func_0020BB60`,
   igTransformSequence1_5 `vfuncEC` (88); `func_002028B0`, igSorter `vfunc58`,
   igVertexArrayHelper `vfuncB0` (84); then the 80 and 40-80 groups of the brief.
2. `func_0022AA20` (10 diffs): mwdump the append, then apply to `func_002094E0`.

Rows to read: func_0022AA20, func_002094E0, func_002277B0, func_00213190.
