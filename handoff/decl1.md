decl1 (2026-11-21): readability declarations after protocheck2/3. All commits byte-identical (OK line).
Done: (u16)/& 0xFFFF on flag_get_number dropped in 10 units; game_2E7D50 declares flag_get_number
(u16 return, casts gone) and flag_set_number once (the extern "C" block before script_op_nop_415F10_19;
the top copy had to go, keeping the top one changed 0x2F06E0 on, toolchain.md); func_0014F610 in
alchemy/igMemoryPool.h (29 game copies gone); g_frame_time in new game/clock.h (12 copies gone);
file_load_take returns void * (FileLoad.data, file_load_start_at dest void *; game_2CB350 casts).
Settled s32 (u16 definition not byte-identical): msg_get's n (game_30A050) and xform_move_to's time
(game_2AFC10); the u16 unit copies (2E7D50, 2F8650, 300F70, 341B00; 2B7750, 2BFB00) carry comments.
Open, in order: 1. other units' file_load_take copies (u8 * / void *) into one header once a file
loader header exists (none yet; game_2AFC10's FileLoad is unit-local); 2. xform_* pointer params
(XformVecs*/UnkVec4* vs each unit's own type): calls would need casts, left; xform_scale_to and
xform_turn_to_angles are asm, so their u16/s32 can't be tested; 3. alchemy units' own func_0014F610
copies (1169E0, 18D5C0, 1911B0, 1DDC30) could include igMemoryPool.h; 4. game_3AC190 keeps s32
flag_get_number with (u16) casts (u16 changed script_op_exp_award, protocheck3).
Tool notes: protocheck --hoist --add-include adds the include after the last #include (can follow a
first use in a guarded draft: run ninja -k 0) and duplicated the line in a header that had it.
