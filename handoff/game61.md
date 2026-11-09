# game61 hand-off (2026-11-09)

Read `docs/matching-log.md` "## game61" and the hard-functions row of `func_003A9A30`.

Done: `func_003A9E90` (game_3A63C0) exact and unguarded. The lever: a named cell pointer,
`UnkBoardCell *cell = &D_005033A0->cells[x + z * w]; if (cell->flags & 0x40)`, puts the cells
base first in the address `addu` (the game's order). Writing `cells[...]` inline, `cells + idx`,
`idx + cells`, a `board` local or cell locals all leave the operands swapped. Also
`UnkActorInfo *info = target->info;` named (17 diffs -> 1 without it).

Open, in order:
1. `func_003A9A30`: now has the cell local (base-first `addu` fixed), still 56 diffs, all in the
   head: the game keeps `code` (`v0`) apart from `operand` (`v1`) and reuses `v0` for the cells
   load, so the operand `addu` stays early; ours coalesces them and sinks the `addu` into the
   branch delay slot. Next: a coloring dump (`worker_tools/game56/dump.sh`).
2. cvt.w.s list: `func_003320F0` (game_32E630, an `UnkAnimTrack` setup: vptr at 0xA4, `s64`
   fields 0x68-0x80, `__divdi3` by 0x30D4, `func_001FF3B0` with float args; needs the
   `UnkTrack` fields mapped first), `func_002B3F50`, `func_0033CD70` (game_337FF0, m2c draft
   exists, a switch on `arg1->unk2C` and two virtual calls), `func_003C0DB0`, `func_002AA9C0`,
   `func_003B9880`.
3. Fused multiply: `func_002B0BF0`, `func_003D7470`, `func_00303F90`, `func_00312240`.

Gate note: `func_003AA6C0` (guarded, untouched) reads 89.31% -> 84.25% in the report since
`func_003A9E90` became C; its own diff is 39 instructions both before and after (try.sh), and
the full build is byte-identical. Looks like an objdiff scoring effect of the unit's symbols,
not a code change.

Scripts (`build/game61/`): `heads.py` (head variants of 9A30), `runall.sh UNIT DIR` (try every
blocks file in DIR), `fn.py REPORT NAME...` (report entries), `vary.py`, blocks `e6.txt` (9E90
exact), `a1.txt` (9A30 with the cell local).
