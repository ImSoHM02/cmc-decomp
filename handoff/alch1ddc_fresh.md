# alchemy_1DDC30 fresh functions (after alch443)

alch437-alch441 took the bare functions of `cands_range.py alchemy/alchemy_1DDC30 0x1DDC30 0x238790 40 600`
largest first; alch443 put three more in guarded. Scripts and blocks: `build/alch443/` (`fam.py`,
`cands_range.py`, `ed1.py`-`ed3.py`, `docs1.py`; blocks `a1` (igVertexArrayHelper vfuncB0), `b1`/`b2`
(func_0020FE20), `c1`-`c3` (func_001FE5F0), `*g.txt` the guarded forms). Run try.sh, py and git as
separate plain commands; `tools/lane/try.py put` needs the venv python.

What worked (alch443)
- `$gp` float literals (0.017453292f, 0.01f) written as plain literals link to the target's words.
- igAnimationCombiner bone loops: alch437's vfunc40 is the template (`_animHierarchy->vfunc58()`,
  `_boneInfoListList->_data`); a `count > 0` guard where the target tests before a down-counting loop.
- When moving a struct above an earlier function, keep the function's prototype outside the guard.

Avoid
- Locals for call arguments to change load order: folded (vfuncB0) or worse (func_0020FE20: 41 to 51).

Open targets, in order
1. `func_00224930` (76); `func_0020AB40`, `func_00228DB0`, igTransformSequence1_5 `vfunc100` (72);
   `func_0022AB20`, igTraversal `apply`, igTransformSequence1_5 `vfunc90` (68); `func_001FCD90`,
   `func_00213700`, `func_00220BF0`, `func_0022B060` (64); then the 56-60 ones.
2. Need a rename first: igNode `vfunc78` (Fv placeholder; takes a1), igTransformSequence1_5 `vfuncEC`.
3. Guarded with rows: vfuncB0 (2 lines), func_001FE5F0 (one load), func_0020FE20 (41),
   func_001FCC20 (15), func_0022AA20 (10), func_002094E0.
Rows to read: igVertexArrayHelper `vfuncB0`, func_0020FE20, func_001FE5F0, func_001FCC20, func_0022AA20.
