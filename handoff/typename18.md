# typename18 hand-off (flags.h types, Clip, Image2DRect)

Done (each byte-identical): game_3AC190 includes flags.h (its `s32 flag_get_number` view and the duplicate setters gone; the
two tests are `flag_get_number(0x445, 2) != 0`, which keeps the caller's `andi` with the `u16` return). Clip 0x18 is
`igRef<igSkeleton> skeleton` (func_00332D20 returns it, same bytes). image2d_rect_draw takes Image2DRect (UnkClutQuad33D
gone: 0x58 `colors`, 0x68 `texture`). Image2D 0x40/0x42 commented from image2d_load (the largest RectF 0x08 / 0x00 bound
of its rectangles); not named, since Image2DRect's bound names may be swapped (get_corners compares `left` with 0x40).

Open, in order:
1. game_2E7D50's flag views stay: with flags.h only `script_op_flag_change` and `script_op_flag_inc_dec_number` change
   (an `s32` flag passed with no `andi 0xFFFF`); `u16` locals are worse; `u8 count` alone is fine. Row updated
   (hard-functions.md, game/game_2E7D50 header view). Ruling debt4's text still names game_3AC190: orchestrator to amend.
2. Image2DRect bound names (0x04-0x10) against image2d_load and image2d_get_corners, then name Image2D 0x40/0x42.
3. UnkTempActor stays a view (explicit constructor calls, ruling typename2-era). Next types by open.py: UnkFloat12,
   UnkPlacement, UnkPlaceVec, UnkPlacementEx (mangled `__ct__` symbols: need symbol rows before a rename), UnkTerrain
   (game_35A5E0, no real type found). line2d_intersect's UnkVec2f2B7 is not igVec2f (71 diff, copy constructor).
4. Clip/func_00332D20: game_32E630 and game_337FF0 still each declare it (one C++, one extern "C" in a guarded block).
Scripts: build/typename18/ (check.sh, fdfull.py UNIT + fdf.py FDFOUT v = instruction-only diff, f1-f4.py edits).
