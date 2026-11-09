# alch239 chain hand-off (after alch242; Alchemy volume, smallest unwritten first)

List: `py -3 build/<lane>/cands2.py 40` from the worktree root (copy it from
`F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch240/cands2.py`). alch242 worked
alchemy_1169E0 and alchemy_1027D0 (alch243 took the other Alchemy units in parallel).

Done by alch242
- Rename batch (one symbol_addrs edit, re-split, byte-identical): igOsServices vfunc30/68/80/84
  members, `getMeta__16igNamedPoolTableFv`, context slot 0x64 takes `igDriverDatabase*`
  (igContext and igPsx2VisualContext).
- Exact, unguarded: func_001342A0/2E0/310 (igAliasMemoryPool `_allocationLock` lock/unlock, twins
  of func_0017C3A0/3E0/410), func_00159600/680 (`func_001595F0()` returns `igNamedPoolTable*`;
  slot 0x54 now `igMemoryPool* vfunc54(int index)`).

What worked
- Grep the callers: a helper called with `this` from a class's methods is a free function on that
  class (`extern "C" ... (igAliasMemoryPool* pool)`); look for twins in other pools first.
- A virtual result in a0 = sp+0x1C with `this` in a1 is an `igResult` return (discarded).
- Find the owner from the caller's other calls or the vtable data (asm/data/alchemy/*_vtables.data.s).

Open targets, in order (alchemy_1169E0)
1. func_00137770(table): `table->vfunc58(0)`, slot 0x58 returning igResult (a0 = sp+0x1C, this in a1);
   igEventTracker::vfunc5C passes its `_callStacks` (0x44, igCallStackTable): declare slot 0x58 there.
2. func_001680E0 (sets D_003F0400 = func_00167D90, D_003F03F8 = 5, byte D_0046E844 = 0).
3. func_0015C740: row in docs/hard-functions.md. Closest form `int mask = vfunc64() - 1;
   offset += mask; return offset & ~mask;` (mask in v0 right, sum in s0 wrong). Next: a dump.
4. The list (16-20 instructions): func_001372D0, func_0013B940, igMemoryPool/igObjectDirEntry
   vfuncs, func_00135010, func_00137230/280; then alchemy_1027D0.
Avoid: func_00185920 and func_0018AC00 (constructors writing vtables), `__as__7igVec*` copies,
igObjectDirEntry vfunc58/64, template members.
Rows: docs/hard-functions.md func_0015C740.
