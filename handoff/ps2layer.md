# PS2 layer hand-off (alch245; units `alchemy_23DC20` to `alchemy_261EF0`)

Compiler: 3.0.3-020716, `-O4,s -sdatathreshold 1`, `-lang c++`. Handbook §2.9 (GS mirrors, packet cursor, render
lists, 0x24DD50 GS register reads, 0x260840/0x260F10 timer side). Log: `docs/matching-log.md` "## alch245", "## alch172".
List: `py -3 build/alch245/cands2.py 120` (PS2-layer units only; skips rows in hard-functions.md and `<` labels).

## alch245
- Exact, unguarded: `func_00260840`, `func_00260F10`, `func_0024DD50`, `func_00257BB0`.
- Rows (NON_MATCHING in src): `func_0025F640` (loop-head nop), `func_002509B0` (10 diffs, two registers),
  `func_00246C40` (twin of `func_00246DA0`).
- `func_00244690` already returns `int` in alchemy_241750 (the queued retype was done earlier).

## Levers that work
- Single exit: `int result = 0; if (i > max) return 0; ... else if ... result = f(...); return result;` gives the
  game's early `b; ld ra` and keeps `v0 = 0` live (`func_00257BB0`). Returns in each branch lose the fall-through
  delay-slot fills (`func_002509B0`: 66 -> 10 diffs going from returns to an `else if` chain into `n`).
- Rodata templates: `extern const Ps2SemaParam D_003F98D0; Ps2SemaParam p = D_003F98D0;` gives the `lq`/`ld` copy.
- GS registers: `*(volatile s64*)0x12000000` in a `switch`.
- Byte globals at lui/%lo: `extern signed char X[]` + `X[0]` (pending ruling, as alch172).
- Packet writers: `if (!(s->_30 < s->_28)) { ... }`, plain `int* p = (int*)D_0047A5A4->_30;` stores.

## Open targets, in order
1. `func_002509B0` (10 diffs): count in `a0`, `D_0047C638` in `v1` (row lists what did not move them).
2. Loop-head `nop` (`func_0025F640`, `func_00245ED0`, `func_00241930`): one lever would fix three.
3. `func_00246DA0`/`func_00246C40`/`func_00246ED0`: the put8/put32 helper ruling, then move the helpers above all three.
4. `func_00240FA0` (147), `func_0023E8F0` (9), `func_0024DA70` (43): alch172's notes in their rows.
5. Not yet looked at (>=76 words): `func_00261070`, `func_0024E050` (alch150 skip), `func_00246550`, `func_0024A0E0`,
   `func_00245890`, `func_00245A20`, `func_0024D270`, `func_0024DE90`, `func_00261580`.

## Skip
- `func_00245DA0` (`mfc0 $12` in the body: inline asm in the original; ask for a ruling first).
- VU0 macro code: `func_0023F780`, `func_0023F880`, `func_0023F9E0`, `func_0023FB10`.
- `func_002557A0` (nested bit-scan loops), `func_00241C40`, `func_0025EDC0`, `func_0024A720` (1712 words).
- alch150's list: `func_00245F70`, `func_0023FC10`, `func_00260B90`, `func_002468E0`, `func_002454F0`, `func_00259480`,
  `func_00241EB0`, `func_00258D90`, `func_00244BE0`, `func_00261A50`, `func_0025DA50`, `func_00260350`.

## Tooling
- The guard refuses compound shell lines with heredocs: write files with Write, run plain commands.
- `build/alch245/guardput.py UNIT BLOCKFILE NAME` puts a one-function block in as a NON_MATCHING guard.
