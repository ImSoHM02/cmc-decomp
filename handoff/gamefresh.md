# gamefresh hand-off (gamefresh1, 2026-11-12)

Fresh game functions: bare INCLUDE_ASM, 100-256 instructions, no hard-functions row.
Read `docs/matching-log.md` "## gamefresh1" and the game_2C3500 rows for `func_002C5230`,
`func_002C5A30`, `func_002C5530`, `func_002C6A70` (all `open (gamefresh1)`).

Scripts (copy from gamefresh1's `build/gamefresh1/`): `cands.py` (writes `cands.txt`: unit,
instruction count, name; skips guarded functions and every name in hard-functions.md; rerun it
first, the list changes), `calls.sh UNIT FUNC...` (calls and data per function, to spot twins),
`put.py UNIT FUNC BLOCKS [guard]` (puts a try.sh blocks file into the source, bare or guarded,
with its `@head`), `addrow.py ROWFILE` (appends rows to the Open table).

What worked in game_2C3500's entry opcodes (exact: `func_002C4800`, `func_002C49A0`):
- `u16 raw = op[0] | op[1] << 8;` declared right after `op`, passed to `func_002AF9B0`.
- `(s16)(u16)(op[2] | (op[3] << 8))` where the game has `andi 0xFFFF` before `dsll32/dsra32`;
  `(s16)(op[1] << 8 | op[0])` where it has no `andi`.
- `s32 x = (u16)(...)` for a value passed to an `s32` parameter (a `u16` local is masked twice).
- `s32 i;` first in the function puts the loop index in s0.
- In the loop, load the entry into a local before other statements that use the stack.
- `u8 on = op[2] ? 1 : 0;` for `li 1; movz; andi 0xFF`.
- Track calls: the local `UnkEntryTrack` class view in game_2C3500.c (vtable at 0xA4).

Avoid: most of game_2C3500's other candidates hit known differences. 33 is the `nop` after a
call block in a loop or after its exit (`func_002C73D0`, `func_002C7590`); 17 is the chain
recursion (`func_002C58A0`, `func_002C5BD0`); 10/19/24 are the switch slots. `func_002CAE90`
needs a split fix first (its 7-entry jump table is cut as `jtbl_00441020` + `D_00441024`).

Open targets, in order:
1. game_2C3500: `func_002C77C0` (164), `func_002C6120` (208), `func_002C6720` (212),
   `func_002C3E60`, `func_002C5D70` (236), `func_002C7CD0` (256). Check each for a loop with a
   call before starting (33).
2. game_39B9F0 (14 candidates); `func_0039D3D0` (108) has two pointer-walk loops with `nop`s
   (likely 3/4): start at `func_0039F910` (116) or `func_0039BF80` (120) instead.
3. game_37E970 (13), game_385700 (12), game_3BC880 (11).
