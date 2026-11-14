# gamenear3 hand-off (2026-11-14)

Chain: game_2E7D50's guarded twins (the manager-copy prologue), then game_2D9980 `func_002D9B10`.
Read `docs/matching-log.md` "## gamenear3" and the rows of `func_002EEC30` and `func_002E9A90`.
Scripts in `build/gamenear3/` (gamemid1's set with `R` set, plus `mk.py FUNC TAG [OLD NEW]...`,
which writes a bare block from a guarded body with text replacements).

Done: `func_002EEFF0` exact (bare). The lever for the game's `addu vN, mgr, zero; lw x, 0(vN)`:
`s32 i = 0;` declared first and `D_004FDFD0->objs[i]` (needs a ruling: a named zero index).

Open targets, in order:
1. The other game_2E7D50 functions with the same copy (func_002E9F40, func_002EAC20,
   func_002EB3E0, func_002ED600, func_002EF320, func_002F0110, func_002F0E00): try the zero-index
   local there first (func_002F0110 waits on actor2's class model, per gamebig4).
2. `func_002EEC30` (12 lines, difference 24 in the 0x800/0x400 arms plus an `lb` of D_0049BAF8):
   only the `lb` may have a C spelling.
3. `func_002E9A90`: the zero-index local gives the copy but 299 vs 297 words; difference 24.
4. game_2D9980 `func_002D9B10`: draft in `build/gamenear3/d1.txt` (406 vs 422 words). The game
   leaves 22 branch delay slots empty (looks like known difference 10); check that first.

Avoid: casts of the manager pointer and a pointer to the first slot (no copy); `(s8)` on the
D_0049BAF8 read for its `lb` (no change).
