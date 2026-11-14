# gamebig9 hand-off (2026-11-14)

Chain: the game functions over 600 instructions clean of difference 33.
Read `docs/matching-log.md` "## gamebig9" and the `func_002F1650` row in `docs/hard-functions.md`.
Scripts in `build/gamebig9/` (gamemid1's set with `R` set, plus `hdr.py`, a one-off header edit).

Done: `game_2E7D50` `func_002F1650` guarded (753 lines, 810 vs 812). Its levers: `if`/`else if`
on `s32 step`, `s32 off = 0;` for the bitfield zeros, `D_0048FF24 = 0xFFFF` via the `u16` extern.

Open targets, in order:
1. `func_002F1650` after a types pass on `UnkBattleState`: two `UnkDuelist` records at 0x8A0 (what
   is `players` at 0x8C8?) and an `s64` at 0x158 (D_0048FF38). As fields of D_0048FDE0 the diff
   fell to about 478-530 lines, the rest colouring (game saves s6, frame 0x80).
2. `game_32E630` `func_00336380` (860; m2c draft is under `m2c/game/game_3315E0/`): igRef-heavy,
   not started.
3. `func_002EF320`: needs the actor class with real implicit copy constructors (`UnkActor before =
   *actor;`) and renames of func_002EFEA0/EFEC0/F0010/F0080/F00E0; not for a C-only lane.
4. `func_00320A10`: UnkScene's constructor (EH form, `this` at 0x4C(sp)); needs a real ctor and a
   rename.

Avoid: MWCC 2.3 finds no member two anonymous levels down (anonymous struct holding an anonymous
union): a header view nested that way breaks every `D_0048FDE0.vars` use. A cast view
(`(UnkDuelist *)D_0048FDE0.unk8A0`, `*(s64 *)&...pad0152[6]`) puts the address in a register
(913 words, or s0 taken).
