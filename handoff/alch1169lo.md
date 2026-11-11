# alch1169lo chain hand-off (alchemy_1169E0 below 0x160000; after alch345)
Scripts: `build/alch345/` (apply.py, guard.py, combine.py with R set; blocks w475f0.txt, e1.txt,
g2.txt; ed*.py edit scripts). One try of the unit took about 20 to 40 s this lane.
Candidates: `py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py
alchemy/alchemy_1169E0 116A00 160000 100 256` (smallest first).

Done in alch345 (exact, bare): func_0013EFD0 (660 bytes), igMetaField::vfuncE0 (596 bytes).
Guarded: func_001475F0 (6 diff, registers; row). See matching-log "## alch345".

What worked: C89 declarations assigned later for the s-register order (declared first gets the
highest s-register); `case 0: default:` sharing one call; a callee's return type set to `bool`
where the caller masks the result with `andi 0xFF` (func_0013F270, bytes unchanged); the
igStringRef inlines (`strings[n++] = s`, `igStringRef result(buffer); return result;`).
Avoid: func_001475F0 and func_00147840 share one colouring puzzle (the second loop's counter and
its `j * 4` temp swapped); declaration order and a separate counter did not move it.

Open targets, in order
1. Untried: igExternalDirEntry vfunc9C (func_00168110 returns an igRef<igDirectory> by value into
   a stack slot, then slot 0x5C, 0xA0, the callback, a field via func_00160A90), igCompoundMetaField
   vfuncDC (168 lines; likely a twin of igMetaField::vfuncE0's shape), igAliasMemoryPool vfunc180,
   func_00148BB0, func_00139D80, igMediaFile vfunc70, func_00147CC0, func_0015BF90.
2. func_0014A9B0 (IGB meta-field read, twin of func_001473B0): after the name search the found
   branch calls the field's slot 0x50 (getMeta) and drops the result before
   `func_00161B00(list, found ? field : NULL)`; needs a ruling on how to write that call.
3. Rows: igCallStackTable::vfunc68, func_00147840, func_001475F0 (registers);
   func_0015DCC0 (the `_offset` before `_isRunTime` idea is not equivalent: the run-time branch
   writes `_offset`; the row's dead `size` is an open ruling question).
Skip: func_0013D250, func_00135590, func_00147B10, func_0015F2C0, func_0012B170,
func_0013E300/func_0013E5B0, the igDriverDatabaseEntry family, every hard-functions row not named.
