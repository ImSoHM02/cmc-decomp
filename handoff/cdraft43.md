# cdraft43 hand-off (2026-12-02)

Exact: script_op_actor_create_menu_input (game_2E7D50), script_op_entry_fade_in_out (game_2C3500).
Open targets, in order:
1. pick.py from board_grid_init_text down; script_op_card_image_load (needs the card-source fields: battle items,
   cards[].word.id, g_menu_list, g_shop_card_list, g_part_list; script_op_4152E0_2 is its template).
2. anim2d_texture_bytes: try `anim2d_res_texture_bytes` as an inline in keymgr.h (row, log: cdraft43).
3. script_op_edit_pick_number and snd_load_queue_update: both open with a once-only init guarded by a byte
   (function-local statics); exact needs the static placed at the game's .bss labels.
4. node_clone_actor (igRef chains, no matched twin).
Worked: wrap-around steps as `if (x != 0) x--; else x = N;` (beqzl); the last test as `||` with the jump inside;
`break` (not `return 0x80`) inside a fall-through step switch; `bool` flags; loop index declared first.
Avoid: a shared `entry_chain_set_alpha` prototype in stage.h (units declare it with `u8` or `s32` alpha: overloading
error); the search-loop form of snd_load_queue_update (worse).
Rows: hard-functions.md (anim2d_texture_bytes at the end of Open; script_op_4152E0_2 and snd_load_queue_update
updated), toolchain.md 5.13 (two bullets), matching-log "## cdraft43", game-engine.md (fade opcode).
