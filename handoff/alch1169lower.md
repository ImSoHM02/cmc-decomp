# alch1169lower hand-off (alchemy_1169E0 below 0x150000; after alch444)
Scripts: `build/alch444/` (alch440's ap1.py, cands_range.py, addlog436.py, row440.py; cut.py
removes an ap1.py overrun: ap1.py copies everything after its marker to the end of the file, so
apply only one-block files; make a one-block copy of a multi-block try file first).
One try ~1-2 min under `nice -n 19`; two functions per try file is fine.

Done in alch444 (matching-log "## alch444"), all exact and bare:
`func_00135590` (504 bytes), igAliasMemoryPool `vfunc144` (312), `func_00146C40` (308).
What worked: a sibling as template (igArenaMemoryPool `vfunc144`); the header's igStringRef
`operator=`s; a loop-body local for a call result the target computes before the list field
(nested in the argument list the field load came first, in an extra saved register).

Open targets, in order (`cands_range.py alchemy/alchemy_1169E0 0x116000 0x150000 80 300`)
1. igEventTracker `vfunc70` (0x142160, 80): vfunc6C's twin (source just above it). The 4-byte
   value goes to sp+0xC and is never read (a local array or struct?); then `*size = 0` and a
   varint decoded straight into `*size`, the 0x80 test re-loading the byte.
2. `__dt__24igDriverDatabaseSettingsFv`, func_00148140, func_0013C170, igIGBFile `vfunc74`,
   igMediaFile `vfunc90`, func_0013AFD0, igDriverDatabase `vfunc28`, igEventTracker
   `vfunc54`/`vfuncBC`, igExternalDirEntry `vfuncA0`, func_00147B10, func_0012B170 (all untried).
3. Then the 40-80 band, largest first.
Skip: `__dt__23igDriverDatabaseSectionFv`, func_00177EE0, func_00177130, func_00155FA0,
func_00157810; every function with a hard-functions row.
Avoid: awk, `$(...)` in commands, `for` loops, `python -`; use script files.
