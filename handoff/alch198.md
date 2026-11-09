# alch198 hand-off

Read `docs/matching-log.md` "## alch198" and "## triage2". Blocks in `build/alch198/` of the alch198 worktree
(copy `b2.txt` to your lane): `b1.txt` done, `b2.txt` written and not tried.

Done: `func_0022E840`, `func_00212D80` exact (1DDC30), the igTraversalFunctionList fill family. Lever: the inline
registration test `if (!C::_Meta || !C::_Meta->isRegistered()) C::registerClass();` then
`if (func_0015DE80(meta, C::_Meta)) func_0022EC60(list, meta, fn);`. The `igTraversalFunction` typedef is now in
the unit's head with forward declarations; `func_0022ED30` is `int (igTraversal*, igNode*)`.

Open targets, in order:
1. `func_0021CF50` (b2.txt): run `tools/lane/try.sh alchemy/alchemy_1DDC30 build/<lane>/b2.txt`. Before it, change
   the `func_0021E190` definition from `int ()` to `int (igTraversal* traversal, igNode* node)` (else a C-linkage
   conflict with the head declaration). If the early-return form misses, nest `else { ... }` blocks.
2. `func_0020C020`: `func_00207370(list, meta)` then a 17-arm else-if chain (`func_0015DE80(meta, X)`, no
   registration checks); declare each traversal function as `int (igTraversal*, igNode*)` in the head; several
   metas are `D_` symbols (check `config/symbol_addrs.txt` for their class before naming).
3. `func_00207370`: a local 34-entry `{igMetaObject*, igTraversalFunction}` table copied from `D_003F6750`, metas
   stored at run time; needs data placement (`tools/data_place.py`) or the provisional extern rule. Skip for now.
4. The rest of `protos.py` for both units (`build/tools-shared/worker_tools/triage2/protos.py`; regenerate with
   `tri3.py`/`sub3.py` from a fresh report), smallest first: `func_00213D90`, `func_0022EA60`, `func_001B3950`,
   `func_001B40C0`. Avoid the other lane's targets (`func_001A8930`, `func_001A75C0`, igVertexArray1_1 0xF4,
   igGeometry/igGeometryAttr slots).

No half-done work in the tree.
