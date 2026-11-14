# alchemy_1DDC30 fresh functions (after alch460)

Band: `cands_range.py alchemy/alchemy_1DDC30 0x1DDC30 0x238790 30 80 --root WT`, largest first.
Scripts and blocks: `build/alch460/` (cands_range.py, fam.py; blocks a1-g1). Run try.sh, py and
git as separate plain commands; `tools/lane/try.py put` needs the venv python.

Done: alch460 `func_00220BF0`, `func_0022B060`, `func_0020B5F0`, `func_001FE500`,
`func_00203090`, `func_002097B0`, `func_00232640`, `func_0022D800` (all exact, 1900 bytes).

What worked
- Write the body whole from the asm; C89 declarations in the target's register order.
- A NULL default set before the branch (`matrix = NULL; ... if (top) matrix = &top->_m;`)
  where the target puts it in an early delay slot; a ternary put it after.
- `bool` for a flag set with `daddiu 1`; one shared `int i;` where two loops' registers swap.
- An `extern "C"` prototype above the function for a callee defined only under NON_MATCHING.

Open targets, in order
1. igCommonTraversal `vfunc58` (60; attr stack pop through func_00201EF0, look for a sibling),
   `func_00219930` (56), then the 32-48 ones from cands_range.
2. `func_00204BF0` (60): skipped, its family takes `char* object`; needs a class view first.
3. Guarded with rows: `func_00228DB0`, `func_00213700` (rows in hard-functions.md).
4. Rename or ruling first: igTransformSequence1_5 `vfunc90`/`vfuncEC`, igTraversal `apply`,
   igNode `vfunc78`.
