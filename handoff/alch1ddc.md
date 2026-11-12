# alchemy_1DDC30 hand-off (after alch414)
Scripts: `build/alch414/` (R set in apply.py, guard.py, mkblk.py; reguard.py, fam.py not set).
`opdiff.py CHK` aligns a try.sh `.chk` by opcode and prints only the non-equal runs (registers
ignored), which is what to read on a 600-instruction body. Variant scripts `ed*.py` show the
pattern: a python edit of a block file into a new block, then try.sh.

alch414
- `func_001FCE90` (2504 bytes, igAnimationCombiner state update) guarded at 475 diff
  (block `build/alch414/ce90f.blk`; row). Structure and registers right.
- Lever: one function-level `igAnimationState* state;` for all four loops fixed every
  s-register (mwdump: the block-local loop-2 state was coloured before the arguments).
- Left: the target loads `_animationStartTime` (4 sites), the transition time and the blend
  before a runtime call (`__fixsfdi`/`__muldi3`/`__floatdisf`); ours after. Locals, inline
  arguments, operand order, `+=` and a function-level `startTime` are all propagated back.
- Avoid: two stores (`_timeBias = start; _timeBias -= ...`): 584 diff, both stores kept.

Open targets, in order
1. igSorter `vfunc54`, `func_00203AC0`, `func_0020CCA0`, `func_002218E0`, `func_0020EF40`,
   `func_002239D0`; then cands_range 500-1200.
2. `func_001FCE90`: mwdump `--stage after-code-selection` of the call blocks (why the
   target's load is not propagated past the helper call).
3. `func_00208140` and `func_002082C0`: both want an mwdump of the vreg numbering.

Skip: the brief's Skip list; every function with a hard-functions row.
Rows to read: func_001FCE90 (alch414); func_00208140 (alch412); func_002082C0 (alch342, alch412).
