# alchemy_1DDC30 fresh functions (after alch459)

Band: `cands_range.py alchemy/alchemy_1DDC30 0x1DDC30 0x238790 30 80`, largest first. Scripts and
blocks: `build/alch459/` (alch443/alch456 set plus `ed_*.py`, `docs*.py`; blocks `s1` func_00228DB0,
`t1` vfunc100, `u1` func_0022AB20, `w1` func_001FCD90, `x1` func_00213700). Run try.sh, py and git
as separate plain commands; `tools/lane/try.py put` needs the venv python.

Done: alch456 `func_00224930`, `func_0020AB40`; alch459 igTransformSequence1_5 `vfunc100`,
`func_0022AB20`, `func_001FCD90` (all exact).

What worked
- Write the body whole from the asm; declarations in the target's register order (first declared
  gets the highest register) fixed func_001FCD90 in one step.
- `bool` parameters where the target stores the argument byte straight (`int` gives `sltu`).
- A ternary `x = c ? a : b` where the target branches to the next instruction (`b` + delay slot).
- A cast written at each use instead of a typed local keeps the parameters' saved registers.

Avoid
- Locals for load order (a `functions` local for D_00473CB0 folded, no change).

Open targets, in order
1. `func_00220BF0`, `func_0022B060` (64); then the 56-60 ones from cands_range.
2. Guarded with rows: `func_00228DB0` (38 lines, one CSE'd load), `func_00213700` (5 lines).
3. Need a rename or ruling first: igTransformSequence1_5 `vfunc90` (takes an int: `Fv` to `Fi`),
   igTraversal `apply` (scratchpad `$sp` switch), igNode `vfunc78`, igTransformSequence1_5 `vfuncEC`.
4. Older guarded rows: vfuncB0, func_001FE5F0, func_0020FE20, func_001FCC20, func_0022AA20, func_002094E0.
Rows to read: func_00228DB0, func_00213700.
