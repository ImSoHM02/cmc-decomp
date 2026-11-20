protocheck1 (2026-11-20): `tools/protocheck.py` lists C-linkage functions and globals declared differently across
units (clang AST, typedefs resolved per unit; cache build/protocheck/) and the ones declared in 3+ units and no header.
docs/building.md "Declarations that disagree", docs/toolchain.md "C linkage hides signature mismatches".
First run: 455 mismatches ([0] object size/array 15, [1] void vs value 108, [2] param count 33, [3] width/sign 143,
[4] return type 21, [5] pointer targets 135), 249 repeats. Report: build/protocheck1/report.txt (regenerate it).
Fixed, 69 prototype lines in 3 commits, return types only where every call in the unit ignores the value
(byte-identical): 44 functions from cam_pose_copy to vtx_write_rect (the commits list them). Parameters left as
they were, so most of these symbols still show in the [3]/[5] rows. D_0048FDB4/B8/BC: mostly lw/sw in the asm, with a few
narrow loads, so 3B1960's s32 is right and 2CB350's u8/u16 reads need a look.
Top [0] rows are splat labels a unit reads as a scalar where others use the array or record (D_00486672,
D_0048FF2E, D_00490680, D_004933B0, D_00500E30, D_005051C0): the array is right; the fix rewrites `D = x` as `D[0] = x`.
g_frame_time is f32 (11 units, game_373860 reads it in float math); game_2B2C00:1255 declares s32 and stores 0: needs a build.
g_snd_queue_current: game_300F70's block-scope externs retype it per function (u8/u16/u32): one header type and casts.
g_pads has four views (u8, UnkFlagsObj, char[], UnkTimedObj): a record for the pad block. g_battle_state_copies,
D_00490680: fold18's (battle state). cam_set_distance in game_2BB7A0 has the float first; the EE ABI makes it link.
Open, in order: 1. the rest of build/protocheck1/voidfix.py's list (prototype-only, like the fixes above); 2. IntList and
IntNode ctor/dtor prototypes declared void in 11 units (the dtor returns this: asm callers use $v0 2/15); 3. move the
top repeats into headers (flag_test 23 units, actor_resolve_code 22, xform_move_to 22, flag_get_number 16);
4. object access width check for asm-only globals (lb/lbu/lh/lw against the declared type).
