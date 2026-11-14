# gamefree5 hand-off (game_33D360, game_337FF0)

Exact this lane: func_00340090, func_00340390, func_0033F4F0, func_0033D810, func_0033EB40
(all game_33D360). Final build OK at the last source commit.

Open targets, in order
1. func_0033A910 (game_337FF0, 252 B): not started. igMatrix44f on the stack (func_001D9A20),
   `remap ? remap[i] : i`, scene `unk79 ? unk24 : unk20->vfunc64()`, two func_001D9B90
   multiplies, row 3 copied out, NaN test (w bits == 0xFFC00000) returns 1, else
   func_001D9F90(out, &m) and returns 0. Early return 1 when actor->remap is NULL.
2. func_0033B840 (guarded, 4 diff, colour only): row in docs/hard-functions.md.
3. func_003396E0 (guarded, 16 diff, slot filler copy mode): row; try fillprobe.py.
4. func_0033E930 (guarded, 25 diff, bound hoisted): row.
5. func_00340150: same `li`/`and` 0xE000 test as func_003402E0's row; solve that first.

Skip: func_00340270, func_003401E0 (known difference 3), func_0033D730 (game71 row).

What worked here
- Inline `bool` helper `(f & 1) && (f & 8)` assigned to a `u8` local: sltu/beqzl/andi.
- `for (i = n; --i >= 0;)` gave the game's s0 = i, s1 = offset in a downward loop.
- Clamp ternaries with `||` (`(s < 0 || s >= 4) ? 0 : s`) give `slti at; beqz`.
- Twin func_0033FBD0's `off += sizeof(UnkSlot33D)` beside `i` for entry loops with a call.
- A corner's `v->z = v->x;` after `x = 0; y = 0;` for the game's lwc1/swc1 copy.
- func_00100110 is the runtime's array delete; called by name since func_0033D7B0 and
  func_0033F5C0 keep their split names (renames proposed in the report).

Rows to read: docs/hard-functions.md func_0033E930, func_003396E0, func_0033B840,
func_003402E0; matching-log "## gamefree5".
