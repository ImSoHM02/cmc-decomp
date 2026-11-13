# gamefresh units hand-off (gamefresh19, 2026-11-13)

Units: game_37E970, game_39B9F0, game_33D360, game_2AFC10, game_2D9980, game_3239B0, game_337FF0,
game_34A070 (`cands.txt`, 100-256 instructions). Read `docs/matching-log.md` "## gamefresh19" and
"## gamefresh17", and the rows `func_0032B020`, `func_002B1080`, `func_0033F8A0`, `func_003823D0`.
Scripts in `build/gamefresh19/` (copy them, fix the lane name): `t.sh UNIT TAG` (try.sh on
`TAG.txt`), `bare.py UNIT TAG FUNC`, `apply2.py` (guarded), `addrow.py ROWFILE`, `getblk.py`.
Write variant files with the Write tool: a `sed` with an `r` command was refused by the harness.

Done (gamefresh19): `func_0034DD40` exact (game_34A070). `func_0032B020` (game_3239B0) and
`func_002B1080` (game_2AFC10) guarded with rows. `actor.h` has `unk1D0`.

What worked: stack actor as a unit-local view, `copy` pointer set right after the constructors,
`copy->info` stored only after the card records; a written-out card record with `s32 id`
for an `andi` in both arms; an `s8` local for an `lb` (a cast folds back to `lbu`);
declaration order for the s-register pairs; `return 1` in each arm for a duplicated `li v0,1`.

Open targets, in order:
1. game_33D360: `func_0033F5D0` (calls the seven-level inlined `func_0033F8A0`; read its row),
   then `func_0033D8E0`, `func_0033E6D0`, `func_0033FC60`.
2. `func_002B1080`: one colouring dump of the first loop (only the x loops differ).
3. game_337FF0 `func_00339770` (u8 colour scaling with divides, recursive on 0x128),
   `func_0033B9D0` (igObject virtuals), game_2D9980 `func_002DD020` (bitfields at 0x19E/0x2DA).
4. `func_002B0BF0` has R5900 FPU accumulator ops (`mula.s`/`madd.s`): a dot-product length.
5. `func_003823D0` (12, guarded): one `--sched` dump of the case-0 call.
