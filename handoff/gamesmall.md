# gamesmall hand-off (gamesmall5, 2026-11-14)

Chain: the game's untried 30-100-instruction functions. List them with
`build/gamesmall5/cands_range.py game/UNIT 0 FFFFFFFF 30 100 --root WT`, then screen them with
`build/gamesmall5/nopscan.py UNIT FUNC...` (a `nop` outside a delay slot: difference 33).
Read `docs/matching-log.md` "## gamesmall5" and "## gamesmall4".
Scripts in `build/gamesmall5/`: `t.sh game/UNIT TAG`, `place.py UNIT TAG FUNC` (one function per
blocks file; a block may hold its own `#ifdef NON_MATCHING ... #else INCLUDE_ASM #endif`),
`addrow.py ROWFILE` (adds a hard-functions row after the last game row).

Worked: operand `or`s written in the game's operand order (`op[1] << 8 | op[0]`); declaration order
of the operand locals for s1/s2 and for the op-before-item load order; module-local inline reset
helpers for a double store (func_00373C20's transform at 0x60); the matched twin first
(func_002C4800 for func_003AE7C0). Including `alchemy/igVisualContext.h` in a game unit can clash
with a unit's own Alchemy prototypes (func_0015F5D0): use the header's.

Open targets, in order:
1. game_3B1960 func_003B2090 (guarded, row): the actor index's scheduling; a dump is described.
2. game_2E7D50 func_002F5050 (guarded, row): the byte copies keep a store-to-load dependency.
3. game_2C3500 func_002C50E0: known difference 20 on op[5] (`dsll32`/`dsrl32 0`); a test case
   for difference 20 if a lane looks for a spelling.
4. Other units' 30-100 candidates (cands_range on units not yet listed in the log sections).
Skipped: difference 11 (`this` in a stack slot): func_003B02E0, func_002B28F0; difference 16:
func_003B21F0; nopscan (difference 33): all of game_3D6B00, game_2B7750, game_38C400, game_3239B0,
game_341B00, game_300F70, game_353BD0 candidates, and func_003B79E0.
Avoid: difference 33 list in the log sections; func_003BA2D0 (difference 15).
