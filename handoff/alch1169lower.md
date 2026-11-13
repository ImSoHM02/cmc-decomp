# alch1169lower hand-off (alchemy_1169E0 below 0x150000; after alch454)
Scripts: `build/alch454/` (ap2.py applies one `//== NAME` block bare; guard.py guards one
block; addlog436.py appends to the log; row440.py inserts a hard-functions row after an
anchor; cands_range.py lists candidates, `--root WT`). One try takes about 1 min under
`nice`: batch 3-5 bodies per try, then apply the exact ones while the next try is written.

Done (matching-log "## alch444" .. "## alch454"), exact and bare. alch454: func_0013AC80,
func_0013BC80, func_00147A10, func_00147FA0, func_00148500, func_0014C620, igIGBFile
`vfunc0C` (7, 1,768 B). Guarded: func_0014CC20 (row; 3 lines at the memset).
What worked: plain C from the asm; C89 declarations reordered until the s-registers match
(the sort needed `start, i, count, temp, item`); `i > 1 ? i - 1 : 1` where the target puts
the false-side constant in the first delay slot with `slti at`; twins from one body.

Open targets, in order
1. func_0014CC20 (row: a `data` local or a size local before the memset).
2. `cands_range.py alchemy/alchemy_1169E0 0x116000 0x150000 40 80`: func_0013AB90 (60),
   func_0013DB20 (60: an object with its vtable at +4, release loop over the entries; read
   the labels in the .s, the stripped view hides the loop order), func_00134DA0 (64: global
   shutdown under D_00470908, 64-bit counter D_00470918, two inline string releases through
   func_0016BEE0), func_00134CD0 (52), func_0013F490 (48).
3. `func_0013A370` (igDataList capacity worker: find `func_0015DB30`/`func_0015B640`
   signatures first).
4. `func_0013BA30` (row alch452), igMediaFile `vfunc64` (guarded, row alch450),
   igEventTracker `vfuncBC`, `vfunc70`.
Skip: `__dt__24igDriverDatabaseSettingsFv`, `__dt__23igDriverDatabaseSectionFv`,
func_00177EE0, func_00177130, func_00155FA0, func_00157810, igBool/igFloatMetaField
`vfuncDC`; every function with a row.
Avoid: awk, `$(...)` in commands, `for` loops, `python -`; use script files.
