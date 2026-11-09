# game74 chain hand-off (after game75: near-miss sweep of guarded game functions)

State: game75 made nothing exact. `func_0033CD70` reached 6 diff with argument locals
(`width`/`height`/`format`, then `image`, `texture`) but was reverted: defuse_check WARNs
(false positive, reordered head copies) until the orchestrator lists it in `gate_known.txt`.
Table and facts: `matching-log.md` "## game75". game74's 7 exact functions stand.

What worked
- Call arguments: locals assigned in the game's load order before the call (`func_002AF410`,
  `func_0033CD70`). For two loads, try both local orders; `image` then `texture` won.
- Element `addu` order: a named element pointer or direct `base[i]` (game74, 6 of 7).

New fact: compile context
- `func_002C1500` is exact in the objdiff base object but not linked: MWCC 2.3 gives the game's
  float/branch-likely shape only after an earlier function in the unit emitted `fptodp`
  (guarded `func_002C0080`'s `sqrt` line). Unguard it with or after `func_002C0080`.
- Any "100% but hash breaks" function: bisect the guarded bodies before it with
  `build/game75/bis.sh SRC LINE...` (keeps the `#ifdef NON_MATCHING` at those lines, compiles
  the unit standalone, prints the target's branch lines; edit its grep for another target).

Open targets, in order
1. `func_002C0080` (game_2BFB00, 96.6%): matching it frees `func_002C1500` too.
2. `func_0033CD70`: only the head left (rect copied first, flags in `$a2`); IR dump (game65's
   `dump.sh`) of the parameter copies.
3. `func_0030F5A0`/`func_0030F600`: IR dump of the address tree; spellings are exhausted.
4. `func_002F7A70`, `func_002FA4E0`, `func_002B7750`: register dumps (spellings exhausted).
5. `func_003D3FC0` (new row): delay-slot fills around a dead `return 2;`; try a `default:`.
6. Continue `build/game75/list.txt` past row 60 of `rows.txt` (game75 read rows 1-60).

Avoid
- Rows naming differences 3, 4, 9, 16, 20, 21, 28, 32, 33, `mfhi`/`multu` nops
  (`func_002E0390`, `func_002E0470`), byte zero-extension (`func_002F8A50`, `func_002FBDC0`),
  and the dumped register puzzles listed in game74's hand-off.

Scripts (gitignored, `build/game75/`): `listnm.py`, `rows.py`, `cur.py` (from game74),
`bis.sh`, `cut.sh` (context bisection), `rownote.py PREFIX NOTEFILE` (append to a row).
