# debt5: lane words in source comments and doc sentences (S14)

Whole-tree S14: 652 at f6b8752e, 46 at the end. Source comments in src/ and include/: 181 to 0
(comment text only: comments stripped, old and new code compare equal; the build is byte-identical).
Docs: hard-functions 212 to 18, compiler-id 59 to 2, game-engine 46 to 0, proposed-names 40 to 0,
building 30 to 0, toolchain 24 to 2, game-structs 22 to 0, recut-study 12 to 5, matching-notes 4
to 0, units 3 to 0. Every table row keeps its cell count.

tools/hardkind.py reads register names with scratch paths removed (`build/LANE/t4.txt`, `a8.txt`).
Four rows had sorted as colour only from such a file name and now take the rules' reading: lines
21 and 772 sched, 747 stack, 755 struct. Line 755's row says the register choice is what is left,
so `kind: colour` in its Status cell would restore it; line 747's `stack` comes from "frame
right" and is a misreading (12 diffs, nothing named). Every other row keeps its kind and level.

Left: hard-functions' 18 and the rest are file paths with a lane directory (`worker_tools/LANE/`,
`handoff/LANE-gate-proposals.txt`, `build/LANE/` scripts in recut-study), the compiler-study-kd20/
kd22 notes, matching-log (out of scope) and two lines in contributing.md and rulings.md.
"since LANE" phrases became "since then (log: LANE)" or name the change; the 'kd20' in two
hard-functions Left cells was difference 20 and is spelled out.
