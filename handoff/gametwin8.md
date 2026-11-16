# gametwin8 hand-off

Chain: guarded game drafts with a matched twin close by (build/similar_index.txt). Rows end
with a `gametwin8` note.

Exact (bare): `func_0032E030`, `func_003330F0`, `func_002D9120` (rows in hard-functions-done.md).

What worked: copy the twin's C first. A pointer walk (`actor++`) for `func_0032E030`; `inline`
on the callee's definition when the game inlines it into a later caller (`func_00332E20`,
precedent `func_002FEB30`); `s32 v = (u8)bitfield` for `andi 0xFF` + `slti`. Check each local
prototype against the callee's definition (`func_0032E000` was `u8` here, `s32` there).

Open, closest first (all colour):
1. `func_002D2170` (14): `mode`/`owner` s2/s0 swapped; try an if/else chain for the switch.
2. `func_002FEC40` (12): inlined `func_002FEB30`; colouring dump next.
3. `func_002FF0F0` (13): the `id` webs; colouring dump next.
4. `func_0032E9E0` (9), `func_00376870` (7): rows list what failed.

Report-only: `func_00309F50` looks split one function late (it inlines game_300F70's
`func_00309DE0`); `func_002AFAA0` wants an `s32 arg` parameter (caller in game_2C3500 declares
`u16`), leaving only the switch bias.

Skipped (compiler differences 1/9/19/20, flag family, dumped): see `## gametwin8` in
docs/matching-log.md.

Scripts: build/gametwin8/ (t.sh, getblk.py, putbody.py, unguard.py, rownote.py, mvrow.py,
chk.sh, sw.py, docs1.py). rownote.py re-applies all of notes.txt: overwrite it before each run.
