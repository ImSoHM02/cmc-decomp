# alchemy_1DDC30 hand-off (after alch394)
Scripts: `build/alch394/` (R set in apply.py, guard.py, regard.py, app.py, mkblk.py, gen68.py).
chkdiff.py CHK prints the differing lines of try.sh's `build/try/alchemy_1DDC30.chk`.
In the `.chk` ours is on the LEFT (function-relative addresses), the target on the RIGHT.
mkblk.py NAME FIRST LAST OUT turns source lines into a `//== NAME` block (for a guarded body).
Run try.sh, cp and git as separate plain commands (a chained sed/cat/try.sh line was refused).

alch394 (nothing linked; three guarded bodies improved or added, rows updated)
- igVertexArrayHelper `vfunc68` (0x22FB20): 21 -> 16 (block `build/alch394/h68d.txt`): one `dst`
  variable (`dst = newAttr->_numPrims; ... dst *= 3;`) and `k + first`. Left: `i = 0`/`dst *= 3`
  schedule around the `b`, and the five spilled locals' frame slots reversed. Past its cap: a
  mwdump of the spill-slot order first.
- igTransformSequence1_5 `vfunc54`, `vfunc60` (0x22E2D0), `vfunc68` (0x22DDF0): 12 diff each, all
  the same `list`/`last` s1/s5 swap at the uniform branch's `_animationDuration` load. vfunc60/68
  guarded from vfunc54's body (blocks s60a, s68a; gen68.py derives 68 from 60). Tried and failed:
  `last = first + _animationDuration` in both branches (12), once after the if/else (246), `list`
  before `last` (12), `last` before `end` (304). Next: a mwdump of the global CSE temp.
  The ping-pong `(int)cycles & 1` still waits for its ruling.

Open targets, in order
1. `func_00209FF0` (296 instructions; attr-stack top inline, data-stack pushes through
   func_0022AF20, func_00201A90; m2c draft in m2c/alchemy/alchemy_2078B0).
2. igMorphInstance `vfunc64` (0x220500, 300 instructions: positions then normals (flag bits 1/2)
   of `_privateBase` transformed through func_001DB7E0/func_001DB710, vertex-array locks by
   value; makes `_privateBase` from `_base` first). Read, not written.
3. `func_002239D0` (300), then the rest of `cands_range.py alchemy/alchemy_1DDC30 1DDC30 23DC20
   100 500`, smallest first.
4. `func_0021E480` (row, 87).

Skip: the brief's Skip list; igTransformSequence1_5 `vfuncE0` (slot signature, proposed-names
alch394 entry); every function with a hard-functions row.
Rows to read: igVertexArrayHelper vfunc68; igTransformSequence1_5 vfunc54 and its vfunc60/68 row.
