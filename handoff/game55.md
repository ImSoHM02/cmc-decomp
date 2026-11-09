# game55 hand-off (2026-11-09)

Read `docs/matching-log.md` "## game55" and the hard-functions row of `func_002B2DF0`.

Done: `func_003B0E10` (game_3AC190) unguarded, byte-identical. Its "out of address order" came from
MWCC 2.3 holding back any function that calls a class template's member (all igRef users) until the
next file-scope declaration that is not a function definition. The fix moved `jtbl_00424660`'s
declaration next to its one user, `func_003B1040`, right after it.

Watch for this when decompiling a function next to an igRef user: once the empty INCLUDE_ASM
lines between them are gone, the igRef user moves after the next function unless a declaration
(extern variable, C++ prototype, typedef, struct, braced `extern "C" { }`) sits between them.
A single `extern "C"` declaration does not count. Check with
`build/game55/symord.py src/UNIT.c` (prints text section order).

Open, in order:
1. `func_002B2DF0` (game_2B2C00): exact, guarded; waiting for a ruling on a braced
   `extern "C" { void func_002B3100(...); }` after `INCLUDE_ASM(func_002B2F40)` (tested, it fixes
   the order). `func_002B2F40` is its twin (same calls, offset 0x6C00/0x7200 constant) and also
   needs a flush after it.
2. `func_002C0080` (456, sqrt; m2c draft in tools-shared; not started).
3. The cvt.w.s list: `func_003B9880` (84; needs UnkBattleMgr->msgs fields 0x208/0x20C and an
   object with flags at 0x1A1C, f32 at 0x1A4C; its prototype in game_3B8680 says `(void)` but it
   takes arguments) `func_002B4710` `func_003A9A30` `func_00393370` `func_00393540`
   `func_003AB020` `func_003BE380` `func_003CC4C0` `func_002AA9C0` `func_003320F0`
   `func_003A9E90` `func_002B3F50` `func_0033CD70` `func_003C0DB0`.
4. `func_002B0BF0`, `func_003D7470`, `func_00303F90`, `func_00312240`.

Scripts (lane worktree `build/game55/`): `symord.py SRC` (section order; XFLAGS env adds flags),
`variant.py SRC OUT OLD NEW...`, `bodies.py`, `flush.py`, `order.py UNIT` (with report addresses).
