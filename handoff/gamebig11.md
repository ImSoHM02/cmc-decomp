# gamebig11 hand-off (2026-11-14)

Chain: the game's untried 256-600-instruction functions that `nopscan.py` finds clean of
difference 33. Read `docs/matching-log.md` "## gamebig11". Scripts in `build/gamebig11/`
(gamemid1's set, `R` set): `t.sh game/UNIT TAG`, `place.py`, `nopscan.py`, `guard.py`, `row.py`.

Done: game_337FF0 `func_00339940` (bare, exact). `UnkActor2` now has `igRef` fields at 0xDC
(`attrs`, igOverrideAttrSet) and 0xE0 (`material`).

What worked: `ref._ptr` as a call argument where the game loads that argument first (the igRef
conversion makes 2.3 load it after the plain one); a block-local meta copy before an inline cast
call; a unit cast helper naming `D_00503338` for the game's relocation; `if ((p = ref._ptr) != NULL)`
for a named-vreg colouring swap (needs a ruling, game105's lever outside a loop).

Open targets, in order:
1. game_2BB7A0 `func_002BE740` (268): draft `build/gamebig11/b1.txt` (not committed; 216 diff
   lines, 266 vs 267). Facts: slots are plain `u64` (`D_005033B8` rows of 35); stores are
   `((u64)(u32)r & 0xFFFFFFFF) << 32 | 0xFFFFFFFF`, reads `(s32)(x >> 32 & 0xFFFFFFFF)` and
   `(s32)(x & 0xFFFFFFFF)` (these spellings give the game's dsll32/dsrl32 + and); func_0036C930's
   key is `(table << 16 | index) & 0x7FFFFFFF` (the dsll32 1/dsrl32 1). Still wrong: the game
   computes `op[5] & 0xF` before the `step <= 0` branch without an `andi 0xFF` re-mask (b1's
   `u8 steps` adds one; `s32 steps` in b2 made it worse elsewhere), passes `index` re-masked
   to func_002B16C0 (`s32 index = (u16)...` then u16 params), and case 2 keeps
   `D_004877F0->current` in s5 and `slot * 8` in s6 across the call (our frame lacks s6:
   0x70 vs 0x80). Next: try `u16 cur` and a `u64 *entry` row pointer per case, then the masks.
2. game_2C3500 `func_002C3740` (336) and game_341B00 `func_003471F0` (460): untouched,
   see handoff/gamebig8.md for their notes.
Avoid: everything gamemid1/3/4 list; difference 33 (run nopscan first); difference 24 bodies.
