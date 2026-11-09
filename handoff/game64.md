# game64 chain hand-off (after game72; volume in game code)

Candidate list: `build/tools-shared/worker_tools/game63/cands.py [MAXLEN]` (copy to your lane
dir; `py -3` from the worktree root), with game68's `asm.sh UNIT FUNC...` and `guard.py`.
`try.py put UNIT BLOCKS --guard` (venv python) puts NON_MATCHING bodies without scoring.

Done by game72 (exact, unguarded; build byte-identical, 7995 -> 8000):
`func_002C8150` (game_2C3500), `func_002F5310` (game_2E7D50), `func_00374750`,
`func_00377430`, `func_00377C20` (game_373860).

What worked
- Prototype parameter types from the callers' masks: `func_00326D20(void *, u8, u8)`.
- A pointer local to the size row (`u8 *dims = sizes[size]`) where the game loads it once.
- A forwarding helper takes the arguments its callers pass (`func_00377C00(actor, alpha, b, c)`).
- Struct views per unit for the board (`sizes` 0x04, `size` 0x24, `cells` 0x30) and the
  message table (`UnkMsgTable300`): including `game/message.h` clashes with local prototypes.

Avoid
- A by-value struct key: the caller gets a 16-byte temp (`func_00374750`); `func_003775E0`
  now takes `s32` (guarded, 28 diffs: what makes it spill `a1` is open).
- Compiler patterns, rowed and left: loop padding `nop` (`func_002B62B0`, `func_00309D50`,
  `func_00309DE0`), nop after a call block (`func_002B49A0`, `func_0037F120`, `func_002F2DF0`),
  rotated loop test (`func_002F0D70`), constants reloaded in a call-free loop (`func_002B6480`).

Open, in order
1. 40+ candidates not yet looked at: game_2E7D50 `func_002F42D0`, game_2FC0B0 `func_002FFBC0`,
   game_300F70 `func_00302BD0`/`func_003039A0`/`func_00305D00`/`func_00305DA0`, game_373860
   `func_00377390`, game_3A63C0 `func_003AA550`, game_3B8680 `func_003B8EC0`; 36-word ones in
   game_39B9F0 (`func_0039C610`, `func_003A4B30`) and game_3B8680 (`func_003B8E30`, `func_003BC7C0`).
2. `func_002AFEB0` (row): needs a member-wise `igQuaternionf::operator=` (alchemy header, its own
   lane) and a ruling on the two unused `igMatrix44f` locals.
3. Earlier rows: `func_003059B0`, `func_003B9F20`, game68's NON_MATCHING list.

Skip: game67's and game64's skips; game71's units (game_337FF0, game_33D360, game_2A7270) if
still taken.
