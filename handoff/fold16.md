fold16 (2026-11-20): hit grid, StageEntry names, g_side_bonus labels; byte-identical.
Done: `HitGrid` (hitarea.h) replaces game_39B9F0's UnkHitArea and game_3A63C0's UnkHitAreaView/UnkValueTable;
`extern HitGrid *D_005055C0` is declared once there (game_35A5E0 also uses hitarea.h for g_hit_areas now).
StageEntry gained game_337FF0's names (0x16C linkedSlots, 0xFA clipSlot, 0xFE, 0x100 remap, 0x104 remapCount,
0x11C lists); UnkOwned33B is StageEntry. g_side_bonus has `size:0x8` and 28 reloc lines (build/fold16/relocgen.py).
Known drop: game_3A63C0 script_op_hit_area_test_current (guarded) 89.31 -> 84.25 once D_005055C0 is HitGrid*;
only the D_0049C030 load moves (target loads it into v1 before `lui 0x42f0`). Not the include position, not a
cast, not `!= 0`: the pointee type of D_005055C0 itself. Its hard-functions row needs that note (not in my files).
Open, in order:
1. UnkActor2 stays a view of StageEntry (its comment): 0xC8 is a raw pointer retained/released by hand in
   actor_set_held_object (StageEntry: igRef released by stage_entry_delete), 0xD4/0xD8 igObject** arrays of 11
   (StageEntry: s32; other units' unkD4/unkD8 users are other types), 0xB4/0xC0/0xC4 raw pointers.
2. viewclust 7: AnimHeap vs BlockHeap (not started).
3. BoardMarker 0x16-0x2C, 0x5B, 0x5C (fold15's open 1; not started).
Proposed rename: D_005055C0 -> g_hit_grid.
