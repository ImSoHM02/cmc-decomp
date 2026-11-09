# game62 hand-off (2026-11-09)

Base 993a8ef. Read `docs/matching-log.md` "## game62" and the rows of func_00331140,
func_003A9A30, func_003AA6C0 (all carry "game62").

Done: nothing exact; docs only (rows, one game-engine fact).

Open, in order:
1. func_0033CD70 (game_337FF0): 11 diffs in try.sh with the block `build/game62/h_4.blk`
   (igImage / igVisualContext virtual calls, slot struct, switch with cases written
   `0x10001, 0x10000, 8, 10, 5, 7`, each its own body). Needs the orchestrator first: igImage.h
   slot 0x58 as `vfunc58(igImage* source, int x, int y, unsigned short width, unsigned short
   height)` plus the matching rename of `vfunc58__7igImageFv` in config/symbol_addrs.txt (without
   it the alchemy_1911B0 vtables fail the build). Left: head move order (game copies rect to s1
   first and loads flags into a2) and createTexture/loadTexture argument loads (game: left to
   right). A function-pointer view gives `v0` calls; the game's `t9` needs real virtuals.
2. func_003A9A30 (56): dump says x/z are spill candidates (degree 27, k = 25); the game's a2/a3
   need them simplified, i.e. two fewer interferences each. Don't retry head orders (game61/62).
3. func_00331140 (6): try `mwdump_read --sim --what renum:...` on the game60 dump first.
4. func_003AA6C0 (39): score drop is reporting only; next is a dump of the divisions.
5. func_002D64C0 (bitfield idea), func_003C2690/3030 (z numbered before w), func_0035DFA0,
   func_003320F0, then the untouched list in handoff/game61.md item 5 of the brief.

Scripts (build/game62/): dump.sh, vregs.sh (GPR vreg refs and neighbours), runall.sh, gen1-3.py
(variants), guard.py UNIT FUNC BLOCK (puts a block's @head after the includes and the body
guarded), rows.py, docs.py.
