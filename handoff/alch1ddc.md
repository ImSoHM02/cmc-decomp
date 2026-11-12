# alchemy_1DDC30 hand-off (after alch417)
Scripts: `build/alch417/` (R set in apply.py, guard.py, mkblk.py). `opdiff.py CHK` prints only
the opcode runs that differ in a try.sh `.chk`. `ed*.py` show the pattern: a python edit of a
block file into a new block, then try.sh. There are no m2c drafts for this unit in tools-shared;
read the asm (`cut -c30-140` of the .s file reads well).

alch417
- igSorter `vfunc54` (2688 bytes) guarded at 636 diff, equiv_check NOTE only (row). It returns
  `_dlist`: igSorter.h now says `igDisplayListAttr* vfunc54(...)`. New inline
  `igTNonRefCountedObjectList<T>::append(T*)` (igNonRefCountedObjectList.h).
- Worked: early `if (_outputCreated) return _dlist;`; `igAttr* attr = tmp[i]; set(i, attr);`
  (value read before the inline's checks); switch cases written 0, 1, 2 (target compares 2, 1, 0).
- Left: (1) opaque/first `setCount(count, 4)` keeps its parameter copy in a1/a2 in the target
  (transparent one does not); (2) the geometry `A || B` test with meta registration between the
  calls: a `bool` flag gives `andi 0xff` and an equiv_check WARN, so the draft uses nested
  `if (!...) { ...; continue; }` (layout differs, no WARN).
- Avoid: separate count locals, field re-read as the setCount argument, a one-argument
  `igIntList::setCount(int)` forwarder: all no change.

Open targets, in order
1. `func_00203AC0`, `func_0020CCA0`, `func_002218E0`, `func_0020EF40`, `func_002239D0`;
   then cands_range 500-1200 (igVertexArrayHelper `vfunc94`/`vfuncAC` are in it).
   `func_00203AC0` (680 instr., called as `(char* object, igCommonTraversal*)` near line 9883):
   matrix code (3 `igMatrix44f` ctors `func_001D9A20`, `func_001DC690` x3, `func_001DC8D0` x2),
   18 virtual calls, 7 `func_001A6FF0`, one igGeometryAttr type test, floats `D_004373F0`-`FC`.
2. igSorter `vfunc54`: mwdump of the opaque setCount (why the target keeps the copy).
3. `func_001FCE90`: fix the behav_check HIT (state+0x40 subtracts from 0 at the dnegu site)
   first, then mwdump the call blocks; run behav_check before committing.
4. `func_00208140` and `func_002082C0`: both want an mwdump of the vreg numbering.

Skip: the brief's Skip list; every function with a hard-functions row.
Rows to read: igSorter `vfunc54` (alch417); func_001FCE90 (alch414); func_00208140 (alch412);
func_002082C0 (alch342, alch412).
