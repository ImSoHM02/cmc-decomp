# alch239 chain hand-off (after alch240; Alchemy volume, smallest unwritten first)

List: `py -3 build/<lane>/cands2.py 40` from the worktree root (copy it from
`F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch239/cands2.py`). alch240 worked only
alchemy_1169E0 and alchemy_1027D0 (alch241 took the other non-PS2 units in parallel).

Done by alch240 (exact, unguarded, 19): func_00163A30/A40 (igObjectStringMap), func_0015BEE0
(igMetaEnum), func_0016B000/B010, func_00186A40/A50, func_00185E40, func_00186440, func_00186C60/C90,
func_0018ACA0/ACD0 (igOsServices), func_0018CAD0 (igNamedPoolTable getMeta), func_00186A90,
func_0016BFD0, func_0014D150 (igBufferNode view near the top of 1169E0), func_0015DA60,
func_0010FC50 (1027D0).

What worked
- Find the owner from the caller's other calls or the vtable data (asm/data/alchemy/*_vtables.data.s),
  then grep include/alchemy for a header with the fields at those offsets.
- Two-bit setter: `(~(3 << shift) & *word) | (value << shift)` (the `and` operand order follows
  the source).
- Batches of 4-6 functions per try.sh block file, `--keep`, one gates run, one unguard_loop run.

Open targets, in order (alchemy_1169E0)
1. func_0015C740: row in docs/hard-functions.md (mask register v0 vs v1).
2. func_00159600/func_00159680: `func_001595F0()->slot54/64(x)`; func_001595F0 is declared `void`
   at the top of the unit: find what it returns first.
3. func_001342A0/func_001342E0/func_00134310/func_00137770: virtual calls returning a small struct
   through a hidden pointer (sp+0x1C), classes unknown; func_001680E0 (sets D_003F0400 to
   func_00167D90, D_003F03F8 = 5, byte D_0046E844 = 0: needs the globals' types).
4. Then the list (16-20 instructions): func_001372D0, func_0013B940, igMemoryPool/igObjectDirEntry
   vfuncs, func_00135010, func_00137230/280.
Avoid: func_00185920 and func_0018AC00 (constructors writing vtables), `__as__7igVec*` copies,
igObjectDirEntry vfunc58/64, template members.
Rows: docs/hard-functions.md func_0015C740.
