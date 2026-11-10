# alch252 chain hand-off (after alch265)

List: `py -3 build/<lane>/cands2.py 40` from the worktree root (copy cands2.py and metamap.py from
`F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch258/`, absolute path).

alch265 (exact and unguarded, all in alchemy_1169E0): the whole string pool table (func_0016B7E0,
func_0016B870, func_0016BAA0, func_0016BBA0, func_0016BC10), the pool and table deleting
destructors func_0014D0F0 / func_0016B6E0, the lock create/release func_0016B740, and
func_0014F6C0 (duplicate a heap block). New struct UnkStringPoolEntry; table words 4/8 are
`unsigned int _count` / `_step`. Details: docs/matching-log.md "## alch265".

Open targets, in order
1. The cands2 list for alchemy_1169E0, 1DDC30, 1911B0, 1C9820, 18D5C0, smallest first. Next
   unlooked-at in 1169E0: func_001370E0, func_00137150, func_001371C0, func_001373B0,
   func_0013EF60, func_0013F980, func_0014C990 (loop storing a value into 0x34 slots after
   vfunc84), func_001505C0, func_00150630, func_00152060, func_0015A980, func_0015E510;
   alchemy_1DDC30 __ct__7igGroupFv (check for a vtable write first).
2. func_00205670 and func_0022B160 (docs/matching-log.md "## alch255").
3. func_0016C120 (guarded, 29 words): whole function as an igBufferNode member, or the second
   merge call inlined. One try.
4. func_00165FC0: only an unsigned / 64-bit index left (row), low priority.

Skip: func_0013E110 (row), vtable-writing ctors/dtors (func_00185920/40, func_0018AC00,
func_0013F440 writes a table at +8: check), func_001B0420 (empty `if`), igVec `__as__`,
igObjectDirEntry vfunc58/vfunc64.

What worked (alch265): compare direction picks the register: `count >= probe` gives `sltu v0`,
`probe <= count` gives `sltu at`; `step * 2 <= count` gives `sltu at`, `>=` gives `sltu v1`.
Locals initialised before the lock `if` when the target stores them before the D_00470B28 load.
A value ternary for one shared store register. Earlier: `void*` parameter cast at each use; an
address-of local for an address register; declaration order sets stack slots; `(unsigned)(c - 'c')
> 4` range tests; `x == 0` on u16 locals; try.sh scores `Class::method(` blocks as that method.
Avoid: shell `for` loops; compound git commands; `&&`-chained commands with scripts.
Rows: hard-functions.md func_0016C120, func_00165FC0, func_0013E110.
