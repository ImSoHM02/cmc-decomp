fold20 (2026-11-21): BlockHeap header, AnimHeap folded, card records are BattleStates; byte-identical.
Done: `include/game/blockheap.h` (HeapBlock, BlockHeap, g_heap_error, heap_* prototypes); game_2B7750 and
game_2B2C00 include it; `g_anim_heap` is a `BlockHeap`, its slots read `(AnimNode *)slot->data` (25 casts).
cardman.h includes battle.h: `CardFile.records` is `BattleState[3]`, UnkCardRecord gone (2E7D50, 3D3290
read `vars.round`, `vars.unk14A/14B`, `vars.playHours/Minutes/Seconds`). cmprep: changed 0.
game_337FF0: the functions that touch only fields both agree on take `StageEntry *` (see the commit).
Open, in order:
1. UnkActor2 vs StageEntry, the rest: users of clashing fields (unk000 at 0x0, scene 0xB4, unkC0, unkC4,
   heldObject 0xC8, unkD4/D8, attrs 0xDC, material 0xE0): func_00339010, actor_node_matrix,
   actor_part_detach, actor_fade_*, actor_make_lists, the request/clip/held/blend functions. All have C
   linkage, so parameter types change without renames; StageEntry would need typed members there first.
2. Parts spelling (fold19 open 4): tried on 37E970's guarded script_op_side_pick_part, worse both ways
   (try.sh: byte view 37 diff; `->parts[part].present` with a part counter 66; `parts[base + i]` 70; the
   load stays `lbu 0xF08`, the index arithmetic changes). Kept the byte view. 38C400's
   battle_card_parts_missing is bare (matched): not tried. Blocks: build/fold20/pick.txt, pick0.txt.
Full build at -j2 takes about 7 minutes after configure --split; an incremental one 3+.
