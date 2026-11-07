# Hand-off: chain game21

Both units are C in `config/main.yaml`; every function not listed exact is `INCLUDE_ASM` or a
`#ifdef NON_MATCHING` body, and the full build is byte-identical. Exact: 31 of 64 in `game_378090`,
30 of 64 in `game_3B1960`. `NON_MATCHING` with rows: 14 and 5.

## Open targets, in order
1. `game_3B1960`, not written, short first (drafts in `build/tools-shared/m2c/game/game_3B1960/`):
   `func_003B3080`, `func_003B43A0`, `func_003B4BE0`, `func_003B7860`, `func_003B81A0`, `func_003B8580`,
   `func_003B2C20`, `func_003B2090`; with loops `func_003B21F0`, `func_003B2B00`, `func_003B2CF0`,
   `func_003B7B50`, `func_003B8290`; then the rest by size.
2. `game_378090`, not written: `func_00379030` and `func_003791A0` (a class with three `igRef` members,
   constructor and destructor), `func_0037B9E0`, `func_0037CDC0`, `func_0037C660`, `func_0037CAA0`,
   `func_0037B2B0`, `func_0037BC20`, `func_00378830`, `func_00378C20` (list cursor), then the large
   `func_00378390`, `func_00379AD0`, `func_0037A230`, `func_0037BFB0`, `func_0037D170`, `func_0037D990`,
   `func_0037E430`.

## What worked
- Whole batches, first body from m2c read against the asm. 61 exact in 18 minutes.
- Inline members when a block repeats with the arguments loaded in odd order: `UnkFadeNode::setPos`,
  `setColor` turned three misses exact at once (`func_00379360`, `func_00379400`, `func_003794F0`).
- `return 1` in each arm where the asm sets `$v0` per arm (`func_003B7710`, `func_00379610`).
- `UnkActor *actor = &D_004FEA30[id]; actor->info` where the asm adds the base before the 0x130 load:
  writing `D_004FEA30[id].info` folds the offset into `%lo`.
- One-object views give store order: `D_00504170` (`UnkShopState`), `D_00486672[2]`, `D_004906C0[2]`,
  `D_005051D0[2]`.
- `s8 page = D_0048FF28;` gives the signed load (`func_0037C9F0`); a `(s8)` cast is narrowed to `lbu`.
- A `u16` return value needs `s32` and `& 0xFFFF` to keep the `andi` (`func_003189D0` here).
- `func_002B61D0` returns a value: `s32` in `anim.h`.

## What to avoid
- `q.py` writes `build/game21/q.json`; run it before `apply.py --exact`, or that uses a stale report.
- `apply.py --exact` keeps anything with a float literal guarded. A literal loaded by `lui` has no own
  data, so take the guard off by hand (`func_00378330`).
- Commands with a shell variable holding a path or a program are refused here; spell them out.

## Half-done work
- `func_0037CFF0`: the order of the three loads is open (row). Same family as `func_0037C9F0`.
- `randomBelow` in `game_378090` has three repeats but gained little; see the report for a ruling.

## Rows and files
- `docs/hard-functions.md`: rows marked `open (game21)`.
- `handoff/game21-gate-proposals.txt`: 8 proposed lines; the unit-local views may move to shared headers.
- Scripts in `build/game21/` (not tracked): `apply.py`, `q.py`, `fdiff.py`, `da.sh`, `m.py`, `hdr_apply.py`.
