# gamebig3 hand-off (2026-11-14)

Chain: the game's untried 256-600-instruction functions that `nopscan.py` finds clean of
difference 33. Read `docs/matching-log.md` "## gamebig3". Scripts in `build/gamebig3/` (gamemid1's
set, `R` set): `t.sh game/UNIT TAG`, `guard.py UNIT TAG FUNC ANCHOR [bare]` (handles `//== @head`),
`place.py UNIT TAG FUNC` (no @head), `nopscan.py`, `row.py`, `docs_gb3.py`.

Done (game_353BD0, bare): func_00354A60, func_00355E80, func_00355070. Guarded: func_00359380 (row).

What worked: mwdump (`tools/mwdump.py src/... FUNC --out build/LANE/mdN`, then `mwdump_read.py`)
to read the colouring order: named locals are numbered in reverse declaration order, so moving
one declaration (`u8 count` right after `side`) fixed a whole block of s-registers; `s32` locals
for a `u16` field (`s32 pos = side->base`, `s32 id = item->id`) where the game has no `andi`;
`copy->info = &tmp.infoData` (not `tmp.info`) where the game addresses through the actor pointer.
The unit's `func_0038D180` prototype now takes `s32 id` (the definition's type); guarded
`func_00358790` got `(u16)(id / 5)` at its call to keep the game's mask.

Open targets, in order:
1. game_353BD0 `func_003543B0` (428): twin of `func_00355070` (now exact; copy its shape): side mark
   0x9D/0x9E by D_0048FF30, part `D_004934B8[menu.index]` (0xFFFF: blanks, `0xFF0` call), then a
   stack actor with `/ 5` (mult 0x66666667) like `func_00358790`.
2. game_38C400 `func_00390F30` (376): see handoff/gamebig2.md item 1.
3. The rest of handoff/gamebig2.md's list (2-6).
4. `func_00359380`: its row's next step (flag value as a temporary numbered after `hi`).
Note for the merge: equiv_check's `func_00359B50` fingerprint moved (see matching-log).
