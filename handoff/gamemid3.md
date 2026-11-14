# gamemid3 hand-off (gamemid3, 2026-11-14)

Chain: the game's untried 100-256-instruction functions. Units screened: game_3B1960, game_2AFC10,
game_337FF0, game_309F50, game_2B2C00, game_300F70, game_3AC190. `nopscan.py` flagged all but
three (func_002B38F0, func_003B48D0, func_003B40A0); those three are now guarded with rows. Scripts in
`build/gamemid3/` (gamemid1's set, `R` set): `t.sh game/UNIT TAG`, `guard.py`, `row.py`, `nopscan.py`,
`cands_range.py`, `mvhead.py` (one-off), `flt.py` (hex float to decimal).

Open targets, in order:
1. game_2B2C00 `func_002B38F0` (row): only `t1 = 0` / `t0 = count + 1` around `jal func_00316710`
   (a scheduler tie, `--sched` shows r8 created before r9). `func_002B3840` has the same order;
   matching one likely gives the other. The draw is a module-local inline helper (`-inline auto`:
   the game inlines `func_002B3840` there).
2. game_3B1960 `func_003B48D0`, `func_003B40A0` (rows, twins): the item's `id` read through a
   separate `addiu aN, item, 0x2D8` while `present`/`sub` share one folded `lbu`; the rows list the
   probes. Fix them together.
3. Nothing else in these seven units is in the band without difference 33.

Worked: typed `UnkCamNode::view` (igMatrix44f at 0x108, was `pad108`; a cast argument evaluated
first and reordered a hidden-result call); declaration order actor/id/i/found/side for s0..s4;
`bool` for a flag set with `daddiu`; `u32` in a unit prototype for argument move order; a u16
global for a narrowing `lhu`; `D_0048FF7C` split-name view for a relocation.
Avoid: changing battle.h's `UnkBattleItem` (no effect, and the sed hit `UnkBattlePart` too).
