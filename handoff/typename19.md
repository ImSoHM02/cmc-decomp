# typename19 hand-off (board 0xE4, func_00332D20, clip_is_ready)

Done (each byte-identical, no objdiff score changed): Board 0xE4 is `igRef<igGroup> refE4`; board_clear's loop is
`i < board->refE4->getChildCount()` with `board->refE4->removeChild(i)` (AttrSetView and UnkCountList gone).
func_00332D20 is declared once in game/track.h after Clip, as `extern "C"` (a plain C++ declaration links as
`func_00332D20__FP4Clip` and the INCLUDE_ASM callers fail to link). game_2AB7A0's `UnkStageClip_shown` is
`clip_is_ready` in game/track.h (flag 2 from clip_set_content, flag 0x20 from clip_update; handbook line).

Open, in order:
1. Image2DRect bounds (game_33D360): the names follow RectF's, and texture_cut_image confirms RectF width = 0x8 - 0xC,
   height = 0x0 - 0x4 (so 0x0 bottom, 0x4 top, 0x8 right, 0xC left). image2d_load sets Image2D 0x40 = max RectF 0x8
   (width) and 0x42 = max RectF 0x0 (height). image2d_get_corners compares Image2DRect 0x10 (RectF 0xC, left) with 0
   or 0x40 and 0x04 (RectF 0x0, bottom) with 0 or 0x42: with these names no non-empty piece matches corners 1-3, and
   corner 0 needs bottom 0. Either RectF's names are off (decode image_cut_rects' four swc1 at 0x33C9xx: which loop
   value goes to 0x0/0x4/0x8/0xC) or get_corners has a bug. Decide that before naming 0x40/0x42 (width/height).
   UnkRectRef33D (image2d_rect_copy's view, same layout) names 0x04/0x08 top/bottom, the other way round from
   Image2DRect: make it Image2DRect once the names are settled.
2. UnkPlacement family: symbol rows first (config/symbol_addrs.txt 8808-8814, `__ct__` names; not in this lane's
   files), then type rows; game_2E7D50 806-830 and game_2D2310 1530-1544 use them.
3. UnkTerrain (game_35A5E0). Scripts: build/typename19/ (check.sh: split, OK build, objdiff compare).
