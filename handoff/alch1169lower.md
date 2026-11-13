# alch1169lower hand-off (alchemy_1169E0 below 0x150000; after alch452)
Scripts: `build/alch452/` (ap2.py applies one `//== NAME` block bare; guard.py guards one
block; addlog436.py appends to the log; row440.py inserts a hard-functions row after an
anchor; cands_range.py lists candidates). One try takes 1-3 min under `nice`: batch 4-5
bodies per try. A body that calls a still-INCLUDE_ASM function needs its prototype when
applied alone (the try block may have declared it).

Done (matching-log "## alch444" .. "## alch452"), exact and bare. alch452: func_00146B20,
func_00148A90, igIGBFile `vfunc30`, func_0013BAF0, func_0013FE10, func_0013FF20,
func_0014B760, func_0013DC60 (8, 2,172 B).
What worked: plain C straight from the asm; twins written together; `igSemaphoreLock` for
igEventTracker's stack-copied `_lock`; `x == -1` for `not`/`sltiu`; forward declarations
(`class igDriverDatabaseEntry;`) for classes defined later in the file.

Open targets, in order
1. `cands_range.py alchemy/alchemy_1169E0 0x116000 0x150000 40 80`, largest first:
   func_0013AC80 (insertion sort with memmove, 72), func_0013A370 (igDataList capacity
   worker: find `func_0015DB30`/`func_0015B640` signatures first), func_00147A10,
   func_00148500, func_0014C620, func_0013BC80, igIGBFile `vfunc0C`, then the 60s.
2. `func_0013BA30`: row alch452 (three shapes tried; next an int return or a dump).
3. igMediaFile `vfunc64` (guarded, 1 line, row alch450); igEventTracker `vfuncBC`, `vfunc70`.
Skip: `__dt__24igDriverDatabaseSettingsFv`, `__dt__23igDriverDatabaseSectionFv`,
func_00177EE0, func_00177130, func_00155FA0, func_00157810, igBool/igFloatMetaField
`vfuncDC`; every function with a row.
Avoid: awk, `$(...)` in commands, `for` loops, `python -`; use script files.
