# cdraft7 hand-off (2026-11-20)

Done: `actor_refresh_dim` return fix (guarded, one `andi 0xff` left; gate_known fp refreshed);
`game_systems_create`, `scene_objects_create` exact; `anim2d_start`, `script_op_424660_10` guarded.

Open targets, in order (asm-only, no row yet, smallest first):
1. `snd_voice_song_fill` (game_2FC0B0, 84): name SndSong 0x12 (s8 buffer), 0x38 (stream base), 0x3C
   (source), 0x40 (bytes left) in its pads; the 16-byte block copy must give `lq`/`sq`.
2. `func_00338EA0` (game_337FF0, 92): a recursive helper inlined two levels deep (func_00339020,
   func_00339010, func_002C4410 called at the third); write the inlines first.
3. `snd_channel_stop`, `anim2d_key_msg_screen_rect` (96); `script_op_4157B0_52`, `anim2d_step_groups`,
   `ai_select_actors` (104).
4. `actor_dim_if_cannot_act` (guarded): the `StageEntry *entry` local read before the colour stores.

Worked: a written-out `new` with `do`/`while` loops and an `end` local, then declsweep for the order.
Avoid: `for` loops for the game's kept empty construct loops (adds entry tests).
Rows: hard-functions `actor_refresh_dim`, `anim2d_start`, `script_op_424660_10` (cdraft7).
Scripts: `build/cdraft7/` (t.sh, ins.py, putbody.py, unguard.py, getblk.py, lsasm.py; R = this worktree).
