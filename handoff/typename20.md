# typename20 hand-off (g_light_set, clip_get_skeleton, Image2DRect)

Done (each byte-identical, no objdiff score changed): `g_light_set` is `LightSet *` in game/light.h (users read
`->lights[i]`); row `func_00332D20` -> `clip_get_skeleton`; RectF names confirmed by image_cut_rects, Image2D
0x40/0x42 `width`/`height`, `UnkRectRef33D` folded into `Image2DRect`, image2d_get_corners' bug in handbook 15.
Watch: deleting a typedef in game_33D360 moved a held function (toolchain 5.6, last line); check emission order.

Open, in order:
1. UnkPlacement family. Evidence: `__ct__9ActorBaseFv` (game_2D2310) calls `__ct__12UnkPlacementFv` at 0x0 and
   `__ct__10UnkFloat12Fv` at 0x80/0xB4 and sets only up to 0x1C0, the size of UnkPlacementEx (0x1C4), whose copy
   constructor script_op_show_attack_bonus_stats uses on an actor. So UnkFloat12 is actor.h's `Transform`
   (pos, rot, scale, flags: the actor's prev/saved), UnkPlacement is the current Transform plus its matrix, and
   UnkPlacementEx looks like the game's ActorBase (0x1C4, not 0x210). A type row UnkFloat12 -> Transform clashes
   with the typedef, so fold first: give Transform the class's constructors and check copy-construction sites
   (an out-of-line copy constructor changes `Transform t = x;` users). Then the `__ct__` function rows
   (symbol_addrs 8808-8814), then type rows.
2. UnkTerrain (game_35A5E0): not looked at.
3. Frame clock globals: `g_frame_time` = g_script_options + 0x2C, `D_00493380` (s64) + 0x10, `D_00493398` + 0x28
   (already `unk28`). About 15 units reference them by their own symbols; folding them moves relocation names
   (objdiff scores by name), so settle that with the orchestrator first.
Rows: matching-log "## typename20"; handbook 15 (image2d_get_corners); game-structs Image2D row.
Scripts: build/typename20/ (check.sh, order.sh: one unit's section order).
