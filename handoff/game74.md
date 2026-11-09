# game74 hand-off (near-miss sweep of guarded game functions)

State: 7 functions exact and unguarded (`func_003746D0`, `func_00377D50`, `func_002C25C0`,
`func_00326C60`, `func_0037EDB0`, `func_002DE5B0`, `func_002AF410`). Final gates: build OK,
4/4, 0 WARN/HIT, 7 better, 0 worse, 0 new; matched 8016 -> 8023. Table: `matching-log.md` "## game74".

What worked
- Rows that say "`addu` operand order" (element address): try both a named element pointer
  (`T *cell = &base[i]; cell->f`) and direct `base[i]` reads/stores; one of the two gave the
  game's order in 6 of 7 such functions.
- Load order of call arguments: locals assigned in the game's load order before the call
  (`func_002AF410`).

Open targets, in order
1. `func_0030F5A0`, `func_0030F600` (1 diff each, `addu start, win`): `start` and `text` locals
   gave the same diff; next, any spelling where the start sum is a read rather than an address.
2. `func_002FA4E0`: `obj` declared before `panel` gives the game's `addu` orders; left is
   register numbering (18 diff lines). Try that order with the allocator dump.
3. `func_002F7A70`: per-operand locals in the game's byte load order 1, 0, 7, 2, 6, 5, 3, 4.
4. `func_002AE720`: keep the field re-read; the `a1` move before the store is a scheduler tie.
5. `func_002C1500` (game_2BFB00): 100% in the report but unguarding it breaks the hash; find why
   (always use `unguard_loop.sh UNIT REPORT --only NAME`).

Avoid
- The `func_002AC6D0` clip-search group, `func_002DF330`, `func_002DE860`, `func_002CCFC0`:
  difference 3 or call-loop strength reduction.
- Dumped register puzzles (`func_00384200`, `func_003842E0`, `func_00389CB0`, `func_0034A070`,
  `func_00349090`, `func_002E09D0`) unless with a new idea.

Rows to read: `hard-functions.md` for the open targets above (game74 notes at row ends).
Scripts (gitignored): `build/game74/listnm.py` (guarded >= 95% list), `rows.py` (row summary),
`cur.py UNIT NAME OUT` (current guarded body as a try.sh blocks file).
