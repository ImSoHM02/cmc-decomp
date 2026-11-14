# gamebig10 hand-off (2026-11-14)

Chain: the game's untried 256-600-instruction functions that `nopscan.py` finds clean of
difference 33. Read `docs/matching-log.md` "## gamebig10" and the `func_003835B0` row in
`docs/hard-functions.md`. Scripts in `build/gamebig10/` (gamemid1's set, `R` set): `t.sh game/UNIT
TAG`, `guard.py`, `row.py`, `delrow.py`, `nopscan.py`, plus `mkscr.py UNIT TAG FUNC` (writes
`build/gamebig10/scr.c`, the unit with one block in, for `tools/mwdump.py --src-override`).

Done: game_37E970 `func_003835B0` guarded at 67 diff (equiv_check and behav_check OK). Blocks:
`a3.txt` (57 diff, folds the cost offset: equiv_check WARN), `a10.txt` (the committed one, with
the `Card_row` inline that needs a ruling).

What worked on `func_003835B0`: the step `switch` like `func_00382FD0`; the arg test as
`(op[0] != 0 || bit1 != 1) && op[0] - 1U >= 3`; the inner selection as an `if` chain 3/2/else;
a block-local `s16 left` per arm for the game's `lh` reads; `&D_0041AB90[id]` through an inline
so the +8 stays at the load (every game read of D_0041AB90 does that).
Avoid: `switch (op[0])` (compares 2 first), `!(a || b)` (gives `sltiu v0` not a branch),
reordering the actor/panel declarations or assignments (no register change), writing the
cost operand first (`-cost + points`: same order, so the scheduler decides it, not the tree).

Open targets, in order:
1. `func_003835B0` (row): the `--sched` dump (`build/gamebig10/sched.txt`) shows the points
   chain (created first, taller) scheduled before the cost chain; the game reads the cost
   first. Find a source order that code-selects the cost first, then the colouring (actor s1,
   panel s3; op[0] in a2 with 3/2 in a1/a0 reused as the tier constants).
2. game_37E970 `func_00384FC0` (396): nopscan clean, m2c read only; a step switch with
   fall-through cases 2-4, virtual calls at `unkA4->unk24`, actor links at 0x124/0x128.
3. game_37E970 `func_0037FD70` (1016), then handoff/gamebig7.md items 2-3.
