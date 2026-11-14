# gamenear6 hand-off

Exact this lane: `func_0035A3A0` (game_35A270), `func_00344260` (game_341B00), both by
declaration order read from colouring dumps (`tools/mwdump.py`, `mwdump_read.py --sim --target`).

Numbering seen in the dumps: parameters lowest, then inner-block locals, then outer locals
(first-declared highest), then temporaries; the highest number is coloured first. A local that
must be coloured before an outer one can move out of its block (func_00344260's `data`).

Open targets, in order (rows in `docs/hard-functions.md` carry the gamenear6 notes):
1. `func_0037D5E0` (game_378090), 4 diffs: `i` must be numbered after the `pos + i` sum
   (a temporary). Tried a `pos` local, repeated `stage * 2`, `op +=`, a named sum.
2. `func_002F1650` (game_2E7D50), 36 lines: the `sh 0xFFFF` to vars.unk144 heads the
   `D_0048FDE0` store chain in the scheduler (height 223), so ours issues it first; the game
   issues it after the `D_00492640` `sb`. Look for what cuts that chain.
3. `func_002C2420` (game_2BFB00), 2 diffs: operand order of two `addu`.
4. `func_00376870` (game_373860), 7: numbering ignores declaration order; try an if/else nest.
5. `func_00373130` (game_36EB00), 6: the parameter `req` must be numbered above `sound`; no
   local placement does it.
6. game_2D9980 `u8 i` for func_002DF2F0: not tried; agreeing declarations need `D_00493880`
   typed `UnkScriptThreads *` in game_2F5850 (check func_002F6B20/func_002F6BF0 stay exact).

Scripts: `build/gamenear6/bare.py UNIT TAG FUNC` replaces a guarded region with a blocks file's
body; `docs6.py` was this lane's doc edit.
