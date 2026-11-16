# gamefree16 hand-off

Exact: `func_002DC0A0` (game_2D9980, 532 B). Guarded with rows: `func_003D6B00` (game_3D6B00,
colour, 163 lines), `func_00389A30` (game_385700,
compiler 33b, 44 lines), `func_00388E20` (game_385700, sched, 116), `func_002DB680`
(game_2D9980, stack, 165).

Open targets, in order:
1. `func_003D6B00`: the x conversion and the board size in saved registers (row: declsweep).
2. `func_002DB680`: frame 0x10 short and five saved registers (row: an `igVec4f` scale local,
   `igMatrix44f *m = &D_004FE8C0`).
3. `func_00388E20`: the game hoists no loop invariants (row: a `while` outer loop or a pointer
   walk over `ids`).
4. `func_00389A30`: 33b nop plus two register picks (row).

What worked
- D_004934D2/D4/D6/E5/EF/F0 are `D_004934C8.menu` fields (index, unk04, count, values[0],
  unk1F, unk20); D_004FE914 is `D_004FE910[1]`; D_0048FDE0 + 0x198 + i * 10 is `cards[i]`.
- func_002DC0A0: a select ternary `x = op[2] == 0xFF ? menu.unk1F : op[2];` on the
  address-taken byte (an `if` re-reads it from the stack, 123 lines); `op` declared before `i`
  and `last` gave the game's v0/v1/a0 (30 lines to exact).
- `igMatrix44f matrix(D_004FE8C0)` gives the `func_001D9F90` copy call.
- `func_002DBD90` takes `(u8 *x, u8 *z)`: its old `s32 (void)` prototype in game_2D9980 is gone.

Avoid: `s16` counters in func_00388E20 (`sll`/`sra` 48).

Scripts: `build/gamefree16/` (t.sh, guard.py with `bare` as fifth argument, row.py, place.py,
getblk.py; R set to the worktree).
