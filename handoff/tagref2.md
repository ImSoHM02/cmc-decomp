# tagref2 hand-off

Open targets, in order:
1. `func_0021CA90` (alchemy_1DDC30): 2 lines, the igFile and result tag bytes swapped (0x4C/0x50). The result's tag must be an inline's own temporary made after igNewRef's; that needs an `igRef::instantiate` that makes its own tag (header change, ask the orchestrator first).
2. `func_00201A90` / `func_00201D50` (alchemy_1DDC30): s0/s2 colouring; `stack` must be numbered after the push inline's `count`. Tried this lane: no `stack` local (51, reload). Rows 871 and 590.
3. `func_00203400`: 3 lines, the spilled bool parameter's home (0xA0 vs 0xAF); igNewRef makes it worse, keep the written-out tags.

What worked: a member read into a named local before a bit test moves the `and` to the shift's register (init exact). igNewRef plus `instantiate(NULL, igTakeReference())` fixed CA90's frame.
Avoid: igNewRef at 0x203400, 0x20CCA0, 0x21E480, 0x188020 (no gain, rows say so).
Scripts: `build/tagref2/` (t.sh UNIT TAG, pc.sh, getblk.py, setrow.py, mvrow.py, addnote.py KEY TEXT).
Rows: `grep -n "func_0021CA90\|| \`func_00201A90\` (" docs/hard-functions.md`; `## tagref2` in docs/matching-log.md.
