# sinit3 hand-off (alchemy_1169E0 static initialiser)

Read: matching-log "## sinit3" (and "## sinit2", "## order2" for the mechanism).

Open targets, in order
1. Apply `build/sinit3/sinit3_apply.patch` (gitignored, in the sinit3 worktree) once the
   orchestrator accepts the header change: `igResult(int code)` in `include/alchemy/igObject.h`
   and `D_0042B270`/`D_0042B278` declared `const`. Then `configure.py --split`; the full build
   was byte-identical with it (85 bare, 8796 matched; start 85, 8795).
2. The 42 tail lines 0x18D160-0x18D510 stay `INCLUDE_ASM`: deleting them puts
   `igTDataList<igStringRef>::vfunc54` at 0x18D160 instead of 0x18D220 (69 bytes differ).

What worked
- The `__sinit` also initialises the igResult constants (0 and 1) between the two globals; the
  C `.init` matches only with `const igResult D_0042B270(0); const igResult D_0042B278(1);`
  defined right after `D_00470A80`.
- `D_00470CC8` as a class derived from igOsServices with declared (asm) constructor and
  destructor, named `__ct__16igPsx2OsServicesFv`/`__dt__16igPsx2OsServicesFv` (invented name).
  The `INCLUDE_ASM` lines must use those names (the splitter names the asm files by symbol).
- `__dt__20igRef<11igMediaList>Fv` = 0x18D540, its line deleted; with the tail asm kept, the
  C copy lands right after 0x18D510.

Avoid
- Non-const definitions of the igResult constants: they go to `.bss` and `place_data` fails.
- Keeping `func_0018AC00`/`func_0018AC40` stems after naming them: mwccgap can't find the files.

Next for the tail: scratch files on why a mid-unit `vfunc44` copy (emitted by a virtual
`this->vfunc44()` in `igStringRefList::vfunc34`) marks its inlined qualified `vfunc54` into the
front-of-tail block, when the original's didn't.

Scripts (gitignored, build/sinit3/): cut.py, cmpinit.py, rep.sh (report + guarded list),
appendlog.py.
