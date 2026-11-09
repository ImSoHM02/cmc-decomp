# game63 hand-off (volume in game code)

Candidate list: `build/game63/cands.py [MAXLEN]` (copy it from this branch's lane dir; run
with the venv python from the worktree root). It lists bare `INCLUDE_ASM` game functions with
no exact-name `hard-functions.md` row, by instruction count (padding included). At the end of
game63: 800 candidates, 78 under 40 instructions, 245 under 80. Note: range rows such as
`func_002B7750`-`func_002B8280` are not caught by the name filter; check the row before starting.

Done (exact, unguarded, build byte-identical): `func_002B7870` (tail call), `func_002F15C0`
and `func_002F0080` (game_2E7D50), `func_00317860` (igNamedObject name or `D_004418E8`),
`func_0033C050` and `func_0033C440` (game_337FF0), `func_0038B400` (twin of `func_0038B460`).

What worked
- `try.sh` "not found (base)" means the body has C++ linkage: add `extern "C"` to the definition
  and to new prototypes (a C++-linkage prototype shows as `func__FPvi` in the diff).
- `@head` lines go right after the includes, before the unit's own types: put types and
  prototypes that need unit types in the function block instead.
- Step tables (`handlers[N]` copied from a data template) match even with the template in asm data.
- Build with `ninja -j2 build/SLUS_209.40.ok progress` before the gates (owner asked for low CPU).

Open, in order (smallest first, skipped ones noted)
1. `func_0033C3D0` (28): inlined deleting destructor of `D_005032D0` (double `beqz`,
   `__destroy_arr` with `func_0033C440`, then `func_0033FF60(p, 0)`, `func_0014F780`); needs
   either the real class with destructors or a ruling on an inline helper.
2. `func_003B0DD0` (16): a1 stored at sp+0x2C, `func_003B0460(0, a0, sp+0x20)`, returns a0; a
   struct local whose 4th word is the argument? prototypes in game_3AC190 are `(void)` stubs.
3. `func_002B6360` (24), `func_00304970`/`func_003049C0` (20/24; look for padloop nops first).
4. Then the 28-instruction group from the list.
Skipped: `func_00305E40`/`func_00305E80` (short padded loops, differences 3/4), `func_0033CB00`
(constructor with `this` in a stack slot, difference 11).
Rows written: `func_002F57F0` (13-entry template colouring), `func_00306430` (argument order).
