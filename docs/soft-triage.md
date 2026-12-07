# Triage of the gates' SOFT findings

`behav_check` prints `SOFT` when it cannot decide. Each line below is a finding someone read
against both the C and the assembly, so a later lane can skip it while the finding and the
code stay as they are. One line per function or shape: `func  shape  verdict  why`.
A verdict of `real, fixed` keeps its line because the rest of that function's `SOFT` items are
still printed.

## Shapes accepted so far

These are the shapes every function read in this table turned out to be, once the operands were
checked. They are candidates for a list, not a licence to skip reading a new function.

| Shape | What it is |
|---|---|
| across a call, exclusive paths | The load and the call sit in different branches; no path has both. |
| leftover argument register | `a1`..`a7` not set for the callee; every caller leaves it unset and the callee reads no such argument. |
| stack addresses differ | Frame layout only; the same local reaches the same call. |
| stack stores, width | A word against four bytes, or `sq` against four floats, of the same value. |
| stack stores, spill | The game spills an inlined constructor's `this` (`0x8C($sp)`); not a local. |
| narrow parameter compare | `u8`/`u16` parameter: the game re-masks and uses `slt`, 2.3 trusts it and uses `sltu` (known difference 1). Callers narrow too. |
| mask's place | The same narrowing, on an argument or a compare, on one side only, of a value already narrow. |
| `?loop` float compare | `while (a < 0) a += 2pi` rotated: ours adds a guard, the game enters at the test. |
| `f0` at return | A float temporary in a function that returns no float. |
| return by `movn`/`movz` | Same two values, chosen by a branch in the game and a conditional move in ours. |

## Functions read

