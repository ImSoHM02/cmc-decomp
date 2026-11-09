# alch203 hand-off

Units `alchemy_1911B0` and `alchemy_1DDC30`. Read `docs/matching-log.md` "## alch203" and the hard-functions rows of
`vfunc80__6igNodeFP6igNode`, `vfunc94__10igGeometryFv` and `findBinding__11igAnimation...` (the 0x1FC740 row with
"alch203" in its status). Blocks in `build/alch203/` of the alch203 worktree (gitignored): `v80.txt` (vfunc80 body for
the by-value remove), `g94.txt` (vfunc94, switch form; the if/else-if form scores better), `fb.txt` (findBinding with
`isReflected()`), `f8a.txt` (vfuncF8, kept). Run with `tools/lane/try.sh UNIT BLOCKS`.

Done (exact, unguarded): `vfuncF8__19igPsx2VisualContextFPC7igVec4f` (vfuncFC's form: both colour expressions written
out in the compare and the store, no locals).

No header members committed: the list find/remove and the igAnimationBinding bool were tried and reverted (rows).

Open, in order:
1. `vfunc80__6igNodeFP6igNode`: 36 with `igResult remove(T* item)` (by value, `igResult result` local set in both
   branches, `find(&item)` on a `find(T* const*)`) on `igTNonRefCountedObjectList<T>`. Left: the target stores the
   parent before reloading `_parentList` for the inline's `this`; ours reuses the null test's load. Next tries in the row.
2. `vfunc94__10igGeometryFv`: 34; the loop guard (`sltu at,zero,count`) and the 3/4 constants after it. Row.
3. `findBinding`: 24 best (alch202 form); the bool member route gives a branchy bool, not `sltu`. Row.
4. `func_0022EA60` (1 diff, beq operand order): untried here; idea: an inline `igObject` member comparing
   `getMeta() == meta` with the meta argument evaluated first (needs a ruling), or `switch (result)`.
5. `func_001B3950`, `func_001B40C0`, then triage2's `protos.py` list smallest first; then alch199 category 2.

Avoid: heredocs and compound shell lines; edit with the Write/Edit tools or small python scripts run by path.
Final GATES: build OK, gates 4/4 passed, 0 WARN/HIT, 1 better (1 now 100%), 0 worse, 0 new; matched 7647 -> 7648.
