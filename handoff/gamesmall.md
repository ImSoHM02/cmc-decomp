# gamesmall hand-off (gamesmall1, 2026-11-14)

Chain: the game's untried 30-100-instruction functions. List them with
`build/gamesmall1/cands_range.py game/UNIT 0 FFFFFFFF 30 100 --root WT`; read
`docs/matching-log.md` "## gamesmall1" and the gamesmall1 rows in `docs/hard-functions.md`.
Scripts in `build/gamesmall1/` (gamefresh30's set with the lane name fixed): `t.sh game/UNIT TAG`,
`guard.py`, `place.py`, `addrow.py`, `appendlog.py`.

Worked: unit-local structs with typed table fields (index load order); `(u32)obj + offset`
for an object-first `addu`. try.sh EXACT is against the objdiff base: confirm with the full
build before placing a body bare (func_0033DBE0 was not). Screen each asm for a `nop` before a join or loop-test label first (difference 33):
half of game_337FF0's small functions have one.

Open targets, in order:
1. game_33D360: `func_003401E0`, `func_003402E0`, `func_00340090`, `func_00340390` and the
   rest of its list (not looked at; `func_0033E930`, `func_0033FBD0` have the loop-test
   `nop`, `func_00340150` keeps 0xE000 in a register).
2. game_2A7270 (10), game_3A63C0 (7), game_3B8680 (6): not started.
3. game_337FF0 `func_0033AC60` (80, not tried): track virtuals at slot 0x20 take
   (f32, f32) plus a1 = 0; check track.h's `unk20` signature first.
4. Guarded rows: `func_0033C090` (argument-move tie, sched dump in the row) and
   `func_0033C2C0` (2 lines) are the closest.
5. `func_0033DBE0` (game_33D360): exact in the objdiff base, not when linked; start from its row.
Avoid: `func_00339030`/`func_003391A0` (self-inlined recursion), `func_0033C5F0`
(difference 22).
