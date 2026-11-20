# read47 hand-off (game_300F70, game_3B1960 naming, second pass)

Rows: `config/renames.tsv` block `# read47, 2026-11-20` (39 rows). Handbook: the `(read47)` lines after read28's
game_300F70 line and read36's game_3B1960 line.

Functions left under placeholder names, in order of what looks easiest:
- game_3B1960: `script_op_424660_23` (jumps while D_00504192 < D_00504193; read 21 and 22 first, which
  fill and step those two bytes with a sort), `_20`/`_35` (card flag4, info bit 4, item bit 14: meaning
  unknown), `_28` (only calls func_00393C50, unnamed), `_44` (menu values, D_00490680 = 0x1F),
  then the asm ones `_10`, `_11`, `_12`, `_19`, `_21`, `_22`, `_24` (probably fills the actor groups
  D_005041A0), `_25`, `_32`, `_36`, `_37`, `_41`, `_45`, and `script_op_424B70_5`.
- game_300F70: `func_00303F90` (helper of snd_positional_update, calls func_001DC880), the sound
  command handlers `func_00300FB0`, `func_00301730`, `func_00301DB0`, `func_00302900`, `func_00302FC0`,
  `func_00303620` (asm switches), `func_003066B0`, and the big message processor `func_00306850`.

Field proposals for shared headers (rows, not hand edits):
- `UnkActorInfo.unk07` (include/game/actor.h) -> `scriptCounter`: script_op_424B70_3 raises/lowers it
  saturating, script_op_424B70_4 picks the highest.
- D_0049BF88/D_0049C028 and the emitter slots at g_snd+0xA9C..0x1A9C look like members of `g_snd`'s
  struct (`SndState`); fold them when that struct is extended.
- `ActorGroup.unk08`/`unk0A` are copied to `ActorGroups.unk1008`/`unk100C` by the group search; their
  meaning needs the code that fills the groups.

Note: script_op_424B70_4's guarded draft sets `pos =` the offset (not `+=`); check against the asm when
that draft is next touched.
