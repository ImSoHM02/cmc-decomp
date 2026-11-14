# gamenear5 hand-off

Branch `worktree-agent-gamenear5`, from `7f2ec03a`.

## Done (exact, bare)
- game_3B8680 `func_003BA450`, `func_003BA4C0`, `func_003BA530`, `func_003BA5A0`:
  `s32 index = owner - 0xB0;` before the `time <= 0` test.
- game_39B9F0 `func_0039BA60`: if/else assigning `result` in both arms, `result = 1;` before
  the call (empty copy arm: the 2.3 filler then takes the fall-through head, as nulldef's lever).
- game_2F5850 `func_002F6B20`: unit prototype `s32 func_002DF2F0(s32 *obj, u8 id);`.

## What worked
- A `bgtz`/`beqz` slot holding the fall-through's argument set-up: compute that argument in a
  local before the test (the instruction joins the branch block and fills the slot as its last).
- A join head copied into the slot: write both arms as an if/else assigning one local.
- An argument move order where a byte is read: a `u8` parameter in the prototype drops the
  `zext` and the other argument's load comes first.
- fillprobe.py is for 3.0b52 (Alchemy) only; game code needs `mwdump.py --sched`.

## Open, in order
1. game_3D6B00 `func_003D7E60` (2 diff, row updated with the dump): post-allocation tie
   `li a0` vs `li a1` after `paddub s0,a0`. Compare func_0039B190 (same pair, other outcome).
2. The rest of gamenear4's list: `func_002C2420`, `func_00376870`, `func_00373130`.
3. gametwin6's `func_002F8760` (operand locals in the game's order).
