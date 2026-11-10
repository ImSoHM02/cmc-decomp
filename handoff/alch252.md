# alch252 chain hand-off (after alch264)

List: `py -3 build/<lane>/cands2.py 40` from the worktree root (copy cands2.py and metamap.py from
`F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch258/`, absolute path).

alch264 (exact and unguarded, all in alchemy_1169E0): func_0014D190 (intern a string),
func_0016B930 / func_0016B9D0 (table side of the release, under the D_00470B28 igSemaphore lock),
igPsx2File vfunc70 (vscanf over the text buffer) and vfunc74 (vsprintf into the buffer).
`include/stdarg.h` va_arg fixed: `(*(type*)(((ap) += 8) - 8))` (the game reads the slot start).

Open targets, in order
1. The cands2 list for alchemy_1169E0, 1DDC30, 1911B0, 1C9820, 18D5C0, smallest first.
   Near the pool, still asm: func_0016B7E0 (lookup), func_0016B870 (insert), func_0016BAA0
   (binary search: table, key, char** found, int* index), func_0016BBA0, func_0016BC10.
   The lock pattern `if (D_00470B28) D_00470B28->vfunc7C(true); ... ->vfunc74();` matches as is.
2. func_00205670 and func_0022B160 (docs/matching-log.md "## alch255").
3. func_0016C120 (guarded, 29 words): inline member tail and nested ifs give no change (row);
   next is the whole function as an igBufferNode member, or the second merge call inlined.
4. func_00165FC0: only an unsigned / 64-bit index left (row), low priority.

Skip: func_0013E110 (row), vtable-writing ctors/dtors, func_001B0420 (empty `if`), igVec `__as__`,
igObjectDirEntry vfunc58/vfunc64.

What worked (alch264): a `void*` parameter cast at each use when a typed copy swaps s-registers;
`igBufferNode** first = &table->_owner->_first;` for an address register; declaration order of
address-taken locals sets their stack slots; `(unsigned int)(c - 'c') > 4` for `addiu`/`sltiu`
range tests; a `va_arg` value in a local to order it before a later `int x = 0;`.
Earlier: `size <= x` for `sltu at`; `0 <= x` for `slt at,v1,zero`; `x == 0` on u16 locals the target
re-masks; `if (ok) return offset; break;`; try.sh scores a block with `Class::method(` as that method.
Avoid: shell `for` loops; compound git commands; `&&`-chained shell commands with scripts.
Rows: hard-functions.md func_0016C120, func_00165FC0, func_0013E110.
