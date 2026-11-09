# game65 hand-off (2026-11-09)

Base 87c942b. Read `docs/matching-log.md` "## game65" and the row of func_0033CD70 (game65).

Done:
- igImage slot 0x58 has its real signature `vfunc58(igImage* source, int x, int y,
  unsigned short width, unsigned short height)`; symbol `vfunc58__7igImageFP7igImageiiUsUs`
  (config/symbol_addrs.txt and the INCLUDE_ASM line in alchemy_1911B0.c). Only igImage has the
  slot (igFileImage/igMemoryImage inherit it). Build byte-identical.
- func_0033CD70 committed as a NonMatching body (game62's h_4, 11 of 145 diffs).

Open, in order:
1. func_0033CD70: head (game copies rect a2 first, flags in a2) and argument load order of
   createTexture/loadTexture (game left to right). No effect from: `flags` local, `image` local,
   wrapping the body in `if (!(flags & 1))`, member function `UnkTexSlot::cut`. Dump
   (`build/game65/dump.sh game/game_337FF0 func_0033CD70 build/game65/h_4b.blk`; h_4b is the
   body without @head, since the unit now has the head) shows IR copies a1, a2, a0, then the
   flags load. Next: find what puts the a0/a1 copies after the load.
2. func_003A9A30 (56), func_00331140 (6: `mwdump_read --sim --what renum:v36:v44` on game60's dump),
   func_003AA6C0 (39; dump the two divisions).
3. func_002D64C0, func_003C2690/3030, func_0035DFA0, func_003320F0, then the untouched list
   (func_002D2730, func_0030F440, func_002D24B0, func_002D8660, func_002F72B0, func_002D9120,
   func_002E1860, func_002DA1B0).

Scripts (build/game65/): dump.sh, sub.py (from game62, paths changed), guard.py, waitfor.sh
FILE PATTERN [MAXSEC] (waits for a background build's output), mk6.py/mk7.py (variants).
CPU: owner asked for `ninja -j1`, one build at a time, gates once at the end.
