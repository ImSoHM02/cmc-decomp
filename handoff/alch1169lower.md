# alch1169lower hand-off (alchemy_1169E0 below 0x150000; after alch448)
Scripts: `build/alch448/` (ap2.py applies one `//== NAME` block bare, stopping at the next
`//== ` line; guard.py guards one block; addlog436.py appends to the log; row440.py inserts a
hard-functions row after an anchor). One try ~1-2 min under `nice`; batch 3-4 bodies per try.

Done (matching-log "## alch444", "## alch446", "## alch448"), all exact and bare.
alch448: igIGBFile `vfunc74` (368 B), `func_00147B10` (424 B), igDriverDatabase `vfunc28`
(372 B), igMediaFile `vfunc90` (368 B), igEventTracker `vfunc54` (384 B), all first try.
What worked: write straight from the asm; header inlines carry most of it (igDynamicCast,
igObjectList::setObject, igTObjectList::findSorted, igDataList::setCapacity, igIntList::set);
compare operand order sets load order (`_bufPos > _fileSize`); `x == y ? 0 : -1` gives
xor/sltu/negu. A callee whose only earlier prototype is under NON_MATCHING needs one above
your function or the full build fails (try.sh prints "full build failed ... base exact").

Open targets, in order
1. igExternalDirEntry `vfuncA0` (0x1455xx, untried: instantiates an igIGBFile, `vfunc6C` on
   the name at 0x1C, on failure retries with dir 0x28 + D_00429E88 + name built with
   func_00160BA0/strcpy/strcat, frees with func_00160D80, then func_0013C2E0 lookups).
2. `func_0012B170` (untried).
3. `cands_range.py alchemy/alchemy_1169E0 0x116000 0x150000 40 80`, largest first.
4. igEventTracker `vfuncBC`: row alch448 (94 vs 96, only the bool-shaped empty test left).
5. igEventTracker `vfunc70`: row alch446.
Skip: `__dt__24igDriverDatabaseSettingsFv` and `__dt__23igDriverDatabaseSectionFv` (defining
them writes the vtables and needs the base destructor inline; needs an orchestrator plan),
func_00177EE0, func_00177130, func_00155FA0, func_00157810; every function with a row.
Avoid: awk, `$(...)` in commands, `for` loops, `python -`; use script files.
