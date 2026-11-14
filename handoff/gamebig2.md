# gamebig2 hand-off (2026-11-14)

Chain: the game's untried 256-600-instruction functions that `nopscan.py` finds clean of
difference 33. Read `docs/matching-log.md` "## gamebig2". Scripts in `build/gamebig2/` (gamemid1's
set, `R` set): `t.sh game/UNIT TAG`, `guard.py UNIT TAG FUNC ANCHOR [bare]`, `nopscan.py UNIT FUNC...`,
`docs_gb2.py` (this lane's docs).

Done (game_34A070, bare): func_0034B050, func_00351630, func_0034DFD0.

What worked: declaration order of locals for the colouring (each try moved registers as a block);
`s32` for a `u8` global used as an index and a test; a `u16` copy of a literal declared right
before its call for `ori; andi`; field spellings (`tmp.info`, `tmp.state`, `&actor->bits134`)
where the game addresses a stack actor sp-relative or does not cache `actor + 0x134`; a
module-local inline for repeated blocks with block-local `s32` values passed to it.

Open targets, in order (all nopscan-clean, no rows):
1. game_38C400 `func_00390F30` (376): leaf, 10-entry jump table (jtbl_00459910); the game reads info
   0x18 with `lbu` and 0x1A with `lh` (header: u16, u16: needs a unit view), `Actor_cardRecordId`
   per test, `UnkCardForm` byte 0x7 (index of game_3AC190's `UnkCardPair D_00423AC0[]`).
2. game_2A7270 `func_002A83A0` (384), game_341B00 `func_00342090` (412), `func_003471F0` (460).
3. game_3B1960 `func_003B1B10` (352): input steps on D_00486652, UnkPlayer unk24 nibbles.
4. game_2B2C00 `func_002B6590` (360), game_2C3500 `func_002C3740` (336, script step switch).
5. game_2BB7A0 `func_002BE740` (268): u64 entries of D_005033B8 read as 32-bit halves (ld + mask,
   dsrl32): likely a u64 bitfield; step switch with fallthrough (case 0..3, step++ then limit test).
6. game_337FF0 `func_00339940` (308): igRef smart pointers and dynamic casts; read the unit's
   matched igRef functions first.
Avoid: everything gamemid1/3/4 list; difference 33 (run nopscan first).
