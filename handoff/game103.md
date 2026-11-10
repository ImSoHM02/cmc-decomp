# game103 chain hand-off (after game105: guarded game functions in warm units)

Base c10eab27. try.sh scores warm units warm. `tools/mwdump.py` does NOT apply the warm-up: dump a
warm unit with `--src-override F:/dcw/work/LANE/w.c`; `build/game104/mkover.py SRC BLOCK FUNC OUT`
(copied to game105) writes it with a block applied. Use `mwdump_read.py DIR --sim --k 25 --target ...`
to ask which renumbering gives the game's registers before editing.

Done in game105: `func_00326E30` exact and unguarded (cell pointer local). `func_002E1860` 28 -> 9
lines, `func_00389900` 39 -> 30 lines: actor assigned in the flag test plus declaration order.

Open targets, in order
1. `func_002E1860` (game_2E1850, 9 lines, 106 of 106 words): callee-saved registers match. Left: the
   post-allocation scheduler ties `swc1 f1,0(v1)` (z store) and the forwarded `mov.s f2,f1` (both
   earliest 20, height 71) and takes the store; the game takes `mov.s`/`div.s` first, then the
   width/trunc registers follow (`v1`/`a2`). Look for a source that makes the copy exist before
   allocation. Not: `p->z`, z operand first, `actor->cur.pos.z`, a `z` local, `set()`.
   `igVec3f *p = &pos;` still needs a ruling (igTypes.h has `set`, copy ctor, `operator=`; `set`
   moves the position into registers).
2. `func_00389900` (game_385700, 30 lines): only the first `func_00341D70` result's `li 0xffff; and`
   (one extra word). Bitfield `unk20`/`unk22` tried: no change.
3. `func_0036CFD0` (game_3654B0): the anim chain has no use before `jal __divdi3` (block end) so it
   loses on deadline; see the row for what the game's order requires.
4. `func_002AF500`: compiler differences; row unchanged.

What worked: named locals numbered in reverse declaration order (first declared = lowest `s`);
`if ((p = &arr[i])->flags & 1)` drops the optimiser's copy so declaration order applies; a pointer
local `cell = &base[idx]` for a base-first `addu`. Earlier: `T *p = &local;` keeps a local on the
stack; one-case `switch` for `beqz` + `b`; `u8` flag with `? :` for `movz`.
Avoid: `func_002D2D90` (cold unit), game_2E7D50 card rows, difference-33-only functions.

Rows to read: hard-functions.md game_2E1850 `func_002E1860`, game_385700 (`func_00389900`),
game_3654B0 `func_0036CFD0`, all with game105 notes. Proposal pending: remove both
`config/gate_known.txt` entries of `func_002E1860` (they pass).
