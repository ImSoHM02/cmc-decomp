# refcopy1 hand-off (2026-11-09)

Read: `docs/matching-log.md` "## refcopy1"; matching-notes section 5, the `igRef<T>` copies line.

## Where the 144 open igRef copies stand
- 66 follow their first `jal` caller (an asm `instantiateVtable`) and 21 more follow a caller and its
  out-of-line class constructor and destructor copies further back. They link the way ivt1/ivt2
  linked theirs: the caller in C, then each copy named in `config/symbol_addrs.txt` and its
  `INCLUDE_ASM` removed. Blocked by the twins1 rows for those `instantiateVtable` bodies.
- 23 (10 groups) sit after a C function that does not need them, mostly at the end of a class's
  functions (`arkRegisterFields`, `getClassMeta`) or at a unit's end; our build emits nothing there.
- The rest have callers only in other units (13) or none (17): same two cases.
- The 66 constructor copies: our build never emits `igRef<T>::igRef()` out of line (it inlines
  the 12 bytes), so none links until a C `instantiateVtable` calls member constructors out of line
  as the original does (the twins1 inliner rows).

## Recommended next step
1. In any lane that writes an `instantiateVtable` body in C: run
   `python build/refcopy1/map.py`, `score.py build/refcopy1/map.tsv build/refcopy1/report.json`
   and `cand.py build/refcopy1/map_open.tsv` (from the worktree root, after a build), and for each
   group where "ours" lists at least as many copies as "original", name the original's copies with
   names from "ours" (any of them: the bytes are the same) and drop their `INCLUDE_ASM` lines.
   Keep the names in emission order: our extra copies before or between them would land in place
   unless their names have no unit file (then they go `.dead`).
2. A research lane on the end-of-file groups: list each group's T against the classes of the
   functions before it, to find which original file (and which inline or dropped function)
   emitted them. Until then they stay `INCLUDE_ASM`.

## Done here
`0x1F6A40` named `__dt__20igRef<11igAnimation>Fv` (provisional T; bytes are T-independent), linked
from C after igAnimationState's `instantiateVtable`. Gates 1 better, 0 worse, byte-identical.

## Scripts
`build/refcopy1/map.py`, `score.py`, `users.py`, `cand.py` (gitignored build dir: copy them to
`build/tools-shared/worker_tools/refcopy1/` at the merge).
