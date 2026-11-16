# types12 hand-off (2026-11-17)

Branch worktree-agent-types12. Details: docs/matching-log.md "## types12 (2026-11-17)".

Done: `UnkColor` lives in include/game/color.h (track.h includes it); `UnkTrack::color` is
`UnkColor`; guarded `func_00360D70` copies the struct again (97.8%). `UnkWorldPos`
(include/game/worldpos.h): `func_002C26B0` is `__ct__11UnkWorldPosFRC11UnkWorldPos`
(symbol_addrs.txt), defined in game_2BFB00; `func_002C25C0` exact with the class. Other units
(2CB350, 2D2310, 35A5E0, 3A63C0, 2E7D50) call the constructor's symbol through `extern "C"`
declarations (provisional, `__ct__8UnkStageFv` precedent; needs a ruling).

Open, in order:
1. game_2E7D50: rename `func_002F0080` -> `__ct__12UnkPlacementFRC12UnkPlacement` and
   `func_002EFEC0` -> `__ct__14UnkPlacementExFRC14UnkPlacementEx` (docs/proposed-names.md), then
   write them as implicit copy constructors (members `a`, `c`, `v0`, `v1` as `UnkWorldPos`; `b`'s
   class copy is `func_002F00E0`, UnkFloat12's `func_002F0010`). Scratch build/types12/pl.c
   shows UnkPlacement's implicit copy has func_002F0080's exact sequence.
2. game_2BFB00 `func_002C24B0`: the caller copies the actor position and passes the copy
   constructor's `$v0` to 25C0, but 25C0's exact body takes `igVec4f *`. Rejected in scratch:
   `const UnkWorldPos &` parameter (vt3.c, no copy), named copy of a by-value parameter (vt4.c,
   two constructor calls). Next: `UnkWorldPos : igVec4f` with a temporary, or an inline accessor
   returning `UnkWorldPos` (row in hard-functions.md).
3. Callers still on the symbol: game_3A63C0 `func_003AAF40` (exact), game_2D2310, game_35A5E0,
   game_2CB350 drafts: write `UnkWorldPos pos; ...; func_002C2630(board, pos)` when their lanes
   allow; check stack slots.
4. `func_00360D70` 12 diff: colour (byte 0x40 loaded last in the game); row in hard-functions.md.

Avoid: placement new for the member copies (adds null checks, build/types12/pn.c).

Scripts: build/types12/chk.sh UNIT... (delete build/expected/game/UNIT.o after a rename and
rebuild it with ninja before the report), fz.py REPORT FUNC..., ed1.py/ed2.py (edits done),
x35.txt (try.sh block for func_00360D70).
