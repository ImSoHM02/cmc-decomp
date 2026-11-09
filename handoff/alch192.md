# alch197 hand-off (chain alch11v; alch200 did not reach these)

Read `docs/matching-log.md` "## alch197" (and "## alch195", "## alch192" for earlier levers). Blocks in
`build/alch197/` (`b1`-`b5.txt`, copies in `build/tools-shared/worker_tools/alch197/`); category list:
`build/alch197/tri.py alchemy_1169E0 REPORT OUT` (regenerate, the old tsv files are stale).

Open targets in 1169E0, smallest first:
1. `__nw__8igObjectFUiP12igMemoryPool` (64): misnamed `operator new(size_t, int extra)`; the
   signature lane (sig21) is renaming it, leave it alone until that merges.
2. `vfunc94__11igMediaFileFv` (68): five forms give 14 diffs; see its hard-functions rows and the 0x7C lead.
3. `vfunc64__18igMemoryDictionaryFv` (128): two tries in alch197's `b4`/`b5.txt`; next the count via
   `getCount()` or a `{key, value}` pair pointer for the -1 loop.
4. `vfunc7C__11igMediaFileFv` (136, write it beside 0x94 and compare load orders), igMemoryDictionary
   0x70/0x78, igDirectory 0x5C, igStringMetaField 0xA8 (a result local with one return),
   `init__17igArenaMemoryPoolFPvUlb` (140), `vfuncC0__17igStackMemoryPoolFv` (148, an inline),
   `vfunc40__12igMetaObjectFv` (160).
5. Then the plain named members from `tri.py`, smallest first, 4-6 per blocks file.

Skip (signature lane): `vfunc54__12igMemoryPoolFv`, `vfunc64__16igCallStackTableFv`, igCallStackTable
0x60/0x64/0x68, igArenaMemoryPool 0x190, `igMetaFieldFactory` and the factory prototypes.

What worked: existing bool inlines (`isRegistered()`) where the target has `sltu` before the branch;
C89 declarations placed for register numbering (later declarations took lower s-registers in alch200).
