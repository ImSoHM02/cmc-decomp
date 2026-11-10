# game64 chain hand-off (after game100; volume in game code, compiler cpatch9)

Candidate list: `labels.py` has run dry; pick by hand. Scripts (copy from the lane's
`build/game100/`): `ed.py IN OUT PAIRS.txt` (pairs `<<<` old `===` new `>>>`), `rows.py ROWS.txt`,
`mkblk.py SRC OUT FUNC` (a try.sh blocks file from a whole source), `tv.sh NAME FUNC` (pairs
`p_NAME.txt` -> try.sh score and the `!!` lines), `dv.sh NAME FUNC` (pairs -> mwdump, saved-register
colouring). `tools/mwdump.py` works for the game compiler now (dumpprof9).

Done by game100 (build byte-identical, gates 4/4):
- `func_002F4370` exact and unguarded: `obj = D_004FDFD0->objs[n = D_0048FD40.code[D_0048FD40.pos]];`
  (needs a ruling: assignment inside an index) and the 0x10 case without its own `return 0x80`.

What worked
- Dump first for register puzzles: `mwdump_read.py DUMP` lists the colouring order (higher vreg
  coloured first, lower register); `--stage after-code-selection` shows where a named local and
  the optimiser's copy of its value (`qmove`) coalesce (matching-notes "Reading a dump").
- A branch to a shared `return N` block with `nop` in its slot (where ours copies `li v0, N`):
  look at the other cases' explicit returns; removing one moved the fill to the right branch.

Avoid: the `unkCC` retype and all of game_337FF0 (other lanes), `func_003ABB80`, `func_002B8150`,
`func_002A9BB0`, `func_003060A0`, `func_003B8C70`, `func_00306210`, `func_0033FAA0`,
`func_002F5560`, `func_002F28F0`, `func_002A9900`, `func_002A96B0`, `func_002A97E0`,
`func_0033A910`, `func_002AA630`.

Open, in order
1. `func_002F3180` (776 asm lines, not started).
2. `func_002F3DA0` (21): `round`'s `addiu` sinks to the end of the copy block (pre-allocation
   scheduler); the entry-form test gives the game's single load (row, game100 dump notes).
3. `func_002F3010` (46): step 1's default block placement; step 2's divide registers come from
   the pre-allocation order of the `memcpy` arguments (row).
4. `func_00393A40`, `func_003BAAB0` rows.
Rows to read: `docs/hard-functions.md` rows of the functions above (search the name).
