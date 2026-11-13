# actor1 hand-off

## Done
- `Actor_cardId` is one `static inline` in `include/game/actor.h`. The copies in game_38C400, game_3AC190 and game_35A5E0 are deleted, and the build is byte-identical.
- `func_00386D40` (game_385700, guarded) uses a unit-local `UnkTempActor` view instead of a `u8 buffer[0x268]`, with the same objdiff score.

## Finding
- The game constructs every stack actor. The sequence is `func_002D77C0(&tmp)` (the actor constructor without its list), `func_00341C30(&tmp.list)` (0x210), `tmp.info = &tmp.infoData` (0x240), and `func_00341C40(&tmp.list, -1)` at each exit.
- `func_002D77C0` and `func_0032E5B0` call `igMatrix44f`'s constructor (`func_001D9A20`) at 0x34 and 0x178, so making the actor's members constructor-free would contradict the game. `actor.h`'s member types are unchanged.
- game-engine.md 3.11 has the bullet "The actor is a C++ class with constructors".

## Open, in order
1. A ruling on the actor class model: a base part (0..0x210) with constructor `func_002D77C0`, and a list member at 0x210 with constructor `func_00341C30` and destructor `func_00341C40`. The model needs mangled symbol names for these, or an accepted wrapper form. Inline igMatrix44f-style wrappers run the member constructor before the body call, which is the wrong order.
2. With the ruling, drop the unit-local views: `UnkActorTemp` (game_37E970) and `UnkTempActor` (game_385700, game_3AC190). The game_2D2310 functions take the same model (gamefresh16's equiv WARN came from the destructor calls merging).
3. `func_0037FAB0` stays guarded on known difference 33, and `func_00386D40` on the flag-byte store.

## Rows to read
- hard-functions.md: `func_0037FAB0`, `func_00386D40` (actor1 notes at the end).
- matching-log.md: `## actor1`.
