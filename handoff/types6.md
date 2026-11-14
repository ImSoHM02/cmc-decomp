# types6 hand-off (2026-11-14)

Chain: game headers, the battle state block `D_0048FDE0` (`include/game/battle.h`).
Read `docs/matching-log.md` "## types6" and the `func_002F1650` row in `docs/hard-functions.md`.
Scripts in `build/types6/` (`map.sed`: the UnkDuelist-to-players field map; `docs_edit.py`).

Done:
- `UnkBattleState` is a plain struct: `UnkBattleVars vars` (0x0-0x198: `unk0`, `flags[0x140]`,
  `u16 unk144`, `s64 unk158`, the old `vars` fields), cards, items, infos, `unk8A0[0x28]`, the
  `players`/`ai` union at 0x8C8, parts, records. `D_0048FDE0.unk0`/`.flags` became `.vars.unk0`
  / `.vars.flags` (game_2E7D50, game_317E20). Build byte-identical.
- `UnkDuelist` (0x54 at 0x8A0, name first) is in battle.h as the record's layout; nothing uses it
  now. UnkPlayer retyped: `UnkPlayerBits bits1C`, `u8 unk1D`, `s16 unk22`, `unk25_4 : 2`.
- `func_002F1650` guarded at 36 lines (was 753), written through `D_0048FDE0.players[k]`,
  `.unk8A0[n]`, `.players[0].unk2C[n]` and `vars` fields. equiv_check OK, behav_check OK.

Open targets, in order:
1. `func_002F1650`: the `sh 0xFFFF` to 0x144 is scheduled after the `D_00492640` bit-5 `sb` in
   ours, before it in the game (two places); then a t7/t8 colouring swap. Next: a `--sched` dump.
2. A real overlay of `duelists` on `players` needs every `players[...]` user moved to one
   0x8A0-based record type, and the split-name externs `D_004906A8[]` (UnkPlayer at 0x8C8) kept
   on the old view. Not attempted.
3. gamebig9's list: `func_00336380`, `func_002EF320`, `func_00320A10`.

Avoid: anonymous structs. MWCC 2.3 C++ accepts anonymous unions only; a union of anonymous
struct views fails on every member ("undefined identifier"). An s64 inside a struct that starts
at a 4-aligned offset moves the struct, so the head struct must start at 0x0.
