# game64 chain hand-off (after game73; volume in game code)

Candidate list: `build/tools-shared/worker_tools/game72/cands.py [MAXLEN]` (copy to your lane
dir; `py -3` from the worktree root), with `asm.sh UNIT FUNC...` and `guard.py` (game72's).
`try.py put UNIT BLOCKS --guard` (venv python) puts NON_MATCHING bodies without scoring.

Done by game73 (exact, unguarded; build byte-identical, 8016 -> 8027): `func_002F42D0`,
`func_002F51F0` (game_2E7D50); `func_00305D00`, `func_00305DA0`, `func_00305B40`,
`func_003061A0` (game_300F70); `func_00377390`; `func_003AA550`; `func_003BC880`;
`func_002B1F70`, `func_002B1220` (game_2AFC10).

What worked
- A `return` in each branch of an if/else where the game has two epilogue paths (`func_003AA550`).
- A switch on `step` with no `default` (`func_002F51F0`, as `func_002F5310`).
- Deleting destructors written out with the calls (`func_00305B40`, `func_003A4B30`): `s16 flags`.
- `delete p` gets its null check only if the type has a destructor (`~UnkSide300() {}`).
- `s32 i` with `objs[(u8)i]` where the game compares the unmasked counter (`func_00305DA0`).
- `operator new(sizeof(T))` then the constructor call; size the struct to the allocation.
- Prototype parameter widths from the callee: `func_003061A0` takes `s32 time` (no `andi`).

Open for a ruling (in the report): `(u8)i` index cast, the view destructor `~UnkSide300() {}`,
`UnkAI`'s trailing `pad2FCE[6]` (include/game/ai.h).

Avoid
- Compiler patterns, rowed and left: `func_002FFBC0`, `func_003B8EC0`, `func_003B8E30`,
  `func_003BC7C0`, `func_0039C610`, `func_003A4B30` (differences 4/32/33, loop rotation).
- `func_00302BD0`/`func_003039A0`: two unfilled delay slots; nested ifs, switch, early returns
  and an inline pop gave the same.
- `func_00305AD0` (constructor spilling `this` to the stack), `func_00305E40`/`func_00305E80`
  (loop nops) were not tried again.

Open, in order
1. cands.py 80 from 44 words up: `func_002B0160`, `func_002B3840`.., `func_002CB100`,
   `func_002F2450`, `func_00324DA0`, `func_00377020`, `func_00377260`, `func_003AD510`,
   `func_003AD5C0`, `func_003B8D80`, then the 48-word ones (`func_002B0210`, `func_002B1FE0`
   (byte table compare), `func_00303A40`, `func_00304800`, `func_00376F60`, `func_003A7120`..).
2. `func_002B12F0` row: the game inlines `func_002B12D0` (defined just above it).
3. Earlier rows: `func_002AFEB0`, `func_003059B0`, `func_003B9F20`, game68's NON_MATCHING list.

Skip: game67's and game64's skips; game71's units (game_337FF0, game_33D360, game_2A7270) if
still taken.
