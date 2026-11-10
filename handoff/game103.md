# game103 chain hand-off (after game108: guarded game functions in warm units)

Base: game108's branch head. try.sh scores warm units warm. Dump a warm unit with
`tools/mwdump.py SRC FUNC --src-override F:/dcw/work/LANE/w.c`, the file written by
`build/game108/mkover.py SRC BLOCK FUNC OUT`. `build/game108/ts.sh UNIT NAME [N]` scores
`b_NAME.txt`; `tt.sh UNIT BASE NAME [N]` applies `p_NAME.txt` (ed.py pairs) to `b_BASE.txt` first.
A block may define a renamed copy of a shared inline above the function to try a variant locally.

game108: `func_0038D180` 110 -> 97 (card-record pointer local first; `unk08 = unk0E = unk138`).
Keep the `form` local: indexing `D_0041AB90[...].unk0A` directly folds +0xA into the relocation
and equiv_check WARNs. Nothing unguarded.

Open targets, in order
1. `func_0038D180` (game_38C400): (a) the game keeps mode constants 3/1 in `a2`/`a1` and reuses
   them for rank 3/1 (`andi v0,a1,0xff`); a ternary rank gets the constants but a `movz` tail.
   Look for a rank spelling with int constants and branches. (b) Mode 3: one `actor->info` load
   for both `sh 0xE`/`sh 0x8`, loaded before `lhu 0x138`. (c) Mode 1: `&info->unk15` computed from
   the id-read load (lvalue first). Dump mode 1 next.
2. Colouring swap (offset vs pointer) in `func_002AC6D0` family and `func_0036C6F0`: the GPR dump
   shows colouring from the highest virtual register down, our offset numbered above the pointer.
   Next: find which pass creates the pointer's vreg (dump stages before allocation).
3. `func_002AF2D0`: only a `nop` after the `|= 0x400` store before the `li -1` merge (as in
   `func_002AF500`'s second release). Next: a scheduler dump there.
4. `func_003252B0` (loads y, z, w, x), `func_003255E0` (`setVec4` worse), the game_2C3500 trio
   and `func_002ACCB0` (not tried in game108).
5. `func_00389900` (game_385700), `func_002E1860` (from game107's list).
Avoid: `func_002AF500`, `func_002D2D90`, game_2E7D50 card rows, `func_0036CFD0`, diff-33-only,
`func_00389CB0`, `func_00367350`, `func_00338D70`; game_35A5E0's `Actor_cardId` early return
(no change in `func_00364D60`/`func_00364ED0`).

Rows to read: hard-functions.md `func_0038D180`, game_2AB7A0 loops row (game108 note at the end),
game_3654B0 `func_0036C6F0`.
