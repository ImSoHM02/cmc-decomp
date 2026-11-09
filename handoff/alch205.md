# alch205 hand-off

Units `alchemy_1911B0` and `alchemy_1DDC30`. Read `docs/matching-log.md` "## alch205" and the hard-functions rows of
`func_001B3BE0` and `func_001B40C0`. Blocks in `build/alch205/` of the alch205 worktree (gitignored): `b5.txt` (the
committed head and both bodies), `b3.txt`/`b4.txt` (the two exact spellings of func_001B3BE0 waiting for a ruling),
`addrow.py` (insert a row file after an anchor line), `ge.py` (handbook edit). Run with `tools/lane/try.sh UNIT BLOCKS`.

Done:
- `func_001B3A40` exact and unguarded: `isUsed`, then the GS free (`func_001B40C0`) when `_node` is set,
  `slot->_04 = NULL` (igRef release), free of `_10`, then the free-list push written like `vfuncB4` (grow by 8 through
  `func_0014F6B0(list)->vfuncD4`).
- `igPsx2ClutEntry` merged into `igPsx2ClutSlot` (word 0x10 is now `void* _10`); `func_001B37A0` takes the slot.

Half-done:
- `func_001B3BE0` guarded (switch version, 65 diffs, all from the report-answer test). Exact with either
  `if (r == 1) {} else if (r == 2) D_0046EA0C = true;` or `if (r != 1 && r == 2)`. Needs an orchestrator ruling; once
  one is accepted, put it in and unguard. Everything else in the body is exact (`_freeCount <= 0` gives the `bgtz`).

Open, in order:
1. `func_001B3BE0` after the ruling (above).
2. triage2's `protos.py` list smallest first (regenerate with `tri3.py`/`sub3.py` from `build/alch205/report.json`);
   not started this lane.
3. alch199 category 2 (open unwritten members under 400 bytes, smallest first).
4. `func_001B40C0` (its row), `vfunc94__10igGeometryFv` (one attempt each; untried here).
5. `vfunc80__6igNodeFP6igNode`, `findBinding`: dump lane.

Avoid: heredocs, compound shell lines and `sed NNNr file` (the worktree guard refuses them; use a python script with
`newline=""`). Run the gates before `tools/unguard_loop.sh`: it needs a report of the current source.
