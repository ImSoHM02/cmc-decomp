# cdraft8 hand-off (2026-11-20)

Done: `actor_dim_if_cannot_act` exact (entry local); game_2B2C00's `game_systems_create` prototype `s32`;
`snd_channel_stop`, `anim2d_key_msg_screen_rect` guarded (known difference 15); SndSong 0x12/0x38/0x3C/0x40 named.

Open targets, in order:
1. `script_op_4157B0_52` (game_2D9980, 104): bitfields on the 0x240-byte records at D_004FEA30 and D_0048FDE0; read the unit's views first.
2. `anim2d_step_groups`, `ai_select_actors` (104); then the smallest asm-only functions with no row.
3. `snd_voice_song_fill`: needs the split's fake `D_20000001` relocation fixed before any C can pass the gates.
4. `func_00338EA0`: accessor inlines first (row has the plan).

Worked: an `s32 X[16]` command array instead of scalar externs keeps the game's store order.
Avoid: spending tries on `ori 0xFFFF; and` high-half masks (difference 15: guard and move on).
Rows: hard-functions `snd_voice_song_fill`, `snd_channel_stop`, `anim2d_key_msg_screen_rect`, `func_00338EA0` (cdraft8).
Scripts: `build/cdraft8/` (t.sh, ins.py, putbody.py, unguard.py, getblk.py, row.py; R = this worktree).
