# reread2 hand-off

Open targets, in order:
1. `vfunc318__19igPsx2VisualContextFi` (alchemy_1911B0, guarded, 11 diffs, case 0 swaps s0/s1).
2. `vfunc58__19igPsx2ThreadManagerFP8igThread` (alchemy_1169E0, 17 diffs).
3. `func_0013A800` (alchemy_1169E0): mostly branch layout, plus an index/count swap.
4. Other Alchemy `func_0013A480` callers with the same swap.

What worked: MWCC 3.0b52 numbers locals by the order of their first assignment in the code
(not declaration). Nodes below k = 25 are simplified in ascending vreg order, so the local
assigned first is coloured last and gets the higher saved register. To put A in s1 and B in s2,
assign B first. vfunc78/vfunc7C: `int index = _timeStack->getCount(); igLongStack* stack = _timeStack;`.
A node at degree >= 25 (live across a call, with many temporaries) is coloured before all of them.

What doesn't move it: declaration order, `int index;` declared first, a nested block, names,
an inline push member.

Not explained: vfunc20__18igAttrStackManagerFi numbers list (assigned first) above index.
Check the rule against the dump (`build/reread2/t.sh`) before trusting it in a new shape.

Read: matching-notes section 4 (first bullet after "What moves registers"), matching-log
"## reread2", hard-functions rows for vfunc318 and the alchemy_1169E0 rows.
Scripts: `build/reread2/t.sh`, `m78.sh` (lane-local, gitignored).
