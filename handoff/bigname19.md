# bigname19 hand-off (big placeholder functions)
Rows: `config/renames.tsv` block `# bigname19, 2026-12-01` (34 functions, one field row `BattleItem.unk0_14` to `outOfUse`).
Handbook: sound queue (the opcode that queues 0x05000002-4), app layer (trackball view, attribute-set pass), board actors
(the 0x155 mode has writers only), card records (the registers the actor loaders read).
Settled: `snd_cmd_song`/`snd_cmd_voice_song` do switch on bits 8-15; `script_op_416070_3` puts its sub-command in bits 0-7,
so as built it runs case 0 (stereo off). Registers 0-2 as (group, id, owner) feed `script_op_actor_add` and
`script_op_actors_spawn_from_file` when their operands are all ones.
Left, in order, with what each needs:
- `script_op_4157B0_35`: actor mode (0x155 bits 1-3) has no reader by direct access; look for a whole-actor copy or
  struct read (memcpy of the actor, save data) before a name; nothing sets mode 2.
- `script_op_4157B0_40`: registers = (1, 0x190 + players[].unk13, side); name once unk13 (leader choice?) is known.
- `func_002FF750` (RPC 0x04190000 against snd_channel_play's 0x04180000) and `script_op_416070_17`: need the IOP
  sound driver's command table; the first voice word of D_0049D6A8 gates RPC 0x041A0000, same need.
- `func_0030AC60` (digits from glyph 0x3F; the round number): find what font page 0x3F-0x48 is.
- `func_003453C0`/`func_003455E0` (three marks 0x30/0x39/0x5C with codes 0x201/0x202/0xFFF0): need message code meanings.
- `func_002AF8A0` (drawable colour 0xCB7355 or 0x3F940A by game flag 0x454), `func_002F6D40` (battle screen start step).
- `func_002AB710` is `Pads`'s deleting destructor; a `__dt__4PadsFv` row would bake our type name into a mangled symbol.
- Still need game data: bigname17's four, `func_00349090`, `func_003597E0`, `func_0034A3B0`/`func_0034A4F0`,
  `func_0035A3A0`, `script_op_4243C0_61`; read45 keeps `func_003C45C0`, `script_op_4171B0_7`, `func_003C6F30` unnamed.
