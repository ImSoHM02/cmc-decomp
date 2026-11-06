# Hard functions: done

Rows moved here from `docs/hard-functions.md` when their function became exact, with the lever in one line.

| Unit | Function | Lever |
|---|---|---|
| game/game_2A7270 | `func_002A8120` | Linked from C after `tools/cc.py` stopped mwccgap's asm stubs from changing the next C function's scheduling (alchinfra1, 2026-11-06). |
| game/game_312140 | `func_00315B30` | Linked from C after `tools/cc.py` dead-strips compiler-generated out-of-line inlines (`__dt__6UnkRefFv`) in game units (alchinfra1, 2026-11-06). |
| game/game_340C20 | `func_00340C60` | `static bool initialized = false;` (2.3 initialises a local static at run time with a guard byte) and `-sdatathreshold 1` for the file; exact behind `NON_MATCHING` until the unit's data moves (game2, 2026-11-06). |
| game/game_36EB00 | `func_003722A0`, `func_00372D30` | `func_00370A90` `inline` (inlined here, called out of line earlier), `if (key->value)` for `c.eq.s value, 0`, the `UnkVoice_SetUnkBE` helper, and the item parameter as `void *target` cast into a local after the early return (the game copies `a1` to `s1` only there). Exact behind `NON_MATCHING` while `func_00370A90` itself is (game7, 2026-11-06). |
| alchemy/alchemy_1027D0, alchemy_238790 | `instantiateVtable` of `igVertexBlendMatrixAttr`, `igTextureMatrixAttr`, `igTexGenMatrixAttr`, `igProjectionMatrixAttr`, `igModelViewMatrixAttr`, `igVertexBlendMatrixListAttr`, `igMatrixObject` | `igMatrix44f() { func_001D9A20(this); }` in `igTypes.h` (one shared prototype; the game files use `igMatrix44f`), generator rerun (alchfix1, 2026-11-06). |
| alchemy/alchemy_1169E0 | `arkRegister` of the core meta-field classes, `igMetaObject`, `igMemoryPool`, `__internalObjectList`: 17 (`0x116EF0`, `0x1175D0`, `0x117CB0`, `0x11ADC0`, `0x11B680`, `0x11D310`, `0x120BE0`, `0x122600`...), behind `NON_MATCHING` with the unit's data | `igInstanceFunction` (`igObject* (*)(igMemoryPool*)`) for the register routine's instance-function parameter; the generator passes the `func_` instance function and writes no module-init call when the first call is the register routine itself (alchfix1, 2026-11-06). |
| game/game_317E20 | `func_00319640` | The size kept in a second local for `memset` (`void *p; u32 n = size; p = alloc(size, align);`): the call then takes `a1` straight from `a2` after the `andi`, as the game; same in `func_003196E0` (game11, 2026-11-06). |
| alchemy/alchemy_238790 | `getValue__21igDataPumpVec3fSourceFi`, `getValue__21igDataPumpVec4fSourceFi` | An empty default constructor and a member-wise copy constructor on `igVec3f`/`igVec4f` in `igTypes.h` (orchestrator ruling 4 to alch3): the float-by-float copies; 0 worse across every unit (alch3) |
