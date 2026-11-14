# gamebig6 hand-off (2026-11-14)

Chain: the game's untried 256-600-instruction functions that `nopscan.py` finds clean of
difference 33. Read `docs/matching-log.md` "## gamebig6" and the `func_003543B0` row in
`docs/hard-functions.md`. Scripts in `build/gamebig6/` (gamemid1's set, `R` set): `t.sh game/UNIT
TAG`, `guard.py`, `place.py`, `nopscan.py`, `row.py`, `getblk.py`, plus `mkov.py UNIT TAG FUNC`
(writes `ov_TAG.c`, the unit with the block in place, for `tools/mwdump.py --src-override`),
`mvdecl.py` (one-off, done) and `applog.py`.

Done: game_353BD0 `func_003543B0` guarded at 14 diff (block `build/gamebig6/a3.txt`, row).
Only the exp store's schedule is left: the game's pre-allocation scheduler takes the call's
`qmove a0, s1` (height 2) before the info reload (height 29); see the row's next step.

What worked: `s32 code = (u16)(num + 30)` for a single `andi` before two compares; computing
the code before the 0xF0 write; `num = id / 5` placed after the last info store.
Avoid: moving local declarations in this function (no effect on anything).

Open targets, in order:
1. game_38C400 `func_00390F30` (376, nopscan clean, not written): the game hoists all info reads
   (`lbu` 0x18, `lhu` 0x16, `lh` 0x1A, `lbu` 0x1C) and `D_0041AB90[info->unk16]` byte 0x7 (give the
   unit's `UnkCardForm` a `u8` at 0x7 out of `pad4`) above the `blez`; switch on the 0x18 byte
   (10-entry jtbl_00459910, cases 1-5, 8, 9); the actor's 0x142 is read with `lhu` though the
   header says `s16`: needs a unit view. Each type test is `Actor_cardRecordId` (info and id
   cached across three expansions). Case 2's `unk168` arm adds `v` (not subtracts) after a
   `< 0` test: copy the game. The end stores `v` back to `actor->info->unk1A` (re-read).
2. `func_00359380` (game_353BD0, row): flag as a temporary created after `hi`.
3. handoff/gamebig2.md items 2-6 (if not taken by gamebig5).
