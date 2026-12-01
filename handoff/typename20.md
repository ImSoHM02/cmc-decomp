# typename20 hand-off (g_light_set, clip_get_skeleton, Image2DRect)

Done (byte-identical, no score moved): `g_light_set` is `LightSet *` in game/light.h (users read `->lights[i]`);
row `func_00332D20` -> `clip_get_skeleton`; RectF names confirmed by image_cut_rects; Image2D 0x40/0x42
`width`/`height`; `UnkRectRef33D` folded into `Image2DRect`; image2d_get_corners' bug in handbook 15.
Watch: deleting a typedef in game_33D360 moved a held function (toolchain 5.6, last line); check section order.

Open, in order:
1. UnkPlacement family. `__ct__9ActorBaseFv` (game_2D2310) calls `__ct__12UnkPlacementFv` at 0x0 and
   `__ct__10UnkFloat12Fv` at 0x80/0xB4 and sets nothing past 0x1C0; UnkPlacementEx is 0x1C4 and its copy
   constructor copies an actor. So UnkFloat12 is actor.h's `Transform` (prev/saved), UnkPlacement the current
   Transform plus its matrix, UnkPlacementEx likely the game's ActorBase (0x1C4, not 0x210). A row
   UnkFloat12 -> Transform clashes with the typedef: fold first (Transform gets the class's constructors; check
   copy-construction sites), then the `__ct__` function rows (symbol_addrs 8808-8814), then type rows.
2. UnkTerrain (game_35A5E0): 0x1C-byte records at D_004198EC + 0, 1, 4, 5, 7 * 0x1C (u16 bonus at 0x06 added to
   threatDamage); find the table's start and other users first.
3. Frame clock globals: `g_frame_time` = g_script_options + 0x2C, `D_00493380` (s64) + 0x10, `D_00493398` = unk28.
   About 15 units use their own symbols; folding moves relocation names, so ask the orchestrator first.
Rows: matching-log "## typename20"; handbook 15; game-structs Image2D row. Scripts: build/typename20/.
