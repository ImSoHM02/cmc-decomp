# read34 hand-off (game_3AC190 naming)

Rows: `config/renames.tsv` block `# read34, 2026-11-20` (37 rows). Comments above every function; unit comment at the top; handbook 3.1 line after the gamefresh18 experience entry.

Functions left without a name, in order:
- script_op_424610_1, _2, _5, _9 (hit areas): need the roles of func_003A4BC0 (likely the area adder), func_003A4A80/func_003A4AE0, func_003A4CC0, func_00338EA0 in game_39B9F0/game_337FF0 first.
- script_op_4243C0_72/_73 (message table 11 kind 2 bytes), _74 (asm, stage entries by special id), _76/_77 (card type/sub-type to registers 0x11/0x12).
- func_003AE940 (board cursor step, asm), func_003AFC80, func_003B0460, func_003B0DD0 (Alchemy node walk with igGeometry/igTransform).
- The stub opcodes (4243C0_69-71, _79, 424590_8-20) keep their table names.

Types and fields (proposals, not applied):
- Local `UnkPanelList`/`UnkPanelItem` here, `UnkPanelList39`/`UnkPanelItem39`/`UnkHitArea`/`UnkByteRect` in game_39B9F0, `UnkCellList3239` in game_3239B0 and `UnkObj3A4780` in game_35A5E0 are all views of D_005055B8 and its items. One shared header type `HitAreaList` (0x104 current) and `HitArea` (entrySlot 0x01, value 0x04, maxValue 0x06, script 0x0C, left/top/right/bottom 0x10-0x13) would replace them; read16 named the 0x108 object UnkHitArea, so decide the list/item split there.
- Fields renamed here (byte-neutral): UnkPanelItem unk01/04/06/10-13 -> entrySlot, value, maxValue, left, top, right, bottom.
- Type rows written: UnkWaitEntry -> HitWait, UnkRayProbe -> RayProbe. UnkBoardTimer here is game_35A5E0's BoardTimer (fold later).
- AttackSideState: unk0A, bit14_3 (operand-1 award conditions) still unnamed; UnkActor.unk15C is the pending experience (`pendingExp`), shared header include/game/actor.h.
