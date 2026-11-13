# gamefresh units hand-off (gamefresh21, 2026-11-13)

Units: game_37E970, game_39B9F0, game_33D360, game_2AFC10, game_2D9980, game_3239B0, game_337FF0,
game_34A070 (`cands.txt`, 100-256 instructions). Read `docs/matching-log.md` "## gamefresh21" and
"## gamefresh19", and the rows `func_0033F5D0`, `func_0033E6D0`, `func_0033F8A0`, `func_002B1080`,
`func_003823D0`.
Scripts in `build/gamefresh21/` (copy them, fix the lane name): `t.sh game/UNIT TAG` (try.sh on
`TAG.txt`; the unit needs its `game/` prefix), `bare.py UNIT TAG FUNC`, `apply2.py` (guarded),
`addrow.py ROWFILE`. Try.sh puts `//== @head` right after the includes: put helpers and
prototypes that need the unit's own types in the function block instead.
The harness refuses `sed` with an `r` command: insert text with the Edit tool.

Done (gamefresh21): `func_0033D8E0` exact (game_33D360). `func_0033F5D0` (known difference 3)
and `func_0033E6D0` (one `nop`) guarded with rows.

What worked: module-local inline helpers for repeated blocks (a vec4 `set(v, x, y, z, w)` gives
the game's load order for the corners; declaration order inside the helper picks s0/s1); a
`bool set = a != 0; if (!set) set = b != 0;` local for the game's `sltu; bnezl; andi` (awaiting
a ruling); `u32` returns where the caller doesn't re-mask (a `u8` return adds `andi 0xFF`).

Open targets, in order:
1. game_33D360 `func_0033FC60` (0x2E0 bytes): a light script interpreter, a `switch` on the
   opcode byte (0x80-0x83, 0xE0, 0xE1, 0xFD-0xFF) compiled as a `beq` chain; looped while
   `unkA0 <= 0`. Untried.
2. game_337FF0 `func_00339770`, `func_0033B9D0`; game_2D9980 `func_002DD020` (untried).
3. `func_002B0BF0` (FPU accumulator ops), then `func_002B1080` (one colouring dump) and
   `func_003823D0` (one `--sched` dump of the case-0 call).
4. `func_0033E6D0`: a `--sched` or fillprobe look at its block-end `nop`.
