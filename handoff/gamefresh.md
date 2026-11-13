# gamefresh hand-off (gamefresh12, 2026-11-13)

Fresh game functions: bare INCLUDE_ASM, 100-256 instructions, no hard-functions row.
Read `docs/matching-log.md` "## gamefresh12" and "## gamefresh10", and the rows of
`func_00395040` and `func_0039B4A0` (game_38C400) and `func_00385730` (game_385700).

Scripts (copy from gamefresh12's `build/gamefresh12/`, fix the lane name in `t.sh` and
`blockscan.py`): `t.sh UNIT TAG` (try.sh on `TAG.txt`), `put.py UNIT FUNC BLOCKS [guard]`,
`addrow.py ROWFILE`, `ins.py FILE AFTERLINE SRC` (drops a trailing blank line), `app.py`,
`getblk.py`, `movrow.py`, `unguard.py`, `blockscan.py`, `cands.txt`.

What worked (gamefresh12, `func_003916E0` and `func_00396470` exact, first or second try):
- game_38C400 has `Actor_cardId(actor)` for the card-0x115 rank block; every repeat of it
  in a draft is one call (`func_00393150` is the pattern for the evolve test).
- `return info->bits11.bit0 = on;` where the game stores and returns the computed value
  without a reload; a separate store and `return` re-reads the byte.
- A colour packed `a << 24 | b << 16 | g << 8 | r` from `u8` locals; the game's unfolded
  `li a1,0x80; andi` comes from `a = 0x80` assigned in each arm (one top initialiser folds).
- A global compared more than once: read it once into a local (`u32 time = D_00493374`).
- Zero-filled local arrays `s32 x[2] = {0, 0}` copy 8-byte `.bss` templates (`ld`/`sd`).

Avoid:
- `func_00395040`: index loops (two extra saved registers); `for` vs `do`/`while` is the same.
  Its open difference is the build hoisting the global addresses out of the side loop.
- `func_00385730`'s case 2 variants and the mode-switch family of `func_00388150` (see rows).

Open targets, in order:
1. Untried: `func_0039A4C0` (game_38C400: `Actor_cardId`, a type-1 card test, a loop over an
   id list calling `func_0032C250(&state, actor, target, 0, 1)` with a stack `UnkSlotState`),
   then `func_0037BC20`, `func_00378830`, `func_0037B5F0` (game_378090), `func_00386D40`,
   `func_003875F0` (game_385700), `func_003ABCB0` (game_3A63C0).
   `func_0039A4C0` draft (114 diff, 204 vs 212 words; not committed, `build/gamefresh12/d2.txt`
   in gamefresh12's worktree): `(UnkActor *actor, u8 *list, u16 count)`, a new `u16 unk168` at
   actor 0x168 (read `lhu` and `(s16)` `lh`), locals `s32 i; s16 limit; UnkSlotState state;
   u8 owner` in that order (gives the game's saved registers). Left: the card-id block inside
   the loop is a different spelling (the rank chain repeats `slti 6` and ends `li 3; nop`, 8 more
   words: try a ternary chain or a second inline), the owner compare masks `andi s7,0xFF`, and
   the `== 1` constant kept in `a1` and reused as rank 1.
2. `func_0039B4A0` per its row (`u8` parameter, `s32` local copy at entry).
3. `func_00395040` per its row; `func_00385730` (4 diff); `func_003A8B30` (5 diff).
