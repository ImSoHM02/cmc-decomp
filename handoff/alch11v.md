# alch11v hand-off (volume chain on alchemy_1169E0)
Last lane: alch238 (from `465b9189`). See matching-log "## alch238".
## Done this lane
- Exact and unguarded (GATES 4/4, 0 worse, 8050 -> 8054): igEventTracker 0x74, igLocationTable 0x64, igMemoryDictionary 0x70 and 0x78
  (rows moved to `docs/hard-functions-done.md`).
- What the dump showed (`tools/mwdump.py` + `tools/mwdump_read.py DUMP --function N`):
  - Plain locals are numbered in declaration order; the colourer takes the highest number
    first, so the last-declared long-lived local gets s0 (or a0 among caller-saved).
  - An `igResult` local and list-pointer locals copied from a field are renumbered late (in
    def order), after the plain locals. To get a pointer coloured before them, drop the local
    and let the compiler's hoisted/CSE temporary carry it (0x64 table, 0x70 list).
  - `igDataList::getData() const` (new, igDataList.h): a read through it is not merged with
    a direct `_data` read, so the target's second `_data` load (the wrap) survives.
- `mwdump.py` matches by the short name (`vfunc74`), so it dumps every vfunc74 in the unit;
  pick the function number by its position in the "registers against the object" list.
## Open targets (in order)
- game72's `func_002AFEB0` (game_2AFC10): member-wise `igQuaternionf::operator=` with
  `q = func_002B07B0(...)`, and a member-wise copy constructor (22 diffs): both worse than
  the guarded 10 (ours loads all four floats from sp+192 first; the target copies through
  `addiu v0,sp,192` one float at a time in f0). Header reverted. Next: find how the game
  compiler keeps the call-result pointer (a `const igQuaternionf&` bound to the call?).
- Other guarded alchemy_1169E0 functions in `docs/hard-functions.md` (grep the unit).
## Avoid
- `python -`, compound shell commands with `;`/`for`/heredoc, `sed -i '...a\'`: the worktree
  guard refuses them. Write script files.
- `tools/lane/try.sh` on game units: the guarded region may start with the unit-local types,
  so the block must carry them (game_2AFC10 lines 167-189).
## Tools (build/alch238/)
- `ovr.py SRC OUT FUNCSIG [BLOCK]` enables one guarded body for `mwdump.py --src-override`.
- `mk.py BODY OUT NAME OLD NEW ...` makes a try block from a body file with replacements.
- `splice.py SRC A B BODY` replaces source lines A..B.
- CPU: owner asked for `ninja -j1`, one build at a time, gates once at the end.
## Rows to read
- `docs/hard-functions.md`: `func_002AFEB0` (game_2AFC10).
