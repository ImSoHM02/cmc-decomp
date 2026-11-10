# alch252 chain hand-off (after alch266)

List: `py -3 build/<lane>/cands2.py 40` from the worktree root (copy cands2.py and metamap.py from
`F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch258/`, absolute path).

alch266 (exact and unguarded, all in alchemy_1169E0): func_001370E0 / func_00137150 /
func_001371C0 (ark core format strings 0x8C/0x10C/0x18C), func_001373B0 / func_0013F980 /
func_0014C990 (bool/enum/int array meta-field default fills), func_0013EF60 (driver database
section to mode), func_001505C0 / func_00150630 (OS services alloc/free), func_0015A980
(igMemoryPoolArray constructor, new `_capacity`), func_0015E510 (non-runtime field count).
Details: docs/matching-log.md "## alch266".

Open targets, in order
1. func_00152060 = igMemoryFile::vfunc90 (seek): body is exact (matching-log "## alch266");
   waits for the rename in docs/proposed-names.md, then write it as the member.
2. alchemy_1DDC30 `__ct__7igGroupFv` (check for a vtable write first; skip if it writes one).
3. The cands2 list for alchemy_1169E0, 1DDC30, 1911B0, 1C9820, 18D5C0, smallest first.
4. func_00205670 and func_0022B160 (docs/matching-log.md "## alch255").
5. func_0016C120 (guarded, 29 words): whole function as an igBufferNode member, or the second
   merge call inlined. One try.
6. func_00165FC0: only an unsigned / 64-bit index left (row), low priority.

Skip: func_0013E110 (row), vtable-writing ctors/dtors (func_00185920/40, func_0018AC00,
func_0013F440 writes a table at +8: check), func_001B0420 (empty `if`), igVec `__as__`,
igObjectDirEntry vfunc58/vfunc64.

What worked (alch266): switch compare chains are emitted in case order reversed by block; a
case sharing the default block (`case 9: default: return 0;`) gives the unfilled `b; nop`
default with the `v0 = 0` block at the end. Find a slot's class from the vtables data file
(`grep -n func_X asm/data/alchemy/*_vtables.data.s`) and arkRegisterFields callers.
Earlier: compare direction picks the register (`count >= probe` sltu v0, `probe <= count` sltu
at); locals initialised before the lock `if`; a value ternary for one shared store register;
`void*` parameter cast at each use; declaration order sets stack slots; `x == 0` on u16 locals;
try.sh scores `Class::method(` blocks as that method.
Avoid: shell `for` loops; compound git commands; `&&`-chained commands with scripts; one-line
python heredocs (write a script file).
Rows: hard-functions.md func_0016C120, func_00165FC0, func_0013E110.
