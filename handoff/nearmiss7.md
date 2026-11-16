# nearmiss7 hand-off

Chain: guarded game drafts at 95.0-96.0% under -al3. Each target's row in docs/hard-functions.md
ends with a `nearmiss7` note; read it before trying anything.

Exact (bare): `func_002D03E0`, `func_002D1130` (game_2CF6A0), `func_0032C5D0` (game_32B1C0).
Lever that paid most: copy the loop shape of a sibling opcode already exact in the same unit
(`func_002D1CF0` for `func_002D03E0`, 61 -> 0 in one try). `func_002D2170` (same row, not in
this lane's list) should get the same shape first.

Open, closest first:
1. `func_002E1680` (2, sched): `u32 base` local kept; the attacker `subu` and the `lw` of
   `D_004FE0E0` swapped. declsweep found no order; next a dump (`--sched`) of that tie.
2. `func_003AE500` (4, slot): the `bgez` slot takes the target's first instruction; the game's
   block starts with the `sll` of the id. Shared inline `UnkPanelList_entry`.
3. `func_002B0210` (5), `func_003A4A80` (15), `func_002B3840` (15): rows list what was tried.
4. `func_003BBA50` (15): end loads `D_00509790` before `D_00509788`; the game the reverse.
5. `func_00349960` (26): the game reuses width's register for the right edge; a `right` local
   and reassigning `width` both give a new register.
6. `func_003AD980` (53, colour): game never uses `a0`/`a1` in the loop; find out why first.
7. `func_003B40A0` (64): one `lbu` of the item byte for present and sub in the game.
Walls, re-measured only: `func_002FCE80`/`func_002FCDD0` (difference 15 only), `func_00357A50`
(33b), `func_003D3C80`/`func_003D48A0`/`func_003D4790`, `func_00371350`, `func_0032DBD0`
(compiler), `func_002E1860` (9, see its long row).

Scripts: build/nearmiss7/ (t.sh, getblk.py, putbody.py, unguard.py, rownote.py, mvrow.py, and
chk.sh UNIT FUNC ... which runs equiv_check and behav_check; rebuild the objdiff objects first).
rownote.py re-applies everything in notes.txt: overwrite notes.txt before each run.
