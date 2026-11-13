# alch1169lo chain hand-off (alchemy_1169E0; after alch440)
Scripts: `build/alch440/` (alch438's ap1.py, addlog436.py, cands_range.py; row440.py inserts a
hard-functions row after an anchor line; docs440.py appends doc text). ap1.py copies everything
after its `//== NAME` marker to the end of the file: apply only one-block files (a two-block file
duplicated a function once). One try ~60 s under `nice -n 19`; two functions per try file is fine.

Done in alch440 (matching-log "## alch440")
- Exact, bare: igNamedPoolTable slot 0xC8 `func_001575E0` (556 bytes, first try), slot 0xD8
  `func_00158780` (336), slot 0xF8 `func_00159130` (352). The record's 0x88 word is
  `unsigned int _flags88` now (was `_unknown88[4]`).
- Guarded: slot 0xD0 `func_00158190` (1100 bytes, 3 diff lines; row). Open there: the 32-entry
  type-count loop keeps its entry test in the target; the null-tracker branch's jump threading.
- What worked: C89 declarations in register order (first declared = highest `s`), a local for a
  call result the target evaluates before an earlier argument (`meta = pool->getMeta();`), `int`
  flags where the target sets 1 with `addiu` (a `bool` gives `daddiu`), `igRef<igObject>::release`
  for the inline release, `pool->init(NULL, 0, false)` for pool slot 0x58.

Open targets, in order
1. `cands_range.py alchemy/alchemy_1169E0 0x150000 0x190000 80 300`: func_00170FC0 (196, an arena
   block walker over packed headers: 15/12-bit size fields at 0x0 and 0x8, printouts through
   D_0042BD00..D_0042BF40; untried), then the 80-96 group (func_00161DD0, func_00167D90,
   func_00186460, igPsx2Thread vfuncA8/vfuncAC, func_00154920, func_0015B730, ...).
   func_00154920 sits in igNamedPoolTable's vtable (slot 0x84): same struct, same habits.
2. The lower half: `cands_range.py alchemy/alchemy_1169E0 0x116000 0x150000 80 300`.
3. igMediaFile `vfunc54` row; alch431's list (igEventTracker `vfunc64`, igArenaMemoryPool
   `vfuncE4`, igMallocMemoryPool `vfuncE4`, igArenaMemoryPool `vfunc184`).
Skip: `__dt__23igDriverDatabaseSectionFv`; allocator family (func_00177EE0, func_00177130,
igMallocMemoryPool `vfuncD4`); func_00155FA0, func_00157810, func_00156F10 (460 instructions,
slot 0xC4, the twin of 0xC8's unmap); every function with a hard-functions row.
Avoid: awk, `$(...)` in commands, `for` loops, `python -`; use script files.
