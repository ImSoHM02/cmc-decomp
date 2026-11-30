# debt1: m2c `argN` parameter names (S9)

Whole-tree lint S9: 688 at 1d2f4bfc, 236 at the end; every commit byte-identical, objdiff unchanged.
Open, most lines first: game_35A5E0 (14), alchemy_1911B0 (13), game_317E20, game_2A7270 (10),
game_3B8680, game_39B9F0, game_38C400, game_2FC0B0 (9); recount with the lint's "m2c argument" lines.

What worked: a prototype takes the names its function's definition gives each position; a
definition passing `argN` straight to a named parameter takes that name. Check the register view
first: floats and ints in another order shift positions (snd_channel_play_scaled). Parameters no
compiled body reads lose their names (C++); a NON_MATCHING body is no proof, read the asm.
Timing pairs: `frames, mode` (colour/alpha/anim_value_start; mode's low byte = steps - 1, high
bits = flags), `time, mode` for xform moves.

Left as guesses: app_on_key_down/up's first argument (pad_key_down/up reuse it as scratch);
image_load/_q/_bmp's three outputs; anim_start's second (read, role unknown); the highlight
builders' positions 2-3; battle_attack_calc_at's 5th; hit_area_list_assign's byte (unk02);
snd_load_queue_add (unk fields); script_op_framed_box's second; Alchemy vfunc2A0, vfunc1D0 and
createTexture's last arguments, p2LoadTexture's first.
