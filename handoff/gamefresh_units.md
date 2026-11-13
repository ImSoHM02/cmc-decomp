# gamefresh units hand-off (gamefresh29, 2026-11-14)

Units touched: game_337FF0 (`func_0033BE70` bare), game_3B1960 (`func_003B4570` guarded),
game_3D6B00 (`func_003D7980` guarded), game_3B8680 (`func_003BA8C0` guarded),
game_309F50 (`func_00311EB0` guarded). Read their rows in `docs/hard-functions.md` and
`docs/matching-log.md` "## gamefresh29".
Scripts in `build/gamefresh29/` (copy, fix the lane name and `R`): `t.sh game/UNIT TAG`,
`guard.py`, `place.py`, `addrow.py`, `pick.py` (its `cands.txt` is gamefresh28's: drop the
functions above).

Done: `func_0033BE70` exact (472 bytes). Levers: `igResult` copies go through FP registers;
write `status->_code = D_0042B270._code` where the game uses `lw`/`sw`. A block-local
`s32 id = slot->unk00;` read before a store gave the game's load order (ruling asked).

What worked elsewhere: one-object view where the game addresses a global from another's base
(`0x1003(&D_005041A0 + n)`): `UnkActorSets`. `u64 bit = 1 << x` (no `dsll32`/`dsra32`).
`m1 = m1 < size ? m1 : size` for `slt at; movz`. `(f32)u16field` gives the unsigned convert,
assigning to `u16` the `fptoui`. `pos = w / 10.0f; pos = x + 12 - pos;` for a load-first order.

Open targets, in order:
1. `func_00311EB0`: second half's float colouring and `nop` (a `--sched` dump), loop s0/s1.
2. `func_003B4570`: second loop's missing invariant hoisting (dump); the `nop`s look like 33.
3. `func_003D7980`: only two kept slot-fill originals (19's form on plain branches): ruling.
4. `pick.py` next: `func_0038B810` (game_38B320), `func_0036DA40`, `func_00369D30`
   (game_3654B0), `func_0038BA40`, `func_00362940`.
Skip: `func_003B2EC0` (game unrolls by 8: difference 16), `func_003BA8C0` (difference 15),
plus gamefresh28's skip list (`func_00339770`, `func_0033B9D0`, `func_002DD020`,
`func_0033F5D0`, `func_00331060`, `func_002DA8E0`, `func_002B0DA0`, `func_00303F90`,
`func_002B3540`). `func_002B7FB0` not reached this lane.
