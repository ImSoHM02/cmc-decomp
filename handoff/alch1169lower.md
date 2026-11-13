# alch1169lower hand-off (alchemy_1169E0 below 0x150000; after alch450)
Scripts: `build/alch450/` (ap2.py applies one `//== NAME` block bare; guard.py guards one
block; addlog436.py appends to the log; row440.py inserts a hard-functions row after an
anchor; cands_range.py lists candidates). One try takes about 3 min under `nice` on two
cores: batch 3-4 bodies per try. Don't put a `//== end` line in a blocks file.

Done (matching-log "## alch444" .. "## alch450"), exact and bare. alch450: `func_0012B170`
(496 B), igMediaFile `vfunc6C` (296 B), igExternalDirEntry `vfuncA0` (376 B), igEventTracker
`vfuncA8` (276 B) and `vfuncAC` (288 B).
What worked: twins as templates (`func_001321B0` for meta-field lists); flag save/restore
in igEventTracker is one store, `_flags = locked ? _flags | 2 : _flags & ~2;`; a block
local holding a field read early (`const char* name = _directoryName._string;`) when the
target loads it into an s-register before an earlier call (awaiting a ruling).

Open targets, in order
1. `func_0013BA30` (one try, 35 lines): `igRef<igObject> entry((igObject*)func_0013B210(dir,
   obj)); if (entry) return true; return false;`. Target loads the ref into a0 once and
   puts `li v0,1` in the second null test's delay slot; try `bool found = entry != NULL;`
   or `return entry != NULL;` with the ref in a block.
2. igMediaFile `vfunc64`: guarded, 1 diff line, row alch450 (binary call's `count * size`
   is CSE'd with bytes in ours).
3. `cands_range.py alchemy/alchemy_1169E0 0x116000 0x150000 40 80`, largest first; skip the
   `vfuncDC` of igBoolMetaField/igFloatMetaField (same kept buffer null test as the
   igIntMetaField row).
4. igEventTracker `vfuncBC` (row alch448) and `vfunc70` (row alch446).
Skip: `__dt__24igDriverDatabaseSettingsFv`, `__dt__23igDriverDatabaseSectionFv`,
func_00177EE0, func_00177130, func_00155FA0, func_00157810; every function with a row.
Avoid: awk, `$(...)` in commands, `for` loops, `python -`; use script files.