| Function | Shape | Verdict | Why |
|---|---|---|---|
| `script_op_actor_shake` | `v0` at return | real, fixed | At step 5 the game advances the script and returns 1 without counting; otherwise counts and returns 0x80. Ours counted always and returned 0. |
| `script_op_card_list_sort` | store only in the original | real, fixed | `*op == 0` also clears `unk04` and skips the range test; ours left `unk04` and with `count == 0` set `index` to 0xFFFF. |
| `actor_set_card` | store only in the original | real, fixed | Mode 3 also clears `info->unk14`. |
| `script_op_attack_test_setup` | `v0` at return | real, fixed, now exact | A handler in `jtbl_00424660`, whose dispatcher returns its value to the script loop: the game returns 1, ours was `void`. `return 1` gives 100%. |
| `script_op_actor_set_speed` | load across a call | real, fixed | Script bytes read after `actor_stage_entry` in the game, before it in ours. No callee writes them, so the old order was harmless; the local pins the game's order. |
| `script_op_side_copy` | struct copy | real, fixed | `char pad66[2]` made our copy write two padding bytes the game's skips. Header padding removed. |
| `script_op_camera_turn_corner` | across a call; stack stores | fine | Exclusive paths; the y load is overwritten, and the corner constants are stored once the branch is taken. Same bits. |
| `script_op_camera_store_var` | across a call; `?loop`; `f0` | fine | `unk84` is read in the other case of the switch. |
| `script_op_sound_stop` | across a call | fine | `op[3]` is read only on the other path; the call breaks out of the loop. |
| `script_op_board_slot_wait` | leftover `a1` | fine | `track_check_end` takes one argument and its callers leave `a1` unset (`script_op_entry_track_wait`, `actor_play_next_clip_object`). |
| `cam_anim_step` | one more read of `flags` | fine | Ours duplicates `lw v1,0(s0)` into both arms of the merge; each path reads it once. |
| `script_op_item_list_sort` | loop; mask; compare 4 | fine | The mask is on a 9-bit field; case 4 merges with `default` in ours. All six calls checked. |
| `removeDataPump__14igDataPumpInfoFP10igDataPump` | leftover `a2`, `a3` | fine | `ig_object_release` is a release: `this` only, its one virtual is the meta getter. |
| `clip_set_content_take_pumps` | leftover `a1` | fine | The same release. |
| `cam_anim_get_view` | leftover `a4` at `node_visit_tree` | fine | `node_visit_tree` never reads `t0`; its callback `camera_search_found` takes two arguments. |
| `entry_place_between` | stack addresses; four stack stores | fine | `dir` at another slot; the four differences and `dir.v[1] = 0` are the game's, operand for operand. |
| `entry_place_at_camera` | stack; spill of `a0`; lost track | fine | The whole body read: same offsets, `scale`, and the normalise inlined. |
| `script_op_actor_fade_color`, `script_op_actor_fade_diffuse` | stack bytes | fine | `from` and `to` swap slots; saturation the same. |
| `script_op_screen_sprite_fade_alpha` | stack bytes against a word | fine | Ours copies the colour as a word, then sets `a`; the game copies four bytes. |
| `track_set_alpha` | stack `sw` against `sb` | fine | The callee reads one byte (type 1) at that address: the low byte of `alpha` either way. |
| `script_op_fog_off` | `sq` against four floats | fine | 16 bytes of `D_00493650`. |
| `actor_step_to_free_cell` | stack store; `v0` | fine | All four neighbours and `dist` staying at 2.56e10 read and equal. |
| `stage_lights_set` | stack spill; lost track | fine | The spill is the inlined `made`; `c.w` goes through the stack in the game. |
| `stage_entry_create_clip_list` | stack spill | fine | Inlined constructor's `this`. |
| `flag_set_number`, `flag_get_number`, `flag_inc_number`, `flag_dec_number` | narrow parameter | fine | `u16` count. `max` fits in 16 bits for `count <= 16`. |
| `script_resolve_ref` | switch bias | fine | Jump table in order; `arg` returned unmasked in both. |
| `board_square_colour` | narrow parameter | fine | `x`, `y` are `u8`. |
| `actor_spawn` and its callers `script_op_actor_add`, `script_op_actors_spawn_from_file`, `script_op_actor_clone` | mask's place | fine | `u8` parameter. |
| `battle_attack_settle` | `0 < bit` against `bit == 0` | fine | A one-bit field. |
| `actor_card_mask_allows` | return by `movz` | fine | `mask & (1 << x)`, operands the same. |
| `script_op_side_sync_menu` | lost track | fine | `pageBase` inlined; every mode read. |
| `script_op_ai_lists_clear` | loop unrolled | fine | Eight bytes each of four arrays, row stride 0x2E. |
| `script_op_ai_find_near_actor` | lost track | fine | Clamps and bounds in the game's order. |
| `script_op_actor_show` | boolean | fine | `movz` against a compare. |
| `actor_element_variant_id` | `v0` one side | fine | `u16` return, both paths equal. |
| `script_op_4157B0_32`, `script_op_4157B0_53` | `?alt`; `v0` | fine | `moving` and the return values read. |
| `actor_element_bonus` | `v0` | fine | Both returns multiply by `scale`. |
| `actor_resolve_code` | `v0` | fine | The game inlines `actor_find_by_owner`; its asm is the same loop. |
| `ai_crit16_value` | `v0` | fine | `best` is an `s16`, always sign-extended. |
| `ai_crit10_score`, `ai_crit26_score`, `ai_crit38_score`, `ai_crit49_score` | `v0` by `movn` | fine | 0 or the score, by the same compare. `ai_crit38_score` and `ai_crit49_score` by shape only. |
| `script_op_actor_view_angle` | `?loop` float | fine | The same wrap as `script_op_camera_store_var`. |
| `script_op_screen_light_setup` | `-1 <u x` | fine | Always false; ours folds the game's dead clamp. |
| `snd_effect_off`, `snd_set_master_volume` | `?loop` against `or` | fine | `core | 0xB80`; the second by shape only. |
| `script_op_jump_no_unplaced_cards` | loop `u8` | fine | Counter and bound. |
| `script_op_list_sort_key_step` | narrow compare | fine | `value >= 4` wraps to 0, `0` wraps to 4. |
| `snd_voice_cancel_queued`, `script_op_msg_wait` | loop | fine | Ring walk, the same stride and wrap. |
| `script_op_anim2d_wait_end` | boolean | fine | `movz`, then the same two tests. |
| `script_op_cam_anim_from_actor` | lost track | fine | `pick` semantics at the end of the walk read, including `pick > 0`. |
| `script_op_actor_select_next_other` | walk | fine | All `continue` paths read. |
| `script_op_count_live_actors` | `?loop` | fine | A `u8` count. |
| `clip_unlock` | stores only in the original | fine | The game inlines `clip_tick` (row in `hard-functions.md`); ours calls it. |
| `layer2d_unit_copy` | store only in the original | fine | The game stores the byte at 0xD8 twice; once is the same. |
| `board_highlight_rebuild` | store only in the original | fine | `return UnkObjRef()`: the increment sits behind a test of a null it just stored. |
| `card_poll_sync` | store only in ours | fine | Every case read against `jtbl_00459D20`. |
| `ai_weigh_attack_criteria` | store only in the original | fine | The game unrolls by 8 and finishes by 1: 0x10..0x1E. |
| `func_00342ED0` | walk one side | fine | The null branch is unrolled in the game. |
| `func_00321470` | compare only in the original | fine | An empty counting loop the game kept. |
| `stage_entry_create_part` | `end - start` | fine | The `for (;;)` is the game's: `beq` back to the top. |
| `fader_update` | lost track | fine | The game keeps the `1.0f *`. |
| `scene_draw_object_lists` | store through a walk | fine | `units[n++]`. |
| `snd_stream_free_blocks` | `sll 10` | fine | `space / 1024 * 1024`. |
| `getKeys__16igDataPumpSourceFlPlPiPlPiPl` | store to `a5` | fine | Clamp stores in each arm in the game, once after in ours. |
| `ai_crit20_score` | `sra` of a merge | fine | `Element_affinity`'s `s16` return (read in full against the assembly). |
| `ai_reset` | compare only in the original | fine | The game unrolls the clearing of 53 scores; the two counts are the same. |
| `sprite_init` | compares only in the original | fine | Two empty loops the game kept (constructors with nothing to do); `func_00100270` gets `sprite + 0xA0`. |
| `msg_line_length` | compares through `?loop` | fine | Every case read against `jtbl_00441860`. The `0x16` loop keeps its test-first shape: the game spins on it too if the word isn't 0xFFFF. |
| `msg_line_compile` | 31 lost-track items | fine | Every arm read: the game's `if` chain is our `switch`, with the same lengths (0x10 and 0x18 add 2 to `len` and 3 to `dst` in both). |
| `image_copy_rect8` | stores only in the original | fine | The game unrolls the row copy by 8. |
| `actor_reset`, `actors_init` | stores or a compare only in ours | fine | The game unrolls the 8-entry clears; every offset read. |
| `actors_update` | stores only in the original | fine | Our struct copy loops by word, the game copies the 12 floats and the flags: the same 0x34 bytes. |
| `layer2d_unit_create` | `*slot` lost track | fine | The game keeps the allocation and ours stores the constructor's return, but `layer2d_unit_init` returns `this`. |
| `card_sum_write`, `card_sum_check` | `?loop`, `?alt` | fine | Sum loop unrolled by 8; the sign-extended `xor` and the 0/1 return read. |
| `script_op_jump_on_turn` | walk one side | fine | Assembly read: `op` is re-read per pass in both. |
| `script_op_song_volume_ramp`, `script_op_song_volume_ramp_kind` | `ltu` against `lt` | fine | Both sides mask the value to 16 bits first. |
| `script_op_side_var_copy` | range test against two compares | fine | `which == 3 \|\| which == 2`, folded by ours. |
| `light_set_alpha`, `anim_track_create_anim`, `anim2d_key_apply_image` | stack addresses | fine | Two locals in swapped slots. |
| `sprite_animate_corner_color` | `?alt` | fine | The clamps read in full; `first` and `last` agree. |
| `battle_screen_actor_effect_text` | a mask's place | fine | `text` is `u16`; masked at the merge in ours, at the compare in the game. |
| `anim2d_res_on_loaded`, `anim2d_res_on_loaded_mark` | `ltu` against `lt` | fine | Two `u16`s: the game's `slt` on zero-extended values, our compiler's `sltu`. |
| `actor_level_reached` | `ltu` against `lt` | fine | A byte against a 4-bit field. |
| `ai_crit22_score` | one compare only in ours | fine | The compare against 0 is the game's own (comment in the C); both `abs` tests read. |
| `ai_crit41_score` | `sra` of a merge, `[?]` compare | fine | `Element_affinity`'s `s16` return and the `Bonus_best` loop, read in full. |
| `msg_buf_put_number`, `msg_buf_put_digits`, `func_0030AC60` | `ret(__udivdi3) eq 0` only in the original | fine | The digit loop is rotated in the game; `UnkTextBuf_putNumber` read in full. The template `D_004FDFD8` is `.bss` and no code writes it, so `{0}` is right. |
| `msg_buf_put_number_marked`, `msg_buf_put_digits_marked` | the same | fine | `UnkTextBuf_putMarkedNumber` read in full, the mark's two bytes included. |
| `script_op_actor_copy_transform` | lost track | fine | Both switches and the loop tail read. |
| `script_op_actor_move_pad_choice` | a mask's place | fine | `u16` compares of `fptoui`. |
| `actor_list_cmp_camera_distance` | `f0 at return` | fine | Comparator's three-way chain read; not a float return. |
| `script_op_song_start`, `script_op_song_restart` | `?alt` | fine | All five `snd_queue_command` calls read; ours has the same values in the same order. |
| `script_op_sound_play` | two calls swapped | fine | `kind >= 0x80` against the game's `kind < 0x80`: the arms are inverted, the values agree. |
| `script_op_sound_play_if_loaded`, `script_op_msg_load_group`, `script_op_layer2d_load` | a mask's place | fine | `u16` variables, masked where they're set or where they're used. |
| `stage_entry_create_parts` | `?alt` | fine | The same masked id on both sides. |
| `group_wrap_children`, `group_take_children` | ternary count | fine | Assembly's branch is our `movz`. |
| `layer2d_unit_rebuild` | `?alt` | fine | `dirty`, the two constructors and the row move read in full. |
| `anim2d_key_apply_unit`, `anim2d_key_apply_anim` | `?alt` compare | fine | The bounds-checked enable byte of `case 15`, read in the game's merge form. `anim2d_key_apply_unit` read in full; `anim2d_key_apply_image`'s cases read against its calls and loads; `anim2d_key_apply_anim` only `case 15`. |
| `vtx_write_points_2d`, `vtx_write_points`, `vtx_write_rect` | a4, a6 at `unk68` | fine | Leftover registers: the call takes two arguments (`vtx_write_points` by the finding and its twin). |
| `board_move_range_update`, `board_effect_range_update` | a5-a7 at the step call | fine | Leftover registers: `steps[0](actor)` takes one (`board_effect_range_update` by the finding and its twin). |
| `stage_find_id`, `stage_entry_stop_chain`, `pose_follow`, `next_power_of_two` | a compare on one side | fine | Loop shape only; `stage_entry_stop_chain` read in full (14 calls on both sides). |
| `script_op_layer2d_rotate`, `script_op_layer2d_move`, `script_op_layer2d_scale`, `script_op_camera_anim_set_angles`, `script_op_screen_sprite_scale`, `script_op_screen_sprite_turn`, `ai_crit11_score`, `ai_crit25_score`, `ai_crit39_score`, `ai_crit40_score` | `f0 at return` | fine | A temporary left in `f0`: these return an integer status. |
| `script_op_camera_set_points` | a2 at `operator_new` | fine | A leftover register. |
| `script_op_camera_anim_time`, `track_set_frame` | `__divdi3` arguments | fine | The game's shifts multiply by exactly 1000000000; a2 and a3 are the 60. |
| `script_op_board_slots_move`, `battle_obj_bottom` | `f0 at return` | fine | Assembly read; `battle_obj_bottom` really returns the float. |
| `script_op_vibrate_start_wait` | `f0 at return` | fine | Ours has the same `c.le.s` and branch. The `> 0.0f` that returns 0x81 is the game's. |
| `script_op_actors_remove_all` | `f0 at return` | fine | Status 0x81 on both sides. |
| `board_grid_resize` | stores through a walk | fine | Field copies, same offsets. |
| `script_op_stage_flags_clear` | `and(0xff)` at an argument | fine | The game's `s1` is a `u8` too. |
| `special_id_get`, `special_id_set` | `lt` against `ltu` | fine | The game's `u16` compares are signed on a zero-extended value. |
| `snd_rpc_call` | store across a call | fine | The store is before `sceSifCallRpc` on both sides, only in another block order. |
| `init__23igPsx2ControllerManagerFP8igWindow` | stack address | fine | Two locals in swapped slots. |
| `script_op_objs_move_by` | `lt` against `ltu`, `?loop` | real, fixed | The game's loop counter is an `s32` that indexes through a `u8`: with `last` 0xFF ours never ended. Other items: `fptosi` calls. |
| `ai_plan_same_card_attacks` | `values[i] - values[j]` compared `lt 0` only in ours | fine | The `slt` is `abs`'s sign test feeding a `movz`, not a branch. Ours computes `subu s2` before the x compare and puts `slt v0,s2,zero` in that `bne`'s delay slot, repeating it on the z compare's fall-through, so both paths reach `neg`/`movz` with the sign of the same difference. The game computes `subu s4` in the x compare's delay slot and again on the fall-through, then `slt v1,s4,zero` after the merge. Same value on every path, and `best` is set from the same `abs`. |
| `msg_buf_put_number_capped` | `and(a2,0xff) eq 0` and `?loop eq 0` only in the original | fine | The over-range loop's `flags & 0x800` test: the game recomputes `andi v1,s0,0x800` in the back branch's delay slot and tests it with `beqz` at the body's head, ours tests the same mask hoisted into `t0` before the loop; `s0` is not written in the loop. Both enter at the `slt i,width` test after a `b`. |
| `msg_text_height` | `lt 0x20`, `?loop eq 0` and the 0xFFFF compare only in the original; the jump-table range compare lost track | fine | The game computes `slti at,c,0x20` twice (the second before its `beql`), and an unreachable `addiu s2,s2,1` (0x30F2F4, no label, after `b .L0030F0A4`) sits before the 0x16 loop's head `.L0030F2F8`, which the checker walks into; the jump table reaches the loop at its label in both. The range test is `addi -0x10`/`sltiu 0x10` in both. |
| `msg_line_width` | `lt 0x20`, `?loop eq 0` and the 0xFFFF compare of p[1], p[2] only in the original; the jump-table range compare and both glyph-width loads lost track | fine | As `msg_text_height`: the game computes `slti at,c,0x20` twice (0x30EC28 in the `c < 0x10` test's delay slot, then 0x30ECAC before the range test), and an unreachable `addiu s3,s3,1` (0x30EE98, no label, after `b .L0030EC04`) sits before the 0x16 loop's head `.L0030EE9C`, which the checker walks into as a step; the loop's exit jumps back past the main loop's `lbu` (0x30EEBC's slot), so the reloaded character is `?loop` there. Both read the width byte at 0x30C + style * 0x2000 + code * 2 and step the same counts. |
| `script_op_ai_pick_actor` | lost track; mask's place | fine | The bare-actor store to g_current_actor: the game stores its re-masked copy of `choice` (`andi v1, a2, 0xFFFF`), ours `choice` itself, already masked by the same `andi` after the call; the same byte. |
| `cam_anim_load_clips` | lost track | fine | `last` is the clamped `entry` in both: the game clamps `a3` in place and copies it to `s7`, ours sets `s7` from a ternary; the compare is `last < first + loadCount` on both sides. |
| `cam_anim_base_matrix` | stack addresses; lost track | fine | The matrix, offset and direction locals sit in other slots; the three angles reach `ig_matrix44f_make_rotation_angles` from the same six wrap loops on both sides, ours with each loop's test copied before it (`?alt`), the game's jumping to its test (`?loop`). |
| `script_op_attack_pair_place` | stack addresses | fine | The matrix copy and the three position arrays sit in other slots (the game has the copy below the arrays); each call gets the same local it fills. |
| `pads_store_stick` | compare only in the original | fine | The game's extra `slti` compares (`y < -64`, `x < 0x100`) are the copies it keeps after filling a branch slot with them (known difference 19): unreachable after a `b`, or repeated on both paths into the same test. Same values reach the same stores. |
| `snd_load_queue_update` | across a call, exclusive paths | fine | The free of a slot in an unknown state is its own switch branch, laid out by the game after the DMA path and by ours before it; no path runs both. |
| `script_op_card_marks_clear_all` | loop unrolled | fine | The game unrolls the 50-item loop by 8 (`< 0x2A` for the eight-a-pass part, then a one-a-pass tail); the same 50 bytes are cleared. |
| `script_op_4152E0_2` | lost track; mask's place | fine | The entry is a `u16` built from two bytes and masked with 0xFFFF when it is set; ours keeps one masked copy for `file_load_start` and the compare with `D_004935C8[owner]`, the game masks again at the compare and passes the register itself. Both are the same 16-bit value. |
| `script_op_turn_order_choose` | lost track | fine | The store of `randomBelow(2) + 2` to D_005051C5: the game adds 2 after the signed `% 2` joins, ours adds it on each of its two paths (`addiu v0, v1, 2` twice); both store the remainder plus 2. |
| `script_op_shop_card_list_rows` | lost track | fine | The row loop's test `i < rows`: both sides compare the counter with the same twice-masked count (`rows` is a `u8` from the count clamped to 4); the checker loses the operand only. |
| `script_op_side_part_list_window` | mask's place | fine | The mark argument of the four `msg_buf_put_number_marked` calls (`u16 mark`): the game passes `rows * 0x30 + 0x2C` sign-extended from 16 bits, ours the same `s16` masked to 16 bits; `rows` is at most 6, so the value (0x2C to 0x14C) is positive and both registers hold the same number. |

`script_op_msg_wait` and `script_op_4157B0_53` are now read against the whole assembly (softtriage2): every return status, the
ring-buffer walk and the actor offsets agree.

Struct copies through a type with a `padNN` member (softtriage2): a heuristic over every `char pad` type and every by-value
assignment in `src/game` found no copy besides `UnkBattleSide`, already fixed; the other hits are scalars with the same name.

`u8` counters in inclusive loops (softtriage2): `script_op_objs_move_by` was the only one; the other 12 `i <= last` loops in
`src/game` count in `s32`.
