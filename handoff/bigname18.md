# bigname18 hand-off (big placeholder functions)
Rows: `config/renames.tsv` block `# bigname18, 2026-12-01` (95 functions, 54 of them empty handlers by ruling read18).
Handbook: sections 6 (item bit 14), 7.1, 8 (camera border), 9 (screen sprite), 10.2, 12 (sound queue opcodes), 19 (kind 0x18).
Settled: sound kind 0x18 is `snd_cmd_select_voice_set`; kind 0x0F is `snd_cmd_wait` (a delay); item record bit 14
(`unk0_14`) takes an item out of use; the scene sprite at 0x185DC is a 640 x 448 screen overlay (field `cursor` misnamed).
Field rows to write (not written here): `Scene.cursor` -> `screenSprite`, item `unk0_14` -> `outOfUse` (battle.h line 126),
and the `CamNode.borderColor` header comment ("use unknown") to update.
Left, in order, with what each needs:
- `script_op_4157B0_35`: actor 0x155 `mode` (set 1 at turn start for actors that can pay, 3 by board_top_view_enter);
  find what reads mode 1/2/3 before a name.
- `script_op_416070_3`: queues 0x05000002/3/4, but snd_cmd_song switches on byte 1 (bits 8-15), which is 0 for all three;
  check snd_cmd_voice_song and the asm of both before naming (possible handbook error on "byte 1").
- `script_op_416070_11` (voice play with skip on held 0x800, sets D_0049D6A8.unk00 = 1), `func_002FF8B0`/`func_002FF910`:
  need the meaning of the two voice words of D_0049D6A8.
- `script_op_4157B0_33`/`_49`/`_30`: fill registers 0-3 for a later opcode; trace which opcode reads them.
- `func_002A9CD0` (display list through light and fog sets), `func_002A8B30` (trackball view step): read vfunc70/74 first.
- Still need game data: `func_003569F0`, `func_00359380`, `script_op_4243C0_60`, `func_00342C40`, `func_00349090`,
  `func_003597E0` (group 0xB message 0, 8-byte records by part id).
Scripts: `build/bigname18/biggest.py` (placeholder list by size), `cmts.py NAME...`, `nf_all.py` (namefill without SKIP_UNITS).
