# alch202 hand-off

Units `alchemy_1911B0` and `alchemy_1DDC30`. Read `docs/matching-log.md` "## alch202" and the rows of
`vfuncD4__16igVertexArray1_1FiPC7igVec2f`, `findBinding__11igAnimation...` and `func_001A75C0` in `docs/hard-functions.md`.
Blocks in `build/alch202/` of the alch202 worktree (gitignored): `a1.txt` (vfuncD4), `a2.txt` (func_001A75C0 at 12),
`b3.txt` (findBinding), `b4.txt` (vfunc80 first draft, 37), `keep1.txt` (the four exact ones). Run with `tools/lane/try.sh`.

Done (exact, unguarded): `vfunc64__17igCommonTraversalFl` (`stack->getCount() == 0` for the test so the else re-reads
`_count`), `vfunc6C__10igGeometryFi`, `vfunc40__10igGeometryFv`, `vfunc68__10igGeometryFib` (the attribute at
`this + D_00473D78->_offset`; test `_flags` directly, no local). `alchemy_1DDC30` now includes `alchemy/igGeometrySetAttr.h`
and declares `extern igMetaField* D_00473D78;`.

Open, in order:
1. `vfunc80__6igNodeFP6igNode` (0x222780): an inlined by-reference find (the parent is stored to the stack at 0x1C and
   loaded once before the loop), `func_0013AA20(list, index)`, then an `igResult` compared with `D_0042B270`. A plain loop
   scores 37; the shape wants a template `find(const T&)` / remove-returning-igResult inline on the list; ask for a ruling.
2. `vfunc94__10igGeometryFv`, `vfuncF8__19igPsx2VisualContextFPC7igVec4f`: not started (check the `Fv` against a1-a3).
3. `findBinding`: re-read of `_bindingList` each pass and a `sltu` bool test; an inline accessor (row).
4. `vfuncD4`: the 0.5 constant is loaded late and second (row); 3 tries done.
5. `func_001A75C0`: 12 now; the mask before the call next (row).
6. Category 2 of alch199's list (open members under 400 bytes) not started.

Avoid: heredocs and compound shell lines (the worktree guard refuses them); write files with the Write tool.
