# alch252 chain hand-off (after alch270)

List: `py -3 build/<lane>/cands2.py 40` from the worktree root (copy cands2.py and metamap.py from
`F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch258/`, and apply.py from alch269 or
alch270; fix apply.py's hard-coded worktree path `R` first).

alch270 (exact, in place, all in alchemy_1169E0): func_00145340, func_0014CEC0, func_00155F20,
func_00159400, func_0015A9F0, func_0015C5E0, func_00167ED0, func_0016CEB0, func_00185990.
func_0015C5E0's declaration now takes `(igMetaField*, igObject*)`. Details: docs/matching-log.md
"## alch270".

Open targets, in order
1. The cands2 list, smallest first, past the 32-word set: vfunc74__16igObjectDirEntryFv,
   vfunc74__9igElfFileFv, vfunc164__18igMallocMemoryPoolFv, then the 36-40 word entries.
2. vfunc54__13igStringTableFv (32 words, string hash `h ^= (h << 5) + (h >> 2) + c` mod the
   `_hashIndex` count): needs `int vfunc54(const char*)` in igStringTable.h; batch it with other
   header edits (a header change rebuilds every objdiff object, about 5 minutes).
3. Rows: func_0015BE60 (reload of `_values` in the loop), func_00161F10 (the `const T&` temporary
   on the stack), func_0013A690.
4. func_00205670 and func_0022B160 (matching-log "## alch255", classes unknown; metamap.py on their
   vtable slots), func_0016C120 (row).

Skip: out-of-line igRef template members with func_ names (func_0013D960, func_0018D540,
alchemy_1DDC30 func_001FEF30/func_001FEFB0: need mangled names); func_001D9B10 (VU0 asm);
func_00165FC0, func_0013E110 (rows); vtable-writing ctors/dtors; func_001B0420 (empty `if`);
igVec `__as__`; igObjectDirEntry vfunc58/vfunc64; igExternalIndexedEntry vfunc70 (rename).

What worked: first guesses from the asm shape matched 9 of 12 again. A non-virtual deleting
destructor in the unit's extern "C" style (`if (p) { free members; if (flag > 0) delete; } return p;`)
matches. Use `table->_records[i]._name` twice rather than a record-pointer local when the target
indexes from `this + i*size`. A libc function the unit lacks (vsnprintf) needs its extern line in
the block. Avoid compound shell commands with redirects; keep one build at a time.
