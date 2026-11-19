# read2 hand-off (game_30A050, messages and text windows)
Named in config/renames.tsv ("# read2, 2026-11-20"): 57 functions, 1 data, 8 types. Every function
has a comment; handbook 3.17 has the glyph drawing and size tables.
Left, in order:
- func_0030AE40, func_0030B290 (signed/coloured numbers, tables D_00441750/D_00441770) and
  func_0030AC60 (digit glyphs from 0x3F): unnamed.
- func_0030CC60 (900 lines of m2c, per-frame window step): would name UnkTextWindow 0x1A44,
  0x1A4C, the 0x1A50 bits 0-5 and 0x1A54.
- func_0030EB60/func_0030EB80 (state bits 6, 7; func_0030E8B0 toggles 7 and marks the owner).
- UnkGlyphSet 0x04 (a second UnkIntList), 0x14, 0x1C-0x24; UnkTextBuf 0x0C; UnkMsgInfo.value.
- D_00416420/D_00416540/D_00416660 (base glyph widths, heights; func_0030BFD0) and D_00416980:
  which glyph codes each entry covers.
Other headers: game_300F70's UnkMsgWindow300 is a view of UnkTextWindow; it could include
game/message.h. Build the objdiff base object (ninja build/objdiff/src/game/game_30A050.c.o) after
field renames: the guarded bodies compile only there.
Scripts: build/read2/addcomments.py, build/read2/rows.txt.
