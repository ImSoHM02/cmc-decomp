# read37 hand-off (naming game_39B9F0; opening comments for four units)

Done: opening comments at the top of game_39B9F0, game_2AFC10, game_3239B0, game_38B320,
game_3D6B00 (before the includes, where tools/unitdoc.py looks). Rows in config/renames.tsv,
block `# read37, 2026-11-20`: the hit area functions and types, five opcodes, g_item_pick_id.

Open in game_39B9F0, in order:
- `hit_area_init`/`UnkHitArea` (read16) name an object that is not a g_hit_areas item: a
  rectangle with a six-by-six grid of cell ids (func_003A5060, func_003A50D0, func_003A5350,
  script_op_4243C0_51/52). Find its role, then rename both; `hit_area_clear` (renamed here to
  hit_area_list_clear) still takes `UnkHitArea *` though it clears the list: retype it to
  HitAreaList at the next code lane.
- func_003A4EA0, func_003A4EF0 (asm; 4EF0 finds the area over a cell with flag 0x10), func_003A5010
  (empty deleting destructor of the grid object, called by board_destroy).
- func_0039FAE0 (battle manager frame step: sound tick and the slide of object 1),
  func_0039FE10 (sub-script starter), func_0039DE40, func_0039FF70 (big asm), the jtbl_00424320
  and jtbl_004243C0 dispatchers func_0039BAB0/func_003A55B0, script_op_424320_17 (the debug battle
  setup that fills D_0050409A..D_005040A0), script_op_4243C0_3 (stage entry g_board->unkC8 to an
  actor; name the board field first).
- UnkSubScript fields, UnkFlags21 (D_00505221/D_00505222).

Field proposals for shared headers: UnkActor (include/game/actor.h) 0x13E looks like the
actor's maximum hit points (func_003A4A80 stores a hit area's maxHp there); check other uses.
