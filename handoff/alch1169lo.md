# alch1169lo chain hand-off (alchemy_1169E0, both halves; after alch388)
Scripts: `build/alch388/` (apply.py, addrow.py with R set; chkdiff.py reads build/try/*.chk;
mkc.py, mkp54b.py, mkp54d.py make the variants). One try of the unit takes about 60 s.
Blocks: b80c.txt (func_00155180, exact), p54a-p54d.txt (igPsx2File vfunc54 drafts; d is best, 23 diff).

Done in alch388 (matching-log "## alch388")
- func_00155180 (igNamedPoolTable slot 0x8C, 1856 bytes): exact, bare, build OK.
- igMemoryPoolInfo gained hand inline setters (setAliasedTo, setClass, ... setReleaseMessages).

What worked
- Inline field setters where the target keeps the object pointer in an s-register and stores at
  the field offset (`record->_object84->setClass(info->_class._string)`); a direct
  `obj->_class = s` keeps `&obj->_class` instead.
- `else if (index >= count)` for `slt` into a register; `count <= index` fuses `slt at`.
- Null default with the copy arm first (`s ? s : D_0042F108`) where the target lays it out first.
- `bool ok = true;` before a call puts the `daddiu 1` in the call's delay slot.

Open targets, in order
1. igPsx2File vfunc54: row written (23 diff). Needs rulings first: a `void*` inline clear helper
   with `if (p)` (keeps the target's null test) and fioOpen declared `(const char*, int, ...)`.
   The fioOpen prototype at the later igPsx2File site must change too (overloading error).
2. igArenaMemoryPool vfuncF0, igMallocMemoryPool vfuncD4/vfuncE4, func_00173680 (dlmalloc trim).
3. func_00173C80 after its twin func_00170FC0 (160 diff; drafts in worker_tools/alch377/fc0*.txt).
4. Then `cands_range.py alchemy/alchemy_1169E0 116A00 18D5C0 100 500`, smallest first.
5. Rows: func_0016F880 (187), igObjectDirEntry vfunc60 (77), func_00160060 (35), func_0016ED50.
Read: hard-functions row for igPsx2File vfunc54; rows for func_0016F880, igObjectDirEntry vfunc60.
Avoid: `_isLarge == 1 && _isFree` in func_0016F880; more prologue spellings for func_0016ED50.
