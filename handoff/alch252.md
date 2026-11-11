# alch252 chain hand-off (after alch320; unit alchemy_1169E0 only)
Scripts: `build/alch320/` (apply.py, guard.py, rowcheck.py, combine.py, addlog.py, gen3.py, mk.py;
R set there; copy them and set `R` with Edit). One try of this unit takes ~60 s; put several
functions in one blocks file.

Done in alch320
- igSymbolTable::vfunc78 exact: the record's `size` field typed `int` (vfunc74 takes unsigned):
  the conversion makes MWCC evaluate that argument before the index.
- func_0013FC50 (igEventTracker lock on/off) and func_0014B4C0 (igIGBFile reset) exact, first try.
- igNamedPoolTable per-tracker loops, 8 functions exact (func_001585E0, func_00158F90 and the
  twins 0x1588D0..0x158E70; matching-log "## alch320"). func_00158190 (276 instructions) and
  func_00157810 use the same dedupe loop: copy that loop's C89 declarations.

What worked
- C89 `int j; int seen; igEventTracker* tracker;` (in that order) gave the target's s0/s1/s2;
  `seen` is an int (`li 1`), not a bool (`daddiu`).
- Filter tests as bool-returning inlines in igEventTracker (`isEventTypeOn`, `isMarkerTypeOn`).

Open question (unchanged): the null-default delay slot (func_00166360, func_00167F50,
igPsx2Folder vfunc58/5C). A `static inline const char* stringOf(igStringObj*)` getter and a
`setString(igStringRef*, const char*)` setter change nothing. Untried: the empty-string global
declared with another type (a conversion in the fall-through), a `char*` local.

Open targets, in order
1. The igDriverDatabaseEntry family (base dtor 0x13DC10, Settings/Section ctors and dtors,
   func_0013F440/func_0013F490): needs the vtable symbols named first (rename batch) and the
   vtable emission question settled (a defined virtual dtor writes the vtable).
2. rowcheck candidates of 100..256 instructions, smallest first (`rowcheck.py cands.txt 100 256`;
   cands.txt is stale: check INCLUDE_ASM is still there).
3. func_00169540, func_00169420.
Skip: as before (git show 48438e7c:handoff/alch252.md), func_001661C0 (section retype), func_00219930,
func_0015D390, update__10igDataPumpFl, func_0013E300/func_0013E5B0, igStackMemoryPool vfuncE4/E8,
and every function with a hard-functions row.
Read: matching-log "## alch320"; hard-functions rows func_00166360, func_00167F50.
