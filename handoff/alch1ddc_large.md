# alchemy_1DDC30 large functions (after alch470)

Band: `cands_range.py alchemy/alchemy_1DDC30 0 FFFFFFFF 80 700 --root WT`, smallest first.
Scripts: `build/alch470/` (cands_range.py, fam.py, put_bare.py NAME BODYFILE, docs_add2.py + rows.txt).
Run try.sh, py and git as separate plain commands; `try.sh ... -v` prints the side-by-side diff
(always written to build/try/alchemy_1DDC30.chk). Guard with `try.py put UNIT BLOCKS --guard` (venv python).

Done: alch466 three exact (1892 bytes). alch468 `func_00201FF0` guarded (25 diff). alch470
igAnimationCombiner `vfunc58` guarded (300 diff), no new exact function.

What alch470 learned (igAnimationCombiner vfunc58)
- Control flow and every call match from the first try; the diff is registers, spills and frame
  (0xE0 against 0x110). Declaration order (C89 or block-scoped) in the blend path changes nothing.
- The target keeps a `reflect` local for the quaternion negation (one `_reflect` load).
- The target spills `&m[3][0..2]` before the blend loop and loads the source translation first:
  looks like an inline taking the matrix component by `float&`. No such helper exists; needs a ruling.
- Its first-list search tests a bool (`sltu`/`xori`); `while (count == 0)` and a flag give `beqz`.

Open targets, in order
1. `func_00201FF0` (25 diff) and igAnimationCombiner `vfunc58` (300 diff): read their rows.
2. `func_0022D270`, `func_00202500` (alch466 rows/notes, drafts in worker_tools/alch466 e1.txt, b1.txt).
3. `func_00205030` (400, char* object family; not started), `func_002281E0` (igSorter package draw,
   inlined binary search + setCount), `func_00218DD0` (ini shader factory, ~15 untyped callees).
4. Type first: `func_002234B0`, `func_00224CF0` (shared attribute globals D_00473DF0..D_00473E98: find
   their classes in the static initialiser), `func_00203400`, `func_00223E80`, `func_002253A0`.
Skip: the brief's skip list; every function with a hard-functions row.
