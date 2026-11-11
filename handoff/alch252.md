# alch252 chain hand-off (after alch296)
Scripts: `build/alch296/` (apply.py, guard.py, sh.py, cands2.py, slot.py, rowcheck.py, fbits.py,
vdiff.py, mk_apply.py, docs296.py; blocks c1-c7, v1-v3, v80b). Copy only the .py/.txt files; set
`R` in apply.py, guard.py, sh.py, rowcheck.py and docs296.py by hand, one file at a time.
Note: igTransformSequence1_5 vfunc80/84 live in `alchemy_1DDC30`, not 1169E0.

Done in alch296 (exact, bare, gates 4/4): igCompoundMetaField::vfuncC8 and vfuncD8,
func_0011F6F0 (igObjectList arkRegister), func_0013A0B0 (igContext extension meta by name).
Levers that worked:
- `char* element = (char*)data;` declared before the list local: data pointer in the lower s-reg.
- `int end;` declared before `int start = 0;`: start gets the lower of the two stack slots.
- Locals declared in reverse of the target's s0/s1/s2 order (`int i; bool searching; T* info =
  NULL;` gave info s0, searching s1, i s2); `if (searching == true)` for `andi 0xFF` + `bne` 1
  (listed for a ruling).

Open targets, in order
1. Untried candidates: igArenaMemoryPool vfunc140, igMediaFile vfunc74, func_0015D390,
   func_00170EE0; then `py -3 build/alch296/cands2.py 200` filtered through `rowcheck.py`.
2. func_00160E40 (igRef<igMetaField> by value around func_00160A90): target does +1/-1 on the
   stack slot, then copies it to the result (+1) and releases the slot (-1). An assignment from
   a take-over temporary gave 66 diff (70 vs 53). Same shape as func_0015D390: solve them as a pair.
3. func_0013B800 (46 diff, row): the typed `find`/`removeAt` CSE the list; target re-reads it.
4. igTransformSequence1_5 vfunc84 (5 diff, f2/f3 only; row 19 lists 6 spellings now tried) and
   vfunc80 (78; add `euler->w = 0.0f;`, block `v80b.txt`; then the s-register order: target has
   this s0, index s3, m s2).
5. func_00166020, func_00166EC0/FA0, func_0016C7D0, igStringTable::vfunc58 (rows; header batch).
Blocked by the rename batch (proposed-names alch296): igCallStackTracer vfunc60/vfunc64,
func_00136720 (needs igEventTracker vfuncA8 `igResult (const char*)`); func_00134CD0 (vtable
D_00462520's class).
Skip: rename20/alch288 lists (git show 3f7a81f4:handoff/alch252.md), func_0016AF50/B220,
func_0015FAE0, the vfunc164 pair, func_0013DD90/DE50, pool manager, quicksort.
try.sh: after a compile error in 1DDC30 a `build/try/alchemy_1DDC30.c.orig` stayed behind and the
source kept the block; compare it with `git show HEAD:` and restore before the next try.
Rows to read: hard-functions `func_0013B800`, `func_00166020`, row 19 (vfunc80/84).
