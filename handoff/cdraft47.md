# cdraft47 hand-off

Open targets, in order:
1. `script_op_4243C0_60` (game_3A63C0): still assembly. Its hard-functions row holds the full draft recipe (330 diff). The blocker is the stack position copy: find the POD view of the actor's first 16 bytes, then the cell table's stack slot. Commit only once equiv_check has no WARN.
2. `script_op_actor_remove_effect` (game_2E2C60, 60 diff): the `lui`/`ori` constant `g_scene + 0x185DC` before the step-12 loop, then step 3's colouring.
3. The item-3 retries, not tried this time: `script_op_element_choice_list_rows`, `ai_decide_exchange_move`, `script_op_turn_order_choose`, `anim2d_key_msg_battle_objs_move`.
4. Guarded drafts to refine (rows at the end of the Open table, `log: cdraft47`): `script_op_pick_list_build` (13 diff, the closest), `script_op_move_stage_id_along_line`, `script_op_board_entry_load`, `script_op_add_marked_actor_parts`, `script_op_card_list_window`, `script_op_shop_card_list_rows`, `script_op_side_part_list_window`.

What worked: menu fields through one object (`g_menu_list.marks.menu.*`) for store order; `UnkTempActor` for stack actors; `u32` operands for repeated unsigned conversions; a scan's first bound test written as `if (first in range && none)`.
Avoid: class-typed position copies where the game keeps a stack copy (2.3 drops the slot, toolchain.md section 5).
Rulings pending: `board_entry_unlink` declared `s32` at its caller (its body has no return statement); the one-object menu spelling; `node_visit_tree`'s callback as `void *`.
`Board_isValid`, `Board_entry` and `Stage_entry` are unit-static copies in game_2CB350 and game_35A5E0. They belong in a shared header before `script_op_4243C0_60` or `script_op_edit_board_entry_anim` use them.
