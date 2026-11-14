# gamefree2 hand-off

Lane gamefree2 (2026-11-15): untried game functions after cpatch12's label alignment.

Exact (bare): `func_003D6FC0` (game_3D6B00), `func_002A7560` (game_2A7270), `func_003B79E0`
(game_3B1960), `func_003B8AF0` (game_3B8680).

Guarded with rows: `func_00382F00` (game_37E970; exact alone, but bare it flips the matched
neighbour `func_00382FD0` in the linked build, 18 bytes at 0x3831AC), `func_00396770` (game_38C400, only cpatch12's open branch-likely padding
case left; a compiler fix, not C), `func_003D71A0` (game_3D6B00, colouring and one slot).

Open targets, in order:
1. `func_003BE380` (game_3BC880): row; the missing `andi 0xFFFF` on the counter add is the blocker
   (equiv WARN on the constant, so no guarded draft).
2. `func_0037F780` (game_37E970): row; inline helper shape right, but 2.3 hoists the constants.
3. `func_002CEAA0` (game_2CB350, 520 B; twin `func_002CF1B0`): not started.
4. `func_002A9900`, `func_002A96B0` (game_2A7270): need a class derived from UnkScene (0x185E4 B).
5. `func_002FEC40` (game_2FC0B0): waits on `func_002FEB30` and inlining (row).

What worked:
- Declaration order for colouring (`func_00382F00`, guarded: `UnkActor *actor = &D_00502FF0;` declared
  before the counters and `s32 i` before `used`).
- Parameter order by type for the move order of the prologue (`func_002A7560`: the `u16` before the
  floats, gamefresh24).
- A block-local `u8 *count = &info->unk07; s32 n = *count;` for a read-modify-write without a reload
  (`func_003B79E0`).
- `item = &q->items[i];` before a `memmove` and again after it (`func_003B8AF0`): asked for a ruling.

Rows to read: `docs/hard-functions.md` rows for func_00396770, func_003D71A0, func_003BE380,
func_0037F780, func_002FEC40, func_00382F00.
