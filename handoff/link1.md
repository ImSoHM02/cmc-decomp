# link1 hand-off

Lane: link template and inline copies (bare `INCLUDE_ASM` that objdiff scores 100%) from C.

Done (20 of the 74 in these units; bare count 175 -> 155):
- alchemy_18D5C0: all 3. alchemy_238790: all 5 (includes moved). alchemy_1911B0: 9 of 11.
- alchemy_1027D0: 1 of 20 (0x10FAA0). alchemy_1C9820: 2 of 39 (0x1D90E0, 0x1D9160).

What works:
- Delete the `INCLUDE_ASM` line. `tools/cc.py` `dead_strip()` keeps the weak copy, because its
  name is still a function file of the unit. The full build must print OK.
- Template members come at the file's end, template by template (`igTNonRefCountedObjectList`,
  `igTObjectList`, `igTDataStack`, `igTDataList`), with the instances in reverse order of
  instantiation. To fix the order, include the header of the instance that should come last
  first, above the `alchemy_twins.py` block (see 238790, 1911B0).
- Check the order before a full build. Compile the object alone (`ninja -j4
  build/src/alchemy/UNIT.c.o`), then list its `.text` functions by section index
  (`readelf -sW`). Lane scripts in build/link1/ are gitignored, so copy them from the report
  if needed.

Open, in order:
1. alchemy_1C9820 tail (37): original order is all vfunc54, three vfunc58, then the vfunc44 in
   reverse. Try splitting igTDataList<T> (include/alchemy/igDataList.h) into a base template
   with vfunc54 and a derived one with vfunc44. That changes a shared header: check every unit.
   Row: docs/hard-functions.md "alchemy/alchemy_1C9820 | template and inline copies".
2. alchemy_1027D0 (18 left): the unit spans several original files. The copies sit at each
   file's end, so this needs a split change (orchestrator). 0x106D50 keeps its file name for game C.
3. alchemy_1911B0 0x1928D0 needs `instantiateVtable__14igVertexArray2Fv` in C. 0x1ADB10 needs
   the guarded `vfuncEC` linked.
4. Other units in count2's list (alchemy_1169E0, alchemy_1DDC30, ...): same method.

Read: docs/matching-log.md "## link1", docs/matching-notes.md section 5 (Alchemy, link1 bullet).
