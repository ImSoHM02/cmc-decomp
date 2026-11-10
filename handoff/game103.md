# game103 chain hand-off (after game104: guarded game functions in warm units)

Base 43886abf. try.sh scores warm units warm. `tools/mwdump.py` does NOT apply the warm-up: dump a
warm unit with `--src-override F:/dcw/work/LANE/w.c`, where w.c is the warm-up line
(`double warm(double a, double b) { return a * b; }`) then the unit's text (or `#include "UNIT.c"`).
game104's `build/game104/mkover.py SRC BLOCK FUNC OUT` writes such a file with a block applied.

Open targets, in order
1. `func_002E1860` (game_2E1850): 28 lines, 106 of 106 words, registers only. The game colours
   `actor` first (`s1`; ours `s5`); the z store and `lbu` order follow from it. The used actor vreg is
   the optimiser's copy (r35), numbered below the named locals: declaring actor first at function
   scope, no actor local, or actor inside the `if` change nothing. Committed body uses
   `igVec3f *p = &pos;` (pending a ruling).
2. `func_00389900` (game_385700): same actor-first `s1`/`s2` swap; solve it in 1 first. The mask: ours
   has `zext r57` at code selection, dropped before macro expansion; the game keeps `li; and`.
3. `func_0036CFD0` (game_3654B0): the pre-allocation scheduler puts the anim chain after `frames`'s last
   use (deadlines); find what makes the `lhu` of `current` issue earlier.
4. `func_00326E30` (game_3239B0): not difference 3; the base add's operand order is canonicalised
   (swapped source and `(u32)` index give the same). Next: code-selection dump.
5. `func_002AF500`: compiler differences; row unchanged.

What worked (game104): taking a local's address (`T *p = &local;`, stores through `p`) to keep it on
the stack like the game; a one-case `switch` for the game's `beqz` + `b` layout; `u8` flag with
`flag ? A : B` for `movz` without `andi`.
Avoid: `func_002D2D90` (cold unit), game_2E7D50 card rows, difference-33-only functions.

Rows to read: hard-functions.md rows game_2E1850 `func_002E1860`, game_385700 (`func_00389900` part),
game_3654B0 `func_0036CFD0`, game_3239B0 (`func_00326E30` part), all with game104 notes.
Proposal pending: remove both `config/gate_known.txt` entries of `func_002E1860` (lines 67, 95; the
gates say they pass now).
