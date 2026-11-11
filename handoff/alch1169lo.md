# alch1169lo chain hand-off (alchemy_1169E0 below 0x160000; after alch361)
Scripts: `build/alch361/` (apply.py, guard.py with R set; chkdiff.py CHK prints the differing
lines of build/try/alchemy_1169E0.chk; docs61.py/docs61b.py/eng61.py were this lane's doc edits).
One try of the unit takes about 40-70 s; about 100 s when a block is exact (full build too).
Candidates: `py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py
alchemy/alchemy_1169E0 116A00 160000 257 500` (smallest first).

Done in alch361 (matching-log "## alch361")
- func_001568F0 exact, bare (1404 bytes): igNamedPoolTable 0x10 is now
  `igRef<igMemoryPoolContextInfo> _contextInfo`; a `switch` with `case 5:` first, `case 1: case 4:`.
- func_00146EA0 guarded at 59 diff (4 tries, row): registers only, plus the first fill loop.

What worked: C89 declarations move s-registers (later-declared locals took the lower s-registers
in both functions here); a local count for an inner loop the target bounds with a hoisted
`_count`; `igTObjectList<T>::find(T*)` for a parent index with a stack temporary; a split data
label (`D_003F02CC` inside the `D_003F02C0` array) declared as its own extern.

Open targets, in order
1. func_00146EA0 (guarded; row): declare the fill loops' `count`/`data`/index at the top too, then
   the file (s3) / k-meta (s4) swap. One try left at most by the cap; it already had four.
2. func_0013D410 (340 instr.): an igFile open with igStringRef locals and two igFolder paths
   (instantiateFromPool__8igFolder, slot 0x54 by-value igRef return, igFile slot 0x5C); untried.
3. func_00135060 (320 instr.): the ark core's meta registration list (registerClass calls,
   `func_00135010(meta, name)` pairs); long but flat; untried.
4. vfunc6C__9igIGBFileFv, igCallStackTracer vfunc68, func_00136910, func_00156F10, func_00154A70,
   func_00135FF0, func_00155180 (cands list); then igMediaFile vfunc70 and func_0015E830.
Skip: vfunc68__9igIGBFileFv (takes an argument it passes to func_00146B20: rename first), and
the brief's Skip list (func_0013BD80, igAliasMemoryPool vfunc80, func_001575E0, ...).
Read: hard-functions row for func_00146EA0; matching-log "## alch361".
