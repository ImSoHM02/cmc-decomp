# alchemy_1DDC30 hand-off (after alch357)
Scripts: `build/alch357/` (apply.py, guard.py with R set to alch357's worktree; log_b.py, mkclr.py,
mkov.py, twinfind.py as alch354's, R not reset). Copy the .py files, then set R with the Edit tool.
The worktree guard refuses heredocs into scripts and `printf >>` appends: write block files and
doc edits with the Write/Edit tools.

Guarded in alch357 (rows in docs/hard-functions.md)
- igActor vfunc8C (624 bytes): 47 diff, all s-register colouring. The hierarchy update is a
  `static inline` helper with an early `return` (asks for a ruling: inline helper in place of a
  goto); igRef `operator->` is not inlined inside the helper, so it reads `._ptr`.
  `if (count == 0 && !force) false; else true;` gives the target's store layout.
- func_0021ED20 (696 bytes, `UnkLodGroup`): 38 diff, integer code exact; only the hysteresis FP
  (`mula.s h,h` + `msub.s`/`madd.s (2h)*sqrt`) is left. The draft's minus case does not fuse at
  all and its plus case fuses the other way; operand order, `+=` and a negated product made no
  difference. Needs a 3.0b52 `msub.s` precedent or a dump.

Avoid: more spelling tries on those two without a dump (5 and 3 tries spent).

Blocked (unchanged): func_002196D0 and func_0021CA90 wait for the
func_0011A840 -> igStringObj::instantiateFromPool rename.

Skip (not C-ready): func_00207370 and func_0022A750 (data placement), func_00212EC0 (VU0
`.word` ops), func_00202500 (log only), func_0022D270 (log only).

Open targets, in order (cands_range 100-256, smallest first, minus skips)
1. vfunc60__17igShaderProcessor (196; attr-stack push/pop per pass, deep).
2. func_002014D0 (200; light attr push via the findSorted inline that func_002018D0's row covers).
3. vfunc54__19igVertexArrayHelperFii (208), then the 216+ list.
4. func_00220EE0, igActor vfunc8C, func_0021ED20 (rows: mwdump of colouring / FP).

Rows to read: igActor vfunc8C, func_0021ED20, func_00220EE0, func_002018D0.
