# Hard functions: done

Rows moved here from `docs/hard-functions.md` when their function became exact, with the lever in one line.

| Unit | Function | Lever |
|---|---|---|
| game/game_2A7270 | `func_002A8120` | Linked from C after `tools/cc.py` stopped mwccgap's asm stubs from changing the next C function's scheduling (alchinfra1, 2026-11-06). |
| game/game_312140 | `func_00315B30` | Linked from C after `tools/cc.py` dead-strips compiler-generated out-of-line inlines (`__dt__6UnkRefFv`) in game units (alchinfra1, 2026-11-06). |
| game/game_340C20 | `func_00340C60` | `static bool initialized = false;` (2.3 initialises a local static at run time with a guard byte) and `-sdatathreshold 1` for the file; exact behind `NON_MATCHING` until the unit's data moves (game2, 2026-11-06). |
