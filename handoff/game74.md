# game74 chain hand-off (after game77: near-miss sweep of guarded game functions)

State: game77 made nothing exact. `func_002C0080` went from 232 to 22 diffs (only an s3/s4
swap is left). `func_0033CD70` is at 6 diffs with game75's argument locals; its defuse WARN is
listed in `config/gate_known.txt`. Read `matching-log.md` "## game77" and the hard-functions
rows for both functions.

Open targets, in order
1. `func_002C0080` (game_2BFB00, 22 diffs): kind (v43) gets s3 and index/`cam` s4; the game
   has the reverse. `mwdump_read.py DUMP --function 12 --sim --target v43=s4,v49=s3,v36=s3`
   says only renumbering kind after v37 (the flags zext) gives it, so kind's vreg must be
   created late (a switch temp? a block-scope local?). Already tried: declaration order,
   reading kind first, `u32`/`u16`/`u8` kind, an if-chain for either switch. If it becomes
   exact, unguard it, then `func_002C1500` (needs its `fptodp`), both with `--only`.
2. `func_0033CD70`: head copies only. `--sched` shows the a1, a2 and a0 copies all come before
   the flags `lw`; the game has only the a2 copy before it. Tried: `s32 flags`, a bitfield.
3. `func_0030F5A0`/`func_0030F600`: IR dump of the address tree.
4. `func_002F7A70`, `func_002FA4E0`, `func_002B7750`: register dumps.
5. `func_003D3FC0`: delay-slot fills around a dead `return 2;`; try a `default:`.
6. Continue game75's `list.txt` from row 60 of `rows.txt` (copies are in `build/game77/`).

What worked (game77)
- A narrow local assigned from a wider one before two calls gives the game's in-place `andi`.
- Float `if`: the arm the game falls through to comes first; `if (d >= 0.0f) { d += k; }
  else { d -= k; }` gives `c.lt.s` + `bc1t` to the else arm.
- A separate local for a second, unrelated computation fixed an FPR f1/f2 swap.
- A callee prototype from another unit (`func_002B2860` with the float second) fixed the
  argument setup order. Check the unit's matched callers stay exact (`build/game77/t/fz.py`).

Avoid: the differences and puzzles listed in game75's hand-off (3, 4, 9, 16, 20, 21, 28, 32,
33, `mfhi`/`multu` nops, byte zero-extension rows).

Scripts (gitignored, `build/game77/`): `dump.sh UNIT FUNC BLOCK` + `sub.py` (allocator dump),
`t/run.sh UNIT BLOCK [N]` (try and list diffs), `t/mk.py SRC DST OLD NEW...` (text variants),
`t/apply.py BLOCK SRC START END`, `t/fz.py REPORT NAME...`, `t/swapf.py CHK A B`.
