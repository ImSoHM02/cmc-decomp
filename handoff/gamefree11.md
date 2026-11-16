# gamefree11 hand-off

Exact (bare, game_300F70): `func_00305E40` (52), `func_00305E80` (64), `func_00302530` (376),
`func_003026B0` (584).

Guarded with rows: `func_003882E0` (game_385700, 113 lines, compiler 9), `func_003884D0`
(game_385700, 93, compiler 9), `func_003AD980` (game_3AC190, 53, colour).
Row only: `func_0039A180` (game_38C400, the unrolled clear, difference 16; the row spells the body).
Not tried: nearmiss1's `func_00389CB0`/`func_00389E30` (2-word residual).

Open targets, in order:
1. game_2FC0B0's guarded RPC functions (`func_002FDBD0`, `func_002FEAB0`, `func_002FF960`,
   `func_002FFAC0`, `func_00300310`, ...): the lever below should close their argument order.
2. `func_003AD980`: colouring (row); the inner loop's continue block.
3. `func_003882E0`/`func_003884D0` after `func_00388150`'s known differences 9/24.

What worked
- `sceSifCallRpc(D_0049D700, cmd, 0, (void *)&D_0049D6C0, 0x10, (void *)&D_0049D6C0, 0x40, NULL,
  NULL)`: the explicit `(void *)` casts make 2.3 set up `send`/`recv` (and the buffer store)
  before the client `a0`, as the game does. The plain `&` form: 17 lines. Ruling pending.
- `if (x > 0x7F)` gives `slti $at` in the branch; `>= 0x80` gives `slti $v0`.
- game_300F70 is C++: new functions need `extern "C"`.
- `func_003AD980`: `s32 x = (u8)(f / 10.0f)`; a `u8 x = f / 10.0f` local re-calls `fptoui` at each use.

Avoid: a module-local inline copy of `func_002FDBD0` (worse); a struct client or array buffers.

Rows to read: search `gamefree11` in docs/hard-functions.md.
Scripts: build/gamefree11/ (t.sh, place.py, guard.py, row.py, getblk.py; R set to the worktree).
