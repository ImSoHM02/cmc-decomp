protocheck3 (2026-11-21): `include/game/flags.h` holds the eight flag functions with game_317E20's signatures
(flag_set/clear/toggle/test, flag_set/get/inc/dec_number); flag_test left layer2d.h. 24 units include it, their
copies gone. `protocheck.py --hoist` now accepts a name already in `--header` and keeps `--add-include` out of a
unit that declares a header name differently (docs/building.md "Declarations that disagree").
Settled by build (all byte-identical unless said): flag_get_number s32 -> u16 in 11 units (game_3AC190 keeps s32:
u16 changed script_op_exp_award); msg_get's n u16 -> s32 in 2F9AF0/385700/3A63C0/3AC190; g_frame_time f32 in
2B2C00; xform time/mode s32 in 2CF6A0; --fix-returns on fold18's former units (12 lines). Toolchain notes added.
Kept, need code edits or a choice: game_2E7D50's int-taking flag setters (and a flag_test copy there, as it can't
include flags.h); msg_get u16 in 2E7D50/2F8650/300F70/341B00 (they include message.h, so msg_get can't move
there until those calls are settled); xform_* u16 time in 2B7750/2BFB00; same-type `(u16)` casts now left on
flag_get_number calls (2CB350, 2D2310, 341B00, 34A070, 353BD0, 3AC190...) and `& 0xFFFF` in 378090/385700/3B1960.
Open, in order: 1. func_0014F610 (26 copies, all `void (void *)`, agree with alchemy_1169E0's definition): its home
is include/alchemy/igMemoryPool.h, outside this lane's files; 2. g_frame_time (12 units, f32, no header fits:
a game clock header?); 3. xform_move_to/scale_to/turn_to_angles and file_load_take: pointer types differ per unit
(the definitions in game_2AFC10 take XformVecs*/UnkVec4* and return s32 for file_load_take), so the calls need
casts or the definitions retyping; 4. file_load_start (asm-only, s32 vs void * first param).
