# alch206 hand-off

Units `alchemy_1911B0` and `alchemy_1DDC30`. Read `docs/matching-log.md` "## alch206" and the hard-functions rows of
`func_001FC970`, `func_0021D1D0` and `vfunc94__10igGeometryFv`. Scripts in `build/alch206/` of the alch206 worktree
(gitignored): `tri.sh` (runs alch199's `tri3.py`/`sub3.py`/`protos.py` on both units from `build/alch206/report.json`),
`small.py` (bare INCLUDE_ASM functions under 400 bytes, smallest first), `put.py`/`put2.py` (insert a guarded body),
`rows2.py`, `ge.py`. Blocks `b1.txt`..`b8.txt` (run with `tools/lane/try.sh alchemy/alchemy_1DDC30 BLOCKS`).

Done:
- `func_00213F30` exact and unguarded (path walk: igTransform `vfunc94` + `func_001D9D70` multiply unless
  `_target`, igTimeTransform `vfunc9C` updates the time; written straight from the asm, first try).
- `func_0021D1D0` guarded NON_MATCHING (10 diffs, registers only: matrix stack and push index swap s1/s2). The node
  list part is exact once the clear loop has its own `int n = list->_count` and index `j`.
- `func_001FC970` prototype is now `bool` (returns true when it binds). Left INCLUDE_ASM: the body differs only by
  the target's `sltu` on `_hierarchy` before the branch, and equiv_check WARNs on that, so no guarded body is kept.
- `extern const igMatrix44f D_00437160` (the identity matrix) declared in `alchemy_1DDC30.c`.
- `vfunc94__10igGeometryFv`: `int` index tried as `for` and `while` (34 each); row updated.

Open, in order (triage2 prototype list, smallest first; see `tri.sh` output):
1. `func_002280E0` (228, raw `void*` proto),
   `func_00209080` (352), `func_001FE350` (420),
   `func_002317C0` (440), `func_00200C80` (484); in 1911B0 `func_001B8BD0` (572), `func_001BEC20` (580),
   `func_001B34C0` (596).
2. alch199 category 2 (other open unwritten members under 400 bytes). The many 8-12 byte `func_` stubs
   (`*p = 0; return p;`, `return a0;`) are vtable entries only referenced from instantiateVtable: they need
   class/slot names from the orchestrator first.
3. `func_001B40C0` (its row; untried this lane).
4. `func_001FC970` and `func_0021D1D0`: next steps in their rows.
5. `func_001B3BE0` waits for a ruling; `vfunc80__6igNodeFP6igNode`, `findBinding`: dump lane.

Avoid: heredocs, compound shell lines and `for` loops (the worktree guard refuses them). Run the gates before
`tools/unguard_loop.sh`. A guarded body whose only difference is a compare shape draws an equiv_check WARN.
