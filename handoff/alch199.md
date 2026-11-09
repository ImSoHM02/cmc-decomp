# alch199 hand-off

Units `alchemy_1911B0` and `alchemy_1DDC30`. Read `docs/matching-log.md` "## alch199" and the three triage2 rows in
`docs/hard-functions.md` (`func_001A8930`, `vfuncF4__16igVertexArray1_1Fv`, `func_001A75C0`; alch199 added its tries).
Scripts in `build/alch199/` of the alch199 worktree: `rn.py` (pairs file), `vtfix.py` (writes `build/alch199/vtdiag.txt`),
`tri3.py`/`sub3.py`/`guard.py`/`protos.py` (copied from triage2), `rows.py`, `addtext.py`; blocks `b1`-`b3.txt`.

Done: igGeometryAttr 0x7C is `void (const igMatrix44f* matrix)` (base pure, one override
`vfunc7C__17igGeometryAttr1_5FPC11igMatrix44f`, 0x111760, renamed in config and 1027D0). `vfunc64__10igGeometryFPC11igMatrix44f`
exact first try (`unsigned int` count and index, the inline cast as `item && func_00160B00(...)`, the format nibble as an
`unsigned char` local); kept guarded: run `tools/unguard_loop.sh alchemy/alchemy_1DDC30 build/alch199/report.json` first (not run).

Open, in order:
1. Named members of these two units that call only typed slots, smallest first (not started): `vfuncD4__16igVertexArray1_1FiPC7igVec2f`,
   `vfunc64__17igCommonTraversalFl`, `vfunc6C__10igGeometryFi`, `findBinding__11igAnimation...`, `vfunc40__10igGeometryFv`,
   `vfunc68__10igGeometryFib`, `vfuncF8__19igPsx2VisualContextFPC7igVec4f`, `vfunc80__6igNodeFP6igNode`, `vfunc94__10igGeometryFv`.
   Check each `Fv` name against the asm (a1-a3 read means a placeholder slot for a signature lane).
2. `func_001A75C0`: the return type alone does not help (19 both ways). Next: the `and` of `result` written back first as its
   own statement after the call, `n = func_001A7590(...); result &= ~0xF0000; result |= n << 16;` with `n` the return type.
3. `func_001A8930` and `vfuncF4`: register permutations; the dump tools (`build/tools-shared/worker_tools/alch187/t.sh`) next,
   not more spellings.

Avoid: heredocs and compound shell lines in Bash (the worktree guard refuses them); write files with the Write tool.
