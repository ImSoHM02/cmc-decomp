# typename8 hand-off (unit-local Unk types)

Done (each byte-identical):
- game_2D2310 `script_op_card_list_sort`/`script_op_item_list_sort`: `u8 buffer[0x268]` is now actor.h's `UnkTempActor` view (80.78 -> 84.58, 84.89 -> 89.68; rows 159/162).
- `TempActor` tried in `script_op_item_list_toggle`: 236 diff vs 207, one saved register fewer. All five guarded users hold `&list` in their own saved register in the game (`addiu sN,sp,..` before `__ct__7IntListFv`), so they keep the `UnkTempActor` view (row 803). `battle_side_items_value` is bare (matched) already.
- game_353BD0's `UnkActorTemp353` folded into `UnkTempActor` (renames row).
- light.h `UnkLitObject` is `igLightSet` (lightset_init instantiates igLightSet; `list1C` is `_lights`, igLightList at 0x1C).
- BoardTimer / BoardTimerCard: not merged. The add-card opcode writes the two 5-bit cell fields (bits 1-10) through one halfword, which BoardTimer's u8 fields can't express. Both now carry a comment saying so.

Open, in order:
1. BoardTimer: check each BoardTimer user (game_3AC190, game_35A5E0, script_op_board_timers_step) with a u16 layout `used:1, cellX:5, cellZ:5, sub:5; u16 card, record, power`. If every score holds, switch and drop the view and casts.
2. typename7's `open.py` list from `UnkFloat12` down (not started).
Scripts in build/typename8/: check.sh, open.py, addrows.py, retype.py, tempactor.py, tempview.py, fdiff.sh, bufview.py (u8 buffer[0x268] -> UnkTempActor view blocks; --same, --apply).
