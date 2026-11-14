# gamesmall hand-off (gamesmall4, 2026-11-14)

Chain: the game's untried 30-100-instruction functions. List them with
`build/gamesmall4/cands_range.py game/UNIT 0 FFFFFFFF 30 100 --root WT`, then screen them with
`build/gamesmall4/nopscan.py UNIT FUNC...` (a `nop` outside a delay slot: difference 33).
Read `docs/matching-log.md` "## gamesmall4" and "## gamesmall3".
Scripts in `build/gamesmall4/`: `t.sh game/UNIT TAG`, `place.py UNIT TAG FUNC` (it takes the
rest of the blocks file: one function per file, or fix the source by hand), `getblk.py`.

Worked: look for the unit's matched twin first (func_002F4FD0 for func_002F5050, the copy
functions around func_002EFEC0); POD sub-structs for all-loads-then-stores copy groups;
stores the game keeps in order after other accesses of one global may be fields of that
global's struct (D_00493370's 0x18 and 0x28); a pointer local for an `instantiateFromPool`
result that the game does not re-read.

Open targets, in order:
1. game_2E7D50 func_002F5050 (guarded, row): byte copies' order.
2. game_2E7D50 func_002F2640 and game_2B2C00 func_002B5F50, func_002B63C0: nopscan flags them.
3. game_2C3500 func_002C50E0, func_002C7200; game_2A7270 func_002AA4B0 (not looked at).
4. game_373860 func_00373C20 (UnkKeyItem init: the inline constructors behind the double
   store at 0x94 and the 0xB0 block first).
5. cands_range on game_3B1960, game_3AC190, game_3239B0 and the other 1-3-candidate units.
Skipped (difference 33 by nopscan): all four of game_2FC0B0 and game_39B9F0.
Avoid: difference 33 list in the log sections; func_003BA2D0 (difference 15).
