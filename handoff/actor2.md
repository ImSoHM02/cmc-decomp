# actor2 hand-off

## Done
- Renamed (symbol_addrs, one split, full build byte-identical): `func_002D77C0` -> `__ct__12UnkActorBaseFv`, `func_00341C30` -> `__ct__10UnkIntListFv`, `func_00341C40` -> `__dt__10UnkIntListFv`. Bodies are unchanged extern "C" definitions with the mangled names; C callers in 12 game units name the mangled symbols.
- `include/game/actor.h`: `UnkIntList` (moved from game_341B00/game_35A5E0) with declared ctor/dtor; `UnkActorBase` (0x000-0x210, declared ctor) and `UnkActor : UnkActorBase`.

## Finding (why the views stay)
- A stack class `UnkTempActor : UnkActorBase { UnkIntList list; igObject *effects[8]; u8 effectIds[8]; UnkActorInfo infoData; }` in `func_003ADD90` gives the game's calls in order but not its registers: the inlined ctor keeps `this` in s0 and passes `s0+0x210` to the list ctor; the dtor uses a fresh `sp+off`. The game passes a fresh `sp+64` to the base ctor and keeps `sp+592` (the list) in s2 for ctor and dtor (frame 688 vs 672). Explicit inline ctor/dtor and implicit ones give the same code.
- So `UnkTempActor` (game_3AC190, game_385700) and `UnkActorTemp` (game_37E970) remain, now calling the mangled names.

## Open, in order
1. Tried and failed too: the list as `UnkActor`'s member (`UnkActor() {}`/`~UnkActor() {}` inline, temp `: UnkActor` with `infoData`) gives the same s0 code (`build/actor2/varb.py`, not committed). Next to try: a mwdump of `func_003ADD90` with the class local, to see whether the inliner's `this` copy can be propagated by any declaration form.
2. If no class form gives s2, ask for a ruling: explicit calls on `temp.list` with the mangled names (today's form) as the accepted spelling.
3. Guarded drafts unchanged: `func_0037FAB0`, `func_00386D40`, `func_002D89C0`, `func_002D7320`, `func_002D8660`. `build/actor2/eddrafts.py` (not committed) converts them to a class local.

## Rows to read
- matching-log.md `## actor2`; game-engine.md 3.11 actor bullet; hard-functions.md rows of the drafts above.
