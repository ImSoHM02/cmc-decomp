# read32 hand-off (game_34A070, game_353BD0: g_battle_screen_ops handlers)

Named (rows in config/renames.tsv, block `# read32`): 28 handlers, all `script_op_<what>`.
Comments added above about 30 functions; handbook paragraph `(read32)` after the ring texts in docs/game-engine.md.

Functions left, in order:
1. func_0034A710 and func_0034BAF0 (named item_list_window*): confirm which screen shows them and what the row mark at g_battle_state + 0x2D8 + 4n is.
2. func_0034A3B0, func_0034A4F0: box around the target's info->unk16 message; name unk16 first (UnkActorInfo, include/game/actor.h).
3. func_003575E0-func_00357950: four rows of a number menu over players[0].unk0C/unk02/unk0E; the screen (deck setup? shop?) and the three fields want names.
4. func_00353810, func_003543B0, func_00358790, func_00359380: card-part previews (D_004934B8); name with the part list.
5. game_353BD0 asm bodies (func_00353ED0, func_003555E0, func_00355970, func_003563C0, func_003569F0, func_003581B0, func_00358AF0, func_00358D70) not read.
6. The many `return 1` entries (func_0034D5E0, func_00359900 ...): no name; they are empty slots of the table.

Field proposals for shared headers (not applied):
- MenuState values[] (g_actor_set.menu): in the number menu, values[0]/[1] are the edited row, [2]/[3] the mode.
- UnkActor.unk15C (include/game/actor.h): exp bonus added to info->exp (func_0034DB50, func_0034D630).
- UnkActor.unk156: a 0/1/2 state; func_0034D630 shows arrows 0x215/0x214 for 1 and moves it to 2 (role not known).

Scripts: build/read32/addcomments.py (inserts comments above C bodies), build/read32/rows.tsv (the row block).
