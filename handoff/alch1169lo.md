# alch1169lo chain hand-off (alchemy_1169E0 below 0x160000; after alch355)
Scripts: `build/alch355/` (apply.py, guard.py, combine.py, chkdiff.py with R set; rows.py, row60.py,
eng.py are this lane's doc edits). One try of the unit took about 60 to 90 s.
Candidates: `py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py
alchemy/alchemy_1169E0 116A00 160000` (smallest first; most of the list is on the Skip list).

Done in alch355: igExternalDirEntry vfunc9C exact, bare (608 bytes; its header return type is now
`bool`). igMemoryDirEntry vfunc60 guarded at 41 diff (3 tries; row). See matching-log "## alch355".

What worked: a C89 `igMemoryPool* pool;` declared above another local to swap two s-registers
(pool against the ark core's resource); `igRef<igDirectory> d = func_00168110(...)` for a by-value
igRef return; `igDynamicCast<T>` into an igRef where the target stores in each arm;
`list->_count <= index` for a fused `slt at` + `bnez` (`!(index < count)` and `index >= count` put
the compare in v0); a C89 `int i;` at the top to give the loop count a2 and the index a3.

Blocked by signatures (rename batch first; mangled names change):
- igDirEntry `vfunc64` takes `void*` (the entry's `_ref`): func_00147CC0 and func_0014A4A0 call it
  with `entry->_ref` in a1 (`vfunc64__10igDirEntryFv`, `vfunc64__16igObjectDirEntryFv`).

Open targets, in order
1. igMemoryDirEntry vfunc60 (guarded, 41 diff, 3 tries spent; row): the next lane may give it its
   row's next step (a raw `igObjectList* entries = list;` local for the loop and the final append).
2. func_00147CC0, func_0014A4A0 after the vfunc64 rename (both also use the igObjectList sorted
   insert: `func_00116490(list, obj)` then `func_0013A800(list, index, 1, &obj)` on the counted
   argument's stack slot; no inline exists for it yet: ask for a ruling before adding one).
3. func_0013CEF0 (igDriverDatabase lookup): calls `func_0013AE30` (igIntList's find, out of line) on an
   igStringRefList with an igStringRef: needs a ruling on how the original typed that call.
4. func_0015E830 (the class register routine, 976 bytes): a 15-byte copy of D_0042ADA0 into a 0x104
   stack buffer (ld/lwc1/lh/lb, no memset) then `strcat(buf, name)`, buffer unused afterwards; five
   stack arguments; `list = parentRegister();` through igRef's copy assignment.
5. igMediaFile vfunc70 (vsscanf-like, `_ctype_`, va_list arithmetic): untried.
Spent (4 tries each, rows): func_0013B4D0 (3 diff), func_0014B870 (2 diff): mwdump only.
Skip: the brief's Skip list, func_0013BD80, igAliasMemoryPool vfunc80, func_001575E0.
