# typename24 hand-off (ActorBase ends at 0x1C4; FogSet, MouseEvent, CLUT entry, BoneNameList)

Done (byte-identical): ActorBase ends at 0x1C4, Actor holds 0x1C4-0x20F before its list; game_2A7270's
fog set globals and calls typed `FogSet *`, `UnkEvent` -> `MouseEvent`; game_38C400's `UnkNodeColor` gone
(`u32 *` CLUT entries, entry 15); `BoneNameList` and `actor_build_remap`'s prototype in stage.h replace
UnkTime, UnkTime2D9, UnkTime37; rows for the rotate helpers (`math_rotate_axis_deg`, `math_axis_rotation_deg`).

Open, in order:
1. The UnkPlacementEx -> ActorBase fold. The explicit member-initialiser copy cannot name ActorBase's
   arrays (0x108 `unk108[4]`, 0x170 `skills[1]`) and needs 0x134-0x16F as one member (refused while it
   costs `script_op_points_add_actor_gain`'s score). Either struct members for those spans, or an implicit
   ActorBase copy emitted out of line after `script_op_show_attack_bonus_stats` (needs that function in C).
   The symbol row `__ct__14UnkPlacementExFRC14UnkPlacementEx` -> `__ct__9ActorBaseFRC9ActorBase` comes with it.
2. ScriptReg float member: `f32 f` with only the two reads as `.f` breaks the matched
   `script_op_entry_fade_in_out` (its rodata changes); the pun stays listed (cdraft43).
3. Remaining Unk types: `build/typename24/open.py` lists them (UnkVec2f in game_2B2C00 and
   UnkVec2f2B7 in game_2B7750 are the same plain two-float view; igVec2f's copy constructor changes codegen).
Rows: matching-log "## typename24"; game-structs UnkPlacementEx and BoneNameList rows.
