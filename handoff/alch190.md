# alch190 hand-off (chain alch11v)

Read `docs/matching-log.md` "## alch190". Unit `src/alchemy/alchemy_1169E0.c`, prototyped `func_` list from
`build/tools-shared/worker_tools/triage1/proto.py TSV alchemy_1169E0` (run from the worktree root).

Done: 14 exact and linked (list in the log). Three prototype fixes (`func_00160BE0`, `func_0013FBE0`,
`func_00160A90`). Blocks in `build/alch190/b1`-`b5.txt` (copy them; worktree-local).

Open, in order (all one attempt so far):
1. `func_0015ECA0` (5 diffs, b4.txt): only the `count`/`i` registers swap; declare `i` before `count`.
2. `func_0013AA20` (20 diffs, b4/b5): memmove argument order; try a pointer local for `&data[index]`.
3. `func_0013A480` (22 diffs, b5): capacity clamp to 4 is a ternary-shaped branch; try
   `capacity = capacity < 5 ? 4 : capacity` (or `> 4 ? capacity : 4`).
4. `func_0015C570(field, igStringRef name)`: `field->_fieldName = name;` needs a counted
   `igStringRef::operator=(const igStringRef&)` in `include/alchemy/igObject.h` (addRef new via
   `other._string`, release old like the destructor, then store a re-read `other._string`). Check
   the gates: any exact code using the implicit assignment would change.
5. Next by size from proto.py: `func_0016C770` (triage1 row), `func_0013FB80`-style globals,
   `func_00136FE0`, `func_001469A0`, `func_00163120`, `func_0016A360`, `func_0014F4F0`, `func_0015DB70`.

Blocked or needing types: `func_00160B00` (returns 1/0; `igMemoryDirEntry::vfunc98` returns it as
`igObject*`, fix that slot first); `func_00164010` (varargs, no `stdarg.h`); `func_001593A0` (void
prototype, returns a pool from `D_00470ACC[]`/`D_00470AC8`); `func_00164260` (`D_00470B10` type);
`func_0016BEE0`, `func_0015E2E0` (callee prototypes); `func_00159600` (needs `func_001595F0` retyped).
Skip `func_00160E30` and the igRef copies.

Levers that worked: take-over return with `igTakeOver` (not `igTakeReference()`: that adds a zero
byte); `igObjectRef::release(p)` for a release without a null test; a global declared `igRef<T>` so
`.instantiate(pool)` and `= NULL` give the release-then-store shapes; parameter types from `andi`s.

No half-done work in the tree. Harness: heredocs into files sometimes refused; use the Write tool.
