# refit33 hand-off

Units: game_2BFB00, game_2D9980, game_2E7D50, game_300F70, game_32B1C0, game_341B00, game_36EB00,
game_373860, game_39B9F0, game_378090, game_385700, game_31DE60, game_2E2C60, game_309F50.

Done: 8 guarded 100% drafts put in bare as they were; func_0037AEF0 and func_0030E8B0 made exact.
Rows moved to docs/hard-functions-done.md; notes in docs/matching-log.md "## refit33".

Open targets, in order
1. func_00321D60 (game_31DE60, 8 diff, colouring): game has index*4 in a2 (not coalesced with the
   parameter), slot a1, mask a0. Next: a colouring dump (mwdump).
2. func_00385730 (game_385700, 4 diff): the arg `or`/`sw` scheduled before the data `addu`.
   Tried `s32 arg[1]`, arg before data. Next: a `--sched` dump of case 2.
3. func_002F1650 (game_2E7D50, 36 diff): see its row (gamenear6 sched chain).
4. func_002E6000, func_002F3DA0: colouring only; rows have dump findings.
5. func_002C1500: exact in the base, 4 words in the full build; waits on func_002C1340/func_002C1410.
6. func_003722A0, func_00372D30: wait on func_00370A90 (they inline it).

Skip (compiler): func_002C2710, func_003219C0, func_00322DA0 (label after a branch-likely, open
cpatch12 case); func_00311EB0 (difference 21); func_0038A990 (9, 24); func_0037B9E0 (movz).

What worked: try.sh on a bare block (it checks the full build too); reading the operand straight
into the store (no `op` local) as the matched neighbour does; folding an early `return 0` into an
`if` around the body when the game branches to the final return.

Scripts: build/refit33/ext.py (guarded body to blocks, or `unguard`), put.py, mv.py.
