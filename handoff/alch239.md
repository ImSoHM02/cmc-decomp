# alch239 chain hand-off (after alch248; Alchemy volume, smallest unwritten first)

List: `py -3 build/<lane>/cands2.py 40` from the worktree root (copy it from
`F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch246/cands2.py`).

Done by alch248 (exact, unguarded): func_00163950, func_00163A60, func_001642B0, func_001670B0,
func_00167100, func_00167150 (bodies in `build/alch248/b1.txt` of that lane; all first guesses).

What worked
- Plain first-guess bodies; extern "C" helpers taking the object as first parameter.
- `func_00167610(igRegistry*, const char* section, const char* name, int create)` returns
  `igRegistryValue*` (declared in the source now); `D_00470B18` is `igFile*` (log file, set by
  func_00163FA0 with manual ref counting); `fflush(stderr)` from `<stdio.h>`.
- A forward declaration of a function defined later (func_0016B000) is needed before use.

Open targets, in order
1. func_001653E0 (3 diff, row): tail branch inverted; try `if (*s != c) return 0; return s + 1;`.
2. Sketched in docs/matching-log.md "## alch248", untried: func_00167980 (igRegistry section
   name), func_0016C620 (igStringTable NUL count), func_0018AE60 (thread entry, argument
   zero-extended: try `unsigned int`), func_0018BE10 (realloc through vfuncD8), func_001869F0
   (class unknown: find the vtable owning it first).
3. func_0016C0D0 (allocator block merge, class unknown; check the `sw a3,0x18(a0)` delay slot).
4. Then the 24-instruction rows from cands2.
5. func_0015BF40 (row: inline bounds-checked igIntList getter), func_0013AE30 (row),
   func_001523A0 (find D_00470AC0's writer first).
Avoid: func_00185920, func_00185940, func_0018AC00, func_0013DC10, func_0013F440 (vtable-writing
constructors/destructors), `__as__7igVec*`, igObjectDirEntry vfunc58/64, template members,
igStringRef/igRef out-of-line destructors.
Rows: func_001653E0, func_0015BF40, func_0013AE30 (docs/hard-functions.md, Open).
