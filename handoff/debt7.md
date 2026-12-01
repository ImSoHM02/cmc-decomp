# debt7: shared prototypes and types (S11)

Lint counts at ba5708c7 -> end: functions declared in several units 497 -> 334, unit prototypes
3362 -> 2951, types defined twice 16 -> 10, local prototypes of header functions 9 -> 13. Every
commit byte-identical with objdiff scores unchanged. New headers: game/sort.h, game/random.h.

The four new local prototypes are header views kept for the code: game_2A7270 keeps
light_set_color (the only line of the braced extern "C" block before scene_objects_create;
empty, scene_objects_delete's code moves by 819 bytes), battle_mgr_create and anim2d_mgr_create
(its NON_MATCHING game_systems_update declares g_battle_mgr and g_anim2d as void *, so battle.h
and keymgr.h cannot be included); game_33D360 keeps scene_load_matrices in its NON_MATCHING block
(empty, image2d_bank_draw_quads's base score moves 96.14 -> 98.67). They need a ruling.

Open: forms that disagree: camera_node_set_points (u16 time/mode in callers, igVec2f * and s32 in
the draft), battle_obj_create (u8/u16 vs s32), battle_find_card_combos and
board_attack_highlight_build (s32 (void) on game_38C400's and game_3654B0's one-line lists),
plus the brief's entry_link_*, file_load_*, actor_set_card and xform_* families. Types: DebugFont
(game_35A5E0's 0xC-byte view is another object than game_2A7270's font), UnkDriverDatabaseValue,
the Ps2 views of alchemy_241750/251940/246400/23DC20. Next one-form game functions: pads_set_flags,
image2d_bank_*, file_queue_create, the light.h set (stage_lights_*, lightset_*), then the Alchemy
func_ meta-field helpers of alchemy_1169E0 (7-8 units each).
