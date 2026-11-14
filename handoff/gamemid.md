# gamemid hand-off (gamemid1, 2026-11-14)

Chain: the game's untried 100-256-instruction functions. List with
`build/gamemid1/cands_range.py game/UNIT 0 FFFFFFFF 100 256 --root WT`, screen with
`build/gamemid1/nopscan.py UNIT FUNC...` (difference 33), skip what it flags.
Read `docs/matching-log.md` "## gamemid1". Scripts in `build/gamemid1/`: `t.sh game/UNIT TAG`,
`guard.py UNIT TAG FUNC ANCHOR [bare]` (puts a blocks file's body guarded, or bare, and its @head
before the line ANCHOR), `row.py FILE` / `delrow.py KEY` (hard-functions rows, UTF-8).

Worked (game_34A070, five exact): the unit's matched twin first (func_0034DD40's stack actor
`UnkActorTemp34A`, then each new one from the last); `tmp.info->` against `copy->info->` spellings
as the game reloads; late assignment of the actor pointer; `f32 pos[4]` field for load/store pairs;
one reused `s32 n` for `lb` bytes; `s32 id` for a re-mask at the call; declare the unit's
`s32 func_X(void);` prototype with its real parameters (an extern "C" mismatch gives "not found").

Open targets, in order:
1. game_34A070 `func_00353810` (guarded, row): id's register only (a2 vs a0).
2. game_2D9980 `func_002DF6A0` (guarded, row): the id's andi+sext prologue.
3. game_2D9980 `func_002DE910` (not started): thread-to-state member copy, copy loops by 2 and the
   0x74 block twice; read func_002DEC90 and the UnkScriptState/UnkScriptThread views first.
4. cands_range on other units (game_3BC880, game_2D2310, game_385700, game_2D9980's others are all
   nopscan-flagged or skipped; func_003882E0 is differences 9/24).
Avoid: difference 33 (nopscan), func_0034D8A0 (flagged).
