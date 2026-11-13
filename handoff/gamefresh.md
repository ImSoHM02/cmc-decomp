# gamefresh hand-off (gamefresh15, 2026-11-13)
Fresh game functions: bare INCLUDE_ASM, 100-256 instructions, no hard-functions row.
Read `docs/matching-log.md` "## gamefresh15" and "## gamefresh12", and the rows of
`func_00386D40` (game_385700) and `func_0039A4C0` (game_38C400).

Scripts (copy from gamefresh12's `build/gamefresh12/` or gamefresh15's, fix the lane name in
`t.sh` and `blockscan.py`): `t.sh UNIT TAG` (try.sh on `TAG.txt`), `put.py UNIT FUNC BLOCKS
[guard]`, `addrow.py ROWFILE`, `ins.py FILE AFTERLINE SRC`, `app.py DST SRC`, `cands.txt`.

What worked (gamefresh15):
- A stack actor is a `u8 buffer[0x268]` (actor 0x240 + info 0x28): an `UnkActor` local calls the
  `igMatrix44f` constructor. `buffer + 0x210` folds to one `addiu sp` (kept in a saved register);
  `*(UnkActorInfo **)(buffer + 0x130) = (UnkActorInfo *)(buffer + 0x240);` gives the game's
  `addiu a3,sp,0x170; sw; lw` (awaiting a ruling). gamefresh13 saw a POD view do the same.
- `u32` local for a `u16` return added to a 64-bit global (`dsll32`/`dsrl32 0`).
- An `entry` pointer local makes 2.3 reuse a loaded bitfield byte for the later store.

Avoid:
- `func_0039A4C0`: its in-loop copied slot fills and block-end `nop`s look like known
  difference 33; don't respell the rank chain again without a fillprobe dump.

Half-done: both functions guarded in their units with prototypes and header fields
(`actor.h` `unk168`, `shop.h` `UnkShopEntry.bit2`).

Open targets, in order:
1. `func_00386D40` per its row: the flag byte as a nested bitfield struct at entry + 2.
2. Untried: `func_003ABCB0` (game_3A63C0, smart-pointer releases written out as refit3),
   `func_003875F0` (game_385700), `func_0037BC20`, `func_00378830`, `func_0037B5F0` (game_378090).
3. `func_0039B4A0` and `func_00395040` per their rows; `func_0039A4C0` with `tools/fillprobe.py`.
