# game57 hand-off (2026-11-09)

Read `docs/matching-log.md` "## game57" and the hard-functions row of `func_002C0080`.

Done: `func_002B2DF0` unguarded and `func_002B2F40` written (game_2B2C00), both exact, build
byte-identical. Order fix under the game55 ruling: braced `extern "C" { }` blocks, one before
`func_002B2DF0` (`func_002B4710`), one between the twins (`func_002B2F40`'s own prototype: needs a
ruling, nothing else is first used there), one after `func_002B2F40` (`func_002B3100`, moved out of
the top block). Without the middle block the two held igRef users come out swapped.

Open, in order:
1. `func_002C0080` (game_2BFB00): guarded draft, 235 diffs, same length. Up to the state calls it
   matches. Left: the target narrows the index once in place (`andi s3,s3,0xFF`) and passes that
   to both `func_0036D8E0` and `func_0036E510`; the draft narrows into `a0` for the first only.
   Then index/kind sit in s3/s4 swapped. Try an inline taking `u8 index` around the state calls
   (check whether another unit repeats the sequence first: none in asm calls func_0036E510 but
   this and game_36DCC0), or a `u8` local copied from the `s32`.
2. The cvt.w.s list: `func_003B9880` (type work first, see game55 hand-off), `func_002B4710`,
   `func_003A9A30` (smallest; game_3A63C0 declares `D_005033A0` as `u32 *`, it needs board.h's `UnkBoardView` and the uses at bit 15 retyped; game_2D2310's `func_002D2D90` reads the same cell and actor fields), `func_00393370`, `func_00393540`, `func_003AB020`,
   `func_003BE380`, `func_003CC4C0`, `func_002AA9C0`, `func_003320F0`, `func_003A9E90`,
   `func_002B3F50`, `func_0033CD70`, `func_003C0DB0`.
3. Fused multiply: `func_002B0BF0`, `func_003D7470`, `func_00303F90`, `func_00312240`.

What worked on func_002C0080: switch on kind with case 5 first (gives beq 3 / beq 5 / b default);
per-field vector copies (a struct copy loads four FPU registers first); reading the op bytes in
operand order; `s32 kind` with `func_0036DCC0(u8 mode, ...)` (the unit's prototype changed,
no other function moved).

Scripts (`build/game57/`): `try.sh UNIT BLOCKS [N]` (score + first N differing lines),
`put.py UNIT BLOCKS NAME` (insert a block guarded), `symord.py`, `variant.py` (game55's, paths
fixed), `b0080.txt` (the current draft as a blocks file).
