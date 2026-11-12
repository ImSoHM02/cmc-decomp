# alch1169lo chain hand-off (alchemy_1169E0, both halves; after alch387)
Scripts: `build/alch387/` (apply.py, guard.py, addrow.py with R set; combine.py, chkdiff.py;
log1.py appends a text file to matching-log). One try of the unit takes about 40-60 s.
Blocks: v68a-v68d.txt (igCallStackTracer vfunc68; d is the exact one), a70.txt (func_00154A70).

Done in alch387 (matching-log "## alch387")
- igCallStackTracer vfunc68 (1460 bytes) and func_00154A70 (1800 bytes): exact, bare, build OK.
- `igNamedPoolRecord::_object84` is now `igMemoryPoolInfo*` (all functions byte-identical).

What worked
- A string literal in `strcpy(text, "\n")`: MWCC inlines it as lh/sh and the tools resolve the
  literal to the original's rodata label (D_00429A10). Literals are usable for such copies.
- `while (*name && *name != 'x' && n < 0xFF)` with `*name` re-read gives the target's
  sltu/xori + one sign-extended copy; a `char f = *name` local does not.
- Frame order: the first declared array gets the higher stack slot.
- igStringRef fields copied as `dst->_f = src->_f._string;` (operator=(const char*), interning).
- `extern "C" igResult func_X(Class* table, ...)` for a func_-named slot (rename queued).

Open targets, in order
1. func_00155180 (igNamedPoolTable slot 0x8C, 513 asm lines): the reverse of func_00154A70
   (info into record `index`; index -1 appends at `_count` at 0x08, then the
   func_00159600/func_001596F0/func_00159850/func_00159910 context-info calls). Write it from
   a70.txt's shape: same igStringRef copies, `strncpy(record->_name, info->_name or D_0042F108, 0x7F)`.
2. func_00173C80 (func_00170FC0's igResult twin; fc0 is 160 diff, so match fc0 first).
3. igPsx2File vfunc54 (two jump tables), igArenaMemoryPool vfuncF0, igMallocMemoryPool
   vfuncD4/vfuncE4; func_00173680 (dlmalloc trim shape, 284 instructions).
4. Then `cands_range.py alchemy/alchemy_1169E0 116A00 18D5C0 100 500`, smallest first.
5. Rows: func_0016F880 (187, one `_isLarge` reload), igObjectDirEntry vfunc60 (77),
   func_00160060 (35), func_0016ED50 (403, s-register rotation).
Read: hard-functions rows for func_0016F880, igObjectDirEntry vfunc60, func_00160060.
Avoid: `_isLarge == 1 && _isFree` in func_0016F880; more prologue spellings for func_0016ED50.
