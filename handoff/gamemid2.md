# gamemid2 hand-off (gamemid2, 2026-11-14)

Chain: the game's untried 100-256-instruction functions, units game_37E970, game_39B9F0,
game_2FC0B0, game_3239B0, game_3B8680, game_353BD0, game_3A63C0. Screened with
`build/gamemid2/nopscan.py`: only func_003259B0 (unrolled by 8, difference 16: skipped),
func_002FCF60, func_00300B60, func_003A6150, func_00383C10, func_00358790, func_003ABCB0 pass;
every other band function in these units is NOP33-flagged.

Done (all guarded, rows in docs/hard-functions.md, equiv_check and behav_check OK):
1. game_3A63C0 `func_003ABCB0`: try.sh EXACT (base and full build), but the full build after
   `configure.py --split` differed from 0x3ABCB0 (876 bytes). Put back guarded; find out why
   (the @head now sits just before the function, try.sh puts it after the includes; compare
   both placements in the full build). Body is build/gamemid2/c2.txt.
2. game_2FC0B0 `func_00300B60` (2 lines) and `func_002FCF60` (4 lines): the first call after a
   block start sets `a1 = 0x8010` before `a0 = 1` in the game. A `--sched` dump of both.
3. game_37E970 `func_00383C10` (4 lines, s1/s2 colouring of case 2's `data`/`off`).
4. game_353BD0 `func_00358790` (12 lines, id colouring; twin of game_34A070 `func_00353810`).
5. game_39B9F0 `func_003A6150` (7 lines, the shared 0.0f FPR, as game_2C3500 `func_002C7CD0`).

Levers that worked: the unit twin first (game_2CB350 for `refC0 = func_00367E90(...)`,
game_34A070 for the stack actor, game_2C3500 for the track/link block); `D_0048FDE0.cards[(u8)slot].x`
written inline each time (a `card` pointer held the record base, the game the field address);
`tmp.info->` before the call and `copy->` after; a late `dst = global;` for memcpy's load order.
Avoid: unit prototypes `s32 f(void)` must get the real parameters (extern "C").
Scripts: build/gamemid2/guard2.py UNIT TAG FUNC [bare] (head placed just before the function).
