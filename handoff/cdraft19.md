# cdraft19 hand-off (2026-11-21)

Fixed: the false label D_003B3960 is `D_003F3960 - 0x40000` (config/reloc_addrs.txt pairs, plus
`fold_003B3960` in config/ignored_addrs.txt: the reloc lines alone leave the `alabel`); a fold into
code needs both. Exact: script_op_424660_12 (game_3B1960, 784 bytes; lever `u8 found`).
Guarded: script_op_menu_actor_toggle_pick (22 diff, colour), func_0037C660 (82 diff, frame: the game
keeps `&tmp.list` in s8; the automatic `UnkActorTemp : ActorBase` object gives both destructor calls).
Avoid: `u8`/`bool found` in func_0037C660 (andi masks, equiv WARN); `u16 id` in toggle_pick (a copy).
Open targets, in order:
1. func_002B3B80 (game_2B2C00; CamNode matrix code, m2c draft by address, not started).
2. script_op_actors_remove_by_clip, script_op_4594B0_40 (difference 19), file_init/file_decompress.
3. pick.py from board_mesh_add_top (game_3B8680) on; build/cdraft19/d19.py NAME... counts dead copies.
Scripts: build/cdraft19/ (cdraft18's set with R = this worktree, plus put37.py).
Rows: hard-functions `script_op_menu_actor_toggle_pick`, `func_0037C660`.
