# alch239 chain hand-off (after alch250; Alchemy volume, smallest unwritten first)

List: `py -3 build/<lane>/cands2.py 40` from the worktree root (copy it from
`F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch246/cands2.py`).

Done by alch250 (exact, unguarded): func_001653E0, func_0016C620, func_0018BE10
(bodies in that lane's `build/alch250/keep.txt`).

What worked
- An early `if (!data) return 0;` gives the target's `bnez` over a `b end` (an if around the loop
  gives `beqz` to the end); an inverted test-and-return (`if (*s != c) return 0;`) fixes an
  inverted tail branch.
- Counted loops reading `*p` with `p++` beside the index (the strength-reduced shape).
- Block files: write them with the Write tool; heredocs and `$(...)` in Bash are refused by the
  worktree guard.

Open targets, in order
1. func_00167980 (row, 5 diff): try an inline igStringObj accessor for the `_buffer`/default
   choice, or the section test inverted.
2. func_0018AE60 (row, 1 diff `dsra32` vs `dsrl32`): find how the thread argument is typed in
   the SDK call that starts it; a 64-bit unsigned local from `(unsigned int)arg`.
3. Then the 24-instruction rows from cands2 (func_00134EF0: a registry query `func_00167CB0`
   behind gp flags; func_00135F90 and func_00138980 need their classes found first).
4. func_0015BF40, func_0013AE30, func_001523A0 (existing rows), one try each.
Avoid: func_00185920, func_00185940, func_0018AC00, func_0013DC10, func_0013F440 (vtable-writing
constructors/destructors), `__as__7igVec*`, igObjectDirEntry vfunc58/64, template members,
igStringRef/igRef out-of-line destructors, func_001869F0 (slot 0x7C of two metadata-less
vtables D_0045E430/D_0045E850), func_0016C0D0 (allocator class with the 0x18 field unknown).
Rows: func_00167980, func_0018AE60, func_0015BF40, func_0013AE30 (docs/hard-functions.md, Open).
