# alch207 hand-off

Units `alchemy_1DDC30` and `alchemy_1911B0`. Read `docs/matching-log.md` "## alch207" and the hard-functions rows of
`func_001FC970` and `func_0021D1D0`. Scripts in `build/alch207/` of the alch207 worktree (gitignored): `p1.py`..`p4.py`
(one-off source edits), blocks `b1.txt`..`b3.txt` (run with `tools/lane/try.sh alchemy/alchemy_1DDC30 BLOCKS`).
For triage use alch206's `tri.sh` and `small.py` in `build/tools-shared/worker_tools/alch206/`.

Done:
- `func_002280E0` exact, first try: `igSorter::_emptyGeometry` (0x64, the 24th name of `arkRegisterFields`; the
  field list fits size 0x84 exactly, so the offsets 0x2C..0x80 can be filled in from the names) gets the attribute,
  `func_00229CC0` re-sorts, then its `_attributes` list is released and cleared (the same two-loop shape as
  `func_0021D1D0`: second loop with its own `int n = list->_count` and index `j`). Caller `func_00224700` now passes
  typed pointers (`igSorter*`, `igAttr*`, `igAttrStackManager*`).
- `func_00209080` exact (third build): igTransform matrix attr pop. `_target` 0 is the model-view stack, 9..16
  texture-matrix units, else vertex-blend matrix `_target - 1`. Levers: `int result;` declared first (s2/s3 swap),
  the popped attr read before the `_popProc` test with `int last = stack->_count - 1;` (accepted ruling form).
  It returns int (2 when `func_0022ED40` says 2); the first parameter is unused. Callers cast to `igTransform*`
  and `igCommonTraversal*`.

Open, in order:
1. `func_001FE350` (420), `func_002317C0` (440), `func_00200C80` (484); in 1911B0 `func_001B8BD0` (572),
   `func_001BEC20` (580), `func_001B34C0` (596).
2. alch199 category 2 (bare INCLUDE_ASM under 400 bytes, `small.py`), skipping the 8-12-byte vtable stubs.
3. `func_001FC970` (guarded body + proposed `gate_known` entry, per the alch206 ruling), then `func_0021D1D0`.
4. `func_001B40C0` (its row). Skip `func_00167BD0` callers, `vfunc80__6igNodeFP6igNode`, `findBinding`.

Avoid: editing the source while the gates run (try.sh copies and restores the unit). Heredocs, compound
shell lines and `for` loops are refused by the worktree guard; write scripts with the Write tool.
