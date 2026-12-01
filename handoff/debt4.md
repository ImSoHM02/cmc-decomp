# debt4: shared prototypes and types (S11)

Lint counts at 7b448c26 -> end: local prototypes of header functions 112 -> 10, duplicate types
21 -> 16, unit prototypes 3573 -> 3363, functions declared in several units 516 -> 495. Every
commit byte-identical with objdiff scores unchanged.

Header views kept (S18 candidates, codegen needs them): game_2E7D50 declares flag_set,
flag_clear, flag_toggle with s32 and flag_inc/dec_number with (s32, u8), game_3AC190
flag_get_number returning s32; with flags.h's u16 forms 2812 bytes differ. Neither can include
flags.h while it keeps its own forms (C++ overload error).

Open: types AngleTable (field `values` vs `v`), CdFile (one copy lacks `flag`), DebugFont, IntNode,
PlayerCharData, UnkPadView, UnkMenuFlags, UnkDriverDatabaseValue, the Ps2 views of 241750/251940.
Prototypes: entry_link_flags/next (void * in five units, EntryLink * in the definer);
entry_chain_track_setup (UnkEntryLink * in game_35A5E0); the xform_* family, file_load_start,
file_load_take and actor_set_card have several pointer or integer forms each. game_2D2310 keeps
its file_load_done copy: including fileload.h there moved script_op_actor_clone's guarded score.
Next one-form functions without a header (most units first): rand_n, light_set_color,
anim2d_mgr_create, cam_pose_copy, camera_node_enable, clip_tick, packet_put_box, sort_*.
