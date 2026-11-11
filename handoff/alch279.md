# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Size list: `remain.py`
(copy the .py/.txt tools from worker_tools/alch373; set R in apply.py, guard.py, getnm.py and the
mk*/fix* scripts). PS2 layer 23DC20..261EF0 is out.

alch373 (log "## alch373"): two new guarded drafts, no match.
- igPsx2VisualContext `vfunc20` (1436 bytes): 120 diff, all s1/s2 swapped in the twelve inlined
  `igMatrixStack::push` calls (target: stack s1, index s2). Rest exact (59.94f video rate,
  twin func_001B2120's table build). Block `build/alch373/v20d.txt`.
- igVisualContext `vfunc41C` (1440 bytes): 271 diff. Lever that worked: an inline
  `igCustomStateCollection::setName(const char*)` (header, hand: alch373) fed `key.getString()`:
  first 0x114 bytes exact. Open: the free-slot `find((T*)NULL)`; the target reads the list
  first, stores the null, reads the count, then loads the null; ours stores first and keeps the
  list in a0 for the branches. Block `build/alch373/v41g.txt`.
- `getnm.py UNIT NAME SIGPREFIX OUT` writes a guarded body as a bare try block (to rescore it).

Open targets, in order
1. The 257..500 list for 1911B0 after these two: vfunc208, func_001C6610, igVertexArray2
   vfunc54, func_001A0950, igPointSpriteExt vfunc78. Then
   `cands_range.py alchemy/alchemy_1C9820 1C9820 1DDC30 257 500` (not started).
2. vfunc41C's find shape (row); vfunc20's push allocation (row: wants a dump).
3. Rows: vfuncAC (4 diff), func_001A7020, func_001A3C90, func_001D43A0.

Tried and dead (rows updated): vfuncE4/E8 with a loop-body `float c` (31, same);
func_001C3E40 with size locals before the call (6, same; the three loads are rescheduled).

Skip (besides the brief's list): arkRegisterFields__15igVisualContextFv (asm data tables).

Avoid: heredocs, `python -`, shell chains, awk programs (the harness refuses them), `sed` with a
variable in a worktree command.
Rows to read: vfunc20__19igPsx2VisualContextFi, vfunc41C__15igVisualContextFPP8igObjectUiPCc.
