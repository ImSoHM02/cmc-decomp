# cdraft10 hand-off (2026-11-20)

Done: func_003401E0 (game_33D360, 128 bytes) exact and bare (`UnkRec33D.unk4` typed `u8 *`, used bit `x ? 1 : 0`).
Guarded: script_op_actor_move_forward (7 diff; igVec4f via `operator[]`), ai_select_actors (80; `u16 cost` local),
script_op_cards_store_actor_levels (89; `g_battle_state.parts[0x115 * 5]` + folded relocs in config/reloc_addrs.txt).

Open targets, in order:
1. script_op_actor_move_forward: products stored back through `operator[]` with `v * s` operand order (row).
2. func_00338EA0: row has the source shape (`busy` tested before `if (show)`, inline depth 2, link accessors inline).
3. func_003A3430 (game_39B9F0, 148 lines): a 4-byte colour copied from `entry->unkCC + 0x40` and its byte 3 tested;
   the `s0` flags byte looks like a u8 bit-field local (`andi 0xFD`, `ori 2`, `daddiu 1`). Not started.
4. ai_select_actors, script_op_cards_store_actor_levels: next steps in their rows.
Avoid (compiler differences): func_003C6A80 (diff 20), script_op_424660_19 (16), func_002AA9C0 (7),
file_record_load (field labels D_004870D8..F0 split inside g_file_loader: needs a size on g_file_loader first).
Worked: a typed field instead of a cast at the use fixes base/index colouring; igVec4f `operator[]` gives the
game's per-member pointer temporaries. Rows: hard-functions `script_op_actor_move_forward`, `ai_select_actors`,
`script_op_cards_store_actor_levels`, `func_00338EA0`. Scripts: build/cdraft10/ (cdraft9's set, R = this worktree).
