# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Size list: `remain.py`
(copy the .py/.txt tools from worker_tools/alch340 or alch337; set R in apply.py and guard.py).
PS2 layer 23DC20..261EF0 is out.

alch340 (log "## alch340"): nothing linked; two guarded drafts improved or added.
- func_001D43A0: `igVec3f& min = box->_min; igVec3f& max = box->_max;` used throughout gives the
  target's frame 0xD0 and saved-register count: 63 diff (was 199). Left: the target holds the box in
  s0 and `&_min.y`/`&_min.z` in s1/s2 (only the empty-box stores use them). Reference-parameter
  inlines on `box->_min` (fill, copy, empty) give no pointers. Next: float references (ruling) or
  the body as an igAABox method (rename batch). Variants: build/alch340/gen43*.py, put43.py.
- func_001A3C90 (igImage tile copy, 916 bytes): new guarded draft, 155 diff at the target's size
  (229 instructions). Levers: switch cased 4, 8, 16, 32; `src` declared after the tile counts (fixes
  t0/a3/a2/v1); row pointers per y in cases 8/16/32. Left: saved-register assignment (target: x0 s0,
  tile s1, width t4) and which value the 32-bit case spills (target: lowRow to the stack, the
  high-half address via sq). Swapping highRow/lowRow or a rowStart local: no gain (155, 163).

Open targets, in order
1. igPsx2VisualContext::vfunc1B4 (215): not started, no row.
2. func_001DC8D0 (213, colour pack, 7-case jtbl): find the initialiser of D_004373E0/F0 first.
3. func_001A3C90 and func_001D43A0: their rows' next steps.
4. func_001C7750 (guarded; row), func_001B6630 (row).
igVertexArray2Helper::vfuncD8 is a slot-signature gap (proposed-names): skip until renamed.

What worked
- Reference locals to a parameter's members for frame/saved-register count (func_001D43A0).
- Earlier: the struct-member format word; scoped `for (int v ...)` counters; reference-parameter
  inlines; shared case bodies; reverse compare order for sparse switches.

Avoid: heredocs, `python -`, shell chains, `sed` with a variable in a worktree command (refused).
Skip: as alch319's hand-off and the alch322..340 brief Skip lists.
Rows to read: func_001D43A0, func_001A3C90 in docs/hard-functions.md.
