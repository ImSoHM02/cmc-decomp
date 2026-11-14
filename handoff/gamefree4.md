# gamefree4 hand-off

Exact (bare): `func_0033FBD0` (game_33D360, 136 B), `func_002C65B0` (game_2C3500, 356 B).

Guarded with rows in `docs/hard-functions.md` (equiv_check OK/NOTE, behav_check OK/SOFT):
1. `func_002CEAA0` (game_2CB350): 11 diff, stack slots only. 2.3 puts declared locals before
   call-return temporaries; the game has func_00377A30's return temporary right after `target`.
   Unit prototypes with by-value `igVec4f` got it to 7 diff (not committed; needs a ruling).
2. `func_003402E0` (game_33D360): 33 diff from one `li a1,0xE000` + `and` (ours `andi`).
3. `func_0034D8A0` (game_34A070): 45 diff, colouring of the actor pointer and the 156 constant.
4. `func_003AC870` (game_3AC190): 76 diff, the cell-height index (game divides z first).

Not committed:
- `func_002C73D0` (game_2C3500): 66 diff after 3 tries. A switch on `op[3]` inside the
  twin's `for` over `func_002AC000`, `u8 code = op[0]`, `u8 id = func_002AF9B0(code)`,
  `UnkActor *actor = &D_004FEA30[func_0032E310(op[1], 0)]`, `packed = op[2] << 16 | actor->entry`,
  then `func_003170D0(entry->unkB4 ? unkB4 : unkC0, 0, func_003186D0, 0)`. Left: the game keeps
  the case bodies' `lui` out of the compare branches' delay slots (ours fills them), and i/packed
  swap s1/s2. Draft: `build/gamefree4/d.txt` in the lane worktree (not kept after the merge).
- `func_00323E30` (game_3239B0): not started; a constructor with two 0x200-element arrays of 16-byte
  members and `this` kept in its stack slot (reloaded at every store). Needs a class with an
  array member and a real constructor; check how 2.3 spills `this` first.
- `func_003BE380` (game_3BC880): an inline `u16` helper folds the mask too (row updated).

Levers that worked here:
- `s32 id = func_002AF9B0(raw)` (no `u16` local) gave the game's single `andi` into s0 (65B0).
- An explicit byte offset `off += sizeof(UnkSlot33D)` beside `i` (FBD0); needs a ruling.
- Declaration order sets s0.. in order (34D8A0, 3AC870, 2CEAA0); a pointer the loop makes
  from `i` (strength reduction) is coloured last whatever its declaration.
- `op[2] << 8 | op[1]` and `op[6] << 24 | ... | op[3]` reproduce the game's load order (2CEAA0).
