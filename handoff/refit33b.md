# refit33b hand-off (2026-11-15)

Done: 7 exact and bare (game_2AB7A0 `func_002AC6D0`, `func_002AC7A0`, `func_002AC910`,
`func_002ACA80`; `func_00304800`, `func_0037F900`, `func_0038B810`). Full build byte-identical.
`func_00377020` is exact but guarded until the orchestrator rules on its test-assigned
`void *voice` (read only in that test). See `docs/matching-log.md` "## refit33b".

Lever worth trying first on other cite-33 drafts: when the only diff is the element pointer
and the byte offset of a counted loop in each other's registers, declare the pointer after the
counter and assign it in the test (`if (((p = &arr[i])->flags & 1) && ...)`, game105). It
fixed five functions here. A `bne`/`li 1` pair padded with an extra `nop` before its label went
away with a boolean ternary (`func_0038B810`).

Open targets, in order:
1. `func_002B8930` (game_2B7750, 6 lines): `i`/`last` in `s1`/`s0` instead of `s0`/`s1`.
   Declaration order, late assignment and a `first` local change nothing; `i` initialised
   first gives the registers but the wrong load order. Next: mwdump `--sim` colouring.
2. `func_002B9630` (game_2B7750, 41 lines): the game keeps `slot << 2` in `s1` across the
   call; ours keeps `slot`. `u16`/`u32 slot` no better.
3. Skip: `func_002ADE70`, `func_002ADD50`, `func_002ACC40`, `func_003B8EC0`, `func_003A4B30`
   (the open branch-likely case of 33); `func_002AC070` (difference 3).

Rows: game_2AB7A0 (first multi-function row), game_2B7750, game_373860 `func_00377020`,
game_3B8680, game_39B9F0 in `docs/hard-functions.md`.
Scripts: `build/refit33b/` (`getblk.py`, `t.sh`, `unguard.py`, `reguard.py`).
