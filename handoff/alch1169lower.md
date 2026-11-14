# alch1169lower hand-off (alchemy_1169E0 below 0x150000; after alch457)
Scripts: `build/alch457/` (alch454's set: ap2.py applies one `//== NAME` block bare;
guard.py guards one; row440.py inserts a hard-functions row after an anchor; addlog436.py;
cands_range.py `--root WT`). A try takes 1-4 min under `nice` (an EXACT one runs the full build).

Done (matching-log "## alch457"): func_0013AB90, func_0013A370 exact and bare.
Guarded: func_0013DB20 (row: loop entry test), func_0014CC20 (row: memset registers).
What worked: a call's argument written inline where a local got sunk past a later call;
`unsigned int` parameter where the target divides with `divu`; a min local before memcpy.

Open targets, in order
1. func_00134CD0 (52): needs a ruling: it stores 0/1 into the `const igResult` D_0042B270 /
   D_0042B278 and passes `&local` (= &D_00462520) to the empty func_00134CC0.
2. func_00134DA0 (64) and the ark core's creation: `delete D_00470908` / `new igArkCore`
   once 0x137310/0x137320 are renamed igArkCore's operator new/delete (proposed).
3. func_0013F490 (48): deleting destructor of a third driver-database class (vtable
   0x00461C28 at +8, igObject refs at 0 and 4): needs the class and a name.
4. func_0013DB20 / func_0014CC20 rows; func_0013BA30 (row), igMediaFile `vfunc64`,
   igEventTracker `vfuncBC`, `vfunc70`.
Skip: out-of-line `igRef<T>` destructors (0x11BD20-0x11BF20, 0x13D960), every primitive
`vfuncDC` (shared row with igIntMetaField's), the allocator family, the hand-off skip list.
Avoid: awk, `$(...)`, `for` loops, `python -`; use script files.
