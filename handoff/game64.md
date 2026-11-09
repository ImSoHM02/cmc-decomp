# game64 chain hand-off (after game76; volume in game code)

Candidate list: `build/tools-shared/worker_tools/game73/cands.py [MAXLEN]` (copy to your lane
dir with `asm.sh`; `py -3` from the worktree root). `try.py put UNIT BLOCKS --guard` (venv
python) puts NON_MATCHING bodies without scoring; `--only NAME` for one block.

Done by game76 (build byte-identical, 8035 -> 8036): `func_003AD5C0` exact and unguarded.
Guarded with rows (docs/hard-functions.md, "game76"): `func_002B0160`, `func_002B0210`,
`func_002B3840`, `func_002CB100`, `func_002F2450`, `func_00324DA0`, `func_003AD510` (diff 16).

What worked
- `f32 size = x < 0.0f ? -x : x;` as a local instead of `if (x < 0) x = -x;` keeps `mul.s` out
  of the branch delay slot and fixes the multiply's operand order.
- `u8 i` loop with `e++` and `break` for a first-free-slot search (`func_003AD5C0`).
- Bitfield stores of 0 already give the game's `andi a2, zero, 1` (`func_003AD510`).

Types added: `UnkAnimObj.sx/sy/sz` (game_2AFC10, 0x20), `UnkBoard2C.cells` + `UnkCell2C`
(game_2C3500), `UnkWaitEntry.code/unkC` (game_3AC190), local `UnkStrip2B3` with copies of
`UnkVtxColor`/`UnkVtxUv` (game_2B2C00); `func_00324DA0`'s placeholder prototype fixed.

Avoid (tried, see rows)
- `func_002B0160`/`func_002B0210`: the sign test's `$f0`/`$f1` pair resists every spelling.
- `func_002CB100`: one `addu` order; element pointer, `cells + i`, index locals all the same.
- `func_002F2450`: extra `andi 0xFFFF`; `u16`/`s32` flag locals move it around.
- `func_00324DA0`: `a1 = 0` loaded before `a3 = &arg`.

Open, in order
1. Not started from game73's 44-word list: `func_00377020` (grows an array in its loop; likely
   loop nops), `func_00377260` (loop with deletes), `func_003B8D80`.
2. 48-word ones: `func_002B1FE0` (byte table compare), `func_00303A40`, `func_00304800`,
   `func_00376F60`, `func_003A7120`, then on up `cands.py 80`.
3. Earlier rows: `func_002B12F0`, `func_002AFEB0`, `func_003059B0`, `func_003B9F20`.

Skip: game67's and game64's skips; game71's units (game_337FF0, game_33D360, game_2A7270) if
still taken; game75's guarded functions while it runs.
