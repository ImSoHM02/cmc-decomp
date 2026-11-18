# small2 hand-off

Done (full build byte-identical): `func_0030A030` (callback, `flags |= 4; changed |= 3`) now
ends game_300F70 (cut `0x30A030` -> `0x30A050`, config offset `0x20A0D0`); `UnkObj306310`
gains `changed` at 0x30. Unit `game_309F50` renamed `game_30A050` (source, main.yaml,
gate_known.txt keys with their fingerprints, hard-functions*.md, hard-kinds.tsv, units.md,
game-engine.md 3.17 path).

Not renamed (prose only, outside this lane's files): comments in `include/game/battle.h`,
`layer2d.h`, `message.h`, `options.h` and `src/game/game_2F8650.c`, `game_2F9AF0.c`,
`game_341B00.c`, `game_34A070.c`, `game_353BD0.c`, `game_35A270.c`, `game_35A5E0.c`,
`game_37E970.c`; `docs/function-index.md` and `docs/game-structs.md`.
`docs/hard-kinds.tsv` still has a stale `func_00309F50` row (now game_300F70, exact).

Open:
1. `func_002FFBC0` (game_2FC0B0): 2 diff, the hoisted `addiu D_0049BE90`/`lui D_0049BD90`
   pair order; operand swap, `++p` and named locals tried (row has the results). Next: mwdump.

Scripts: build/small2/ (t.sh UNIT TAG scores build/small2/TAG.txt; getblk.py, guard.py,
unguard.py).
