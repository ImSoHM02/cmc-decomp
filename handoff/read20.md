# read20 hand-off (game_3B8680, naming)

Rows: `config/renames.tsv` block `# read20, 2026-11-20` (file queue, key message handlers, movie player, text readers, movie globals, types FileReq/FileQueue/MovieBuffers/MoviePacket). Handbook 9.1 has two read20 lines.

Functions left unnamed, in order:
1. func_003B99D0 (message 2): moves g_battle_mgr's objects 0x8/0xC/0x10 in or out (func_003061A0 keys, x 0x280/-0x280) and shows a message; name once those objects are known.
2. func_003B9EB0 (message 5) and func_003B9F20 (message 7): flag 0x200000 against g_anim2d data word 6; Anim2D word 0xD8 halves. Roles unknown.
3. func_003BA1B0, func_003BA450-func_003BA5A0: camera-node messages; wait for names of func_002B3E70, func_002B2D90, func_002B2DC0, func_002B3000, func_002B3030 (game_2B2C00).
4. board_mesh_add_wall/board_mesh_add_top (func_003BBD10/func_003BC060): named from their caller only; their vertex layout and D_00424BB0-B4 are not read.
5. func_003B9430/func_003B9440: empty in this build (they receive the anim2d file tables).
6. D_005056F8 (func_003BB040's state) and the SDK routines func_00280270, func_00280290, func_00280FF8 (MPEG decoder: stream data, packet callbacks, decoder callbacks), for the SDK naming lane.

Field proposals: FileQueue 0x2C is a float delay that the struct does not declare (the object is 0x30 bytes; game_3B1960's UnkLoader is the same object, its fields can follow FileQueue's: loadedCount 0x08, count 0x0C, bufUsed 0x10, items 0x14, capacity 0x18, buf 0x1C, bufBlock 0x20, bufSize 0x24, delay 0x2C). game_36EB00's UnkSoundReq is FileReq's view (unk0C -> data). MovieBuffers' unk18/unk20/unk24/unk2C/unk3C/unk44 blocks are not identified.

Scripts: build/read20/fields.py, notes.py, free.py (name-free check of rows.tsv).
