# alch1169lower hand-off (alchemy_1169E0 below 0x150000; after alch446)
Scripts: `build/alch446/` (ap1.py applies one `//== NAME` block bare; guard.py puts one block in
`#ifdef NON_MATCHING` / `#else INCLUDE_ASM` / `#endif`; addlog436.py appends to the log;
row440.py inserts a hard-functions row after an anchor line). One try ~1-3 min under `nice`
(an EXACT block also builds the full-build object, the slow part).

Done (matching-log "## alch444", "## alch446"), all exact and bare:
alch444: `func_00135590`, igAliasMemoryPool `vfunc144`, `func_00146C40`.
alch446: `func_00148140` (336 B), `func_0013C170` (344 B), `func_0013AFD0` (93 instr).
What worked: write straight from the asm in a matched neighbour's style (func_00148090 for
the IGB header writer, func_0013BD80 for the directory insert); keep an existing later
prototype's parameter types (the raw-ref caller's `void*`/`int`) and convert at the calls;
the `if (!X::_Meta || !X::_Meta->isRegistered()) X::registerClass();` idiom.

Open targets, in order (`cands_range.py alchemy/alchemy_1169E0 0x116000 0x150000 80 300`)
1. `__dt__24igDriverDatabaseSettingsFv` (raw-pointer members `_values`/`_name`: per element
   a vtable+8 call with 1, the list slot cleared, then two inline releases; see
   func_0015F5D0's inline release in matched dtors), igIGBFile `vfunc74`, igMediaFile
   `vfunc90`, igDriverDatabase `vfunc28`, igEventTracker `vfunc54`/`vfuncBC`,
   igExternalDirEntry `vfuncA0`, `func_00147B10`, `func_0012B170` (all untried).
2. Then the 40-80 band, largest first.
Skip: `__dt__23igDriverDatabaseSectionFv`, func_00177EE0, func_00177130, func_00155FA0,
func_00157810; igEventTracker `vfunc70` (row alch446: the dead 4-byte stack value);
every function with a hard-functions row.
Avoid: awk, `$(...)` in commands, `for` loops, `python -`; use script files.
