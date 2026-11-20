# read29 hand-off (naming game_2B2C00)

Rows: `config/renames.tsv` block `# read29, 2026-11-20` (anim_*, camera_node(s)_*, game_init/game_frame, rand_init).

Functions left unnamed, in order:
- func_002B3B80 (mode 5 of camera_node_update; matrix work with func_002B03F0, math_angles_to_direction).
- func_002B41A0 (second half of func_002B3F50; line2d_intersect on the points).
- func_002B4C10 / func_002B4C20 (second colour at 0x188 and int at 0x18C; set together by script_op_4153F0_5).
- func_002B7700 (divides v by the length of dir; only caller func_002B41A0).
- func_002B7480, func_002B74C0: out-of-line Alchemy inlines (igObject release, igObjectList::setObject); need mangled names (ruling read1).
- D_0048F844 (set to -1 by anim_init, read by anim_start), D_0048F840 (0x40C-byte block: bit map at +0xC, cursor at +8).

Field proposals for include/game/stage.h (UnkCamNode, shared header, not edited):
- unk150 fov, unk154 nearZ, unk158 farZ, unk15C aspect (func_002B3060 -> func_001DAB70(m, fovX, -1, aspect, near, far)).
- unk160/unk164 screenOffsetX/Y (func_002B2DF0), unk168/unk16C pointsOffsetX/Y (func_002B3F50).
- unk190/unk19C shakeFrom/shakeTo, unk1A8 shakeTimer (func_002B4710).
- unk188 color2 (type 2, script_op_4153F0_5), unk18C unknown int.
- UnkVtxUv (forward-declared in stage.h, defined in game_2B2C00 and game_312140) holds screen x/y points, not u/v: rename the type to Vec2Point or similar and the fields in game_312140 too.
