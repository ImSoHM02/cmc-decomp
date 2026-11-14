# gamebig5 hand-off (2026-11-14)

Chain: the game's untried 256-600-instruction functions that `nopscan.py` finds clean of
difference 33. Read `docs/matching-log.md` "## gamebig5". Scripts in `build/gamebig5/` (gamemid1's
set, `R` set): `t.sh game/UNIT TAG`, `guard.py UNIT TAG FUNC ANCHOR [bare]`, `ov.py` (as guard.py,
writes `build/gamebig5/ov.c` for `tools/mwdump.py --src-override`), `nopscan.py`, `row.py`,
`docs_gb5.py`.

Done: game_341B00 `func_00342090` (bare, exact). game_2A7270 `func_002A83A0` guarded, 13 lines of
scheduling (row in docs/hard-functions.md; the draft is `build/gamebig5/b3.txt` there).

What worked: `u8` locals tested as `x != 0` / `x == 0` where the game masks again at each test;
an `info` local assigned right before each block that reads one byte twice (value CSE needs a
local base); a `(u32)` cast on a byte pointer to order a sum's loads; a `const T &` prototype for
an `extern "C"` callee so each temporary gets its own stack slot.

Open targets, in order (nopscan-clean, no rows):
1. game_341B00 `func_003471F0` (460): `Actor_cardRecordId` 4 times (include/game/actor.h), then a
   `switch` on the record id: about 150 ids in a `beq` chain into 7 arms that call
   `func_0030B290(text, 0x4284 or 0x4285, value)`. Keep the case order the chain shows.
2. game_3B1960 `func_003B1B10` (352): input steps on D_00486652, UnkPlayer unk24 nibbles.
3. game_2B2C00 `func_002B6590` (360), game_2C3500 `func_002C3740` (336, script step switch).
4. game_2BB7A0 `func_002BE740` (268): u64 entries of D_005033B8 read as 32-bit halves.
5. game_337FF0 `func_00339940` (308): igRef smart pointers and dynamic casts.
Avoid: everything gamemid1/3/4 list; difference 33 (run nopscan first).
