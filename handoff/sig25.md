# Hand-off: sig25 (one declaration per function)

Merge sig25's last commit. Read `docs/matching-log.md` "## sig25".

## Done
- `func_0023F1C0`: 7 parameters (`int mode, float fogNear, float fogFar, float density, float a, float b, float c`)
  in the new `include/alchemy/ps2layer.h` (hand header for the PS2 layer, 0x23DC20-0x262280); the body in
  `alchemy_23DC20` takes all seven (a, b, c unread; every caller passes 1.0f, 0.0f, 0.0f). Both units include it.
- One `extern "C"` declaration each, local ones removed (1027D0, 1169E0, 1911B0, 1C9820, 1DDC30):
  `func_00160BA0`/`func_00160BE0`/`func_00160D80` in `igObject.h` (`igObject*` owner; 1911B0's `D_00471EB0` is
  `igObject*` now), `func_0013B8E0` in `igDirectory.h` (`igDirectory*, igInfo*`; 1DDC30's asm `func_00168110`
  returns `igRef<igDirectory>`), `func_00161BB0` in `igObjectList.h` (`igObjectList*`), `func_00163120` in
  `igObjectRefMetaField.h` (`igMetaField*, igObject*`), `func_001D5D70` in `igMatrix44fMetaField.h`
  (`const igMatrix44f&`; the 1C9820 body passes `&value`), `func_0015E090` in `igMetaObject.h`
  (`void (*)(igMetaObject* meta)`; 1C9820's asm `func_001D8510` takes `igMetaObject*`).
- `ps2layer.h` also holds `func_0023F270(s64)`, `s64 func_00246520()`, `func_00246550(int, s64)`, `func_002466C0(int, s64)`.

## Open, in order
1. The PS2 layer's other split declarations (`python F:/Projects/DC/decomp/build/tools-shared/worker_tools/sig24/decls.py . alchemy`):
   `func_0023F310` (body `float*`, 1911B0 `igVec4f*`), `func_0023F750`, `func_0023FCC0`, `func_0023FE00`, `func_00246400`,
   `func_0024D4D0`, `func_0024E6D0`/`E740`/`E780`,
   `func_00258E80`, `func_0025BD00`, `func_0025EEE0`, `func_00260450`, `func_00260E50`/`E70`, `func_002614B0`,
   and data `D_0047C420` (six struct views), `D_003FCC40`, `D_0047D550`, `D_0047D590`. Move each into
   `include/alchemy/ps2layer.h` with the body's or the callers' type. `func_0015EC00` and `func_0018BDD0` too.
2. `func_00312240` (asm, game_312140): a0 = out (16 bytes: x from asinf, y from acosf, z = 0, w = 1.0f; zero-length input gives the constant D_004373E0..EC; v0 is not set),
   a1 = in (direction, 4 floats read). Same ABI as `igVec4f f(const igVec4f*)` (hidden return pointer in a0).
   32B1C0 calls it by value (`UnkVec4 f(UnkVec4*)`), 36DCC0 as `(angles, angles)` with `UnkVec3*` (igVec3f, but
   16 bytes are written, and func_001DD370 writes a vec4 there too). Proposed: `igVec4f func_00312240(const
   igVec4f* direction)` in `game/orient.h`; 36DCC0 then needs `*angles = func_00312240(angles)` with angles as
   `igVec4f*` (check its match: the by-value return may get a temporary and a copy).
3. sig24 items 3-4 unchanged (`vfunc190__17igArenaMemoryPoolFv`, sig23 items 3-4).

## Avoid
- Edits during `tools/lane/setup.sh`.
- Shell `for` loops and heredocs (the guard); scripts `build/sig25/dropdecl.py` (remove local declarations of
  named functions from a unit) and `build/sig25/addhdr.py` (append hand declarations to headers).
