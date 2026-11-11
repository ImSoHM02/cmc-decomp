# alch1169lo chain hand-off (alchemy_1169E0 below 0x160000; after alch358)
Scripts: `build/alch358/` (apply.py, guard.py with R set; rn64.py the slot rename, tagscan.py,
docs1.py/docs2.py this lane's doc edits). One try of the unit took about 60 s.
Candidates: `py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py
alchemy/alchemy_1169E0 116A00 160000` (smallest first; most of the list is on the Skip list).

Done in alch358 (matching-log "## alch358"):
- igDirEntry/igObjectDirEntry slot 0x64 renamed to take `void* ref` (`...FPv`); re-split, identical.
- igMemoryDirEntry vfunc60 exact, bare (944 bytes): a raw `igObjectList* entries = list;` local.
- func_0014A4A0 exact, bare (948 bytes), first try.
- func_00147CC0 guarded, 123 diff (3 tries; row). New header inline `igObjectList::insertSorted`
  and the `func_00116490` prototype in igObjectList.h.

What worked: `void* ref = entry->_ref; file->_refList->set(i, ref);` where the target loads the
value in the bounds test's delay slot (twice now); `entry == entry->vfunc60(file)` for `bne s2,v0`;
`file->setObject(i, ...)` for the count/release/bounded store.

Open targets, in order
1. func_00147CC0 (guarded; row): only two differences left, the zero tag byte the target stores
   to 0x8C(sp) just before releasing `_uniqueEntryList` (then `instantiateFromPool(NULL)`), and the
   list load before the insert's stack store. Find the construct that stores a tag before the
   release; tagscan.py finds no matched precedent.
2. func_0013CEF0: blocked. `func_0013AE30` is defined in this same file as
   `(igIntList*, const int*, int)`, so a call-site declaration with `(igStringRefList*, igStringRef, int)`
   (as alch321 in alchemy_1DDC30) conflicts in this unit: needs an orchestrator ruling first. The
   by-value igStringRef fits the target (temp at 0x54, released after the call).
3. func_0015E830 (214 diff after two tries, log only; blocks `build/alch355/e830b.txt`).
4. igMediaFile vfunc70 (vsscanf-like, 180 instructions): untried.
Spent (rows): func_0013B4D0, func_0014B870 (mwdump only).
Skip: the brief's Skip list, func_0013BD80, igAliasMemoryPool vfunc80, func_001575E0.
