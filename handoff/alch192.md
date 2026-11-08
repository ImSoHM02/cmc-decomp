# alch197 hand-off (chain alch11v)

Read `docs/matching-log.md` "## alch197" (and "## alch195", "## alch192" for earlier levers). Blocks in
`build/alch197/` (`b1`-`b5.txt`); category list: `build/alch197/tri.py alchemy_1169E0 REPORT OUT`
(a copy of triage1's; regenerate, the old tsv files are stale).

Done, exact: igObject new(size, extra, pool), igPsx2Thread 0x28, __internalObjectList 0x24
(`_Meta->isRegistered()`), igPsx2IopRpcConnection 0x28 (provisional `SemaParam param = D_003F06C0;`),
igPsx2File 0x58, igMediaFile 0x78; all six linked (unguarded), gates 0 worse. No half-done work in the tree.

Open targets in 1169E0, smallest first:
1. `__nw__8igObjectFUiP12igMemoryPool` (64): misnamed, it is `operator new(size_t, int extra)` on
   `D_00470AA0` (adds a1 to size and result, no pool). Needs the orchestrator's rename to `FUii` first.
2. `vfunc94__11igMediaFileFv` (68): five forms give 14 diffs; see its hard-functions row and the 0x7C lead.
3. `vfunc64__18igMemoryDictionaryFv` (128): two tries in `b4`/`b5.txt`; next the count via `getCount()`
   or a `{key, value}` pair pointer for the -1 loop.
4. `vfunc7C__11igMediaFileFv` (136), `init__17igArenaMemoryPoolFPvUlb` (140), `vfuncC0__17igStackMemoryPoolFv`
   (148, checks `_field18` twice: an inline), `vfunc40__12igMetaObjectFv` (160).

Skip (signature lane): `vfunc54__12igMemoryPoolFv` (reads a2), `vfunc64__16igCallStackTableFv` (reads a1).
Skip (other lanes): igArenaMemoryPool 0x190, igMemoryPool 0x54, meta-field slots, func_ helpers.

What worked: existing bool inlines (`isRegistered()`) where the target has `sltu` before the branch.
