# alchemy_1DDC30, functions under 500 instructions (after alch418)
Scripts: `build/alch418/` (R set in apply.py, guard.py, mkblk.py, fam.py; mkv*.py, proto.py and
mvinl.py made the 208A10 variants; docs1.py/docs2.py wrote the docs). Run try.sh, cp, py and git
as separate plain commands. cands_range counts instructions (bytes = 4x).

alch418
- `func_00208A10` (1616 bytes, igTransform's common-traversal push) guarded at 21 diff (row),
  registers only. `manager = traversal->_attrStack;` (operator T*()) took it from 116 to 21
  against `._ptr`. The 21: the push's `index` and the inline push's `count` swap s2/s5 in each of
  the three cases. Same with the inline `manager->push(attr)`; worse with `index` declared
  early (49/135) or `stack` reused (42). Same reversal as `func_0020B1A0`: both want an mwdump.
- `func_0020C600` shares only the opening (vfunc94 with the traversal's time, `_target`,
  manager): its case 0 builds an igCompiledTransform record (traversal 0x1D8/0x1EC/0x204), not a
  pooled push; not started.

Open targets, in order
1. `func_002281E0` (0x150 frame, fp, many spills: long), igVertexArrayHelper `vfunc8C`,
   `func_00205030`, igAnimationCombiner `vfunc58`, `func_00203400`, `vfunc70`, `func_002234B0`,
   `func_002253A0`, `func_0020C600`, `vfunc98`, `func_0020EA50` (identity built twice into one
   frame matrix, then an igGroup), `func_00218DD0`, `func_00224CF0`.
2. `func_00223E80` waits for `func_002239D0` (skipped, data placement): its args are untyped.
3. mwdump for `func_00208A10`/`func_0020B1A0`/`func_00225DF0` (inline push numbering).

Skip: the brief's Skip list; every function with a hard-functions row.
Rows to read: func_00208A10 (alch418), func_0020B1A0, func_00225DF0 (alch415).
