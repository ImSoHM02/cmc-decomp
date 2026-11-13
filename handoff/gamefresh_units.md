# gamefresh units hand-off (gamefresh17, 2026-11-13)

Units: game_37E970, game_39B9F0, game_33D360, game_2AFC10, game_2D9980, game_3239B0, game_337FF0,
game_34A070 (`cands.txt`, 100-256 instructions). Read `docs/matching-log.md` "## gamefresh17" and
"## gamefresh14", and the rows `func_0033D360`, `func_003823D0`, `func_0033F8A0`.
Scripts in `build/gamefresh17/` (copy them, fix the lane name): `t.sh UNIT TAG` (try.sh on
`TAG.txt`), `bare.py UNIT TAG FUNC` (puts a block bare with its @head; the block needs a
`//== @head` line, even empty), `apply2.py` (the same, guarded), `addrow.py ROWFILE`.
The @head lands right after the includes: a block that uses a type defined later in the unit
must carry its own declarations in the function's block.

Done (gamefresh17): `func_00340760`, `func_00340A10`, `func_0033E320` exact; `func_0033D360`
guarded (known difference 3, 1 diff). game_33D360 now has `UnkRenderer33D` (cmds, cmdCount,
vertices, vertexCount), `UnkDrawState33D` and `UnkClutSet33D` (the 0x68 object of a quad).

What worked: `s32 x = (u8)(float expr)` for one `andi` after `fptoui`; locals for the load order
(`scene`, `vertices` read before the count); the renderer local re-assigned from the global after
calls where the game reloads it once.

Open targets, in order:
1. game_34A070 `func_0034DD40`: an actor copied to the stack (`func_002D77C0`), `Actor_cardRecordId`
   (actor.h) twice, then `func_00391510` tests; check the stack layout (sp70 actor, sp280 object,
   sp2B0 info copy) before writing it.
2. game_33D360: `func_0033F5D0` then `func_0033F8A0` (row), `func_0033D8E0`, `func_0033E6D0`,
   `func_0033FC60`. `UnkRectRef33D::ref` (0x68) is the `UnkClutSet33D` (refcount at 0x04):
   retyping it would retire `UnkClutQuad33D`.
3. `func_003823D0` (12, guarded): the `func_002B4E30` argument order, one `--sched` dump.
4. game_2AFC10, game_2D9980, game_3239B0, game_337FF0 candidates, smallest first.
