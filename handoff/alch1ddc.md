# alchemy_1DDC30 hand-off (after alch399)
Scripts: `build/alch399/` (R set in apply.py, guard.py, mkblk.py, docs*.py, row1920.py).
`compact.py ASM` folds inline igRef releases to one `RELEASE` line and tags `%hi` loads; it does
not drop `nop`s, so a `grep -v "^    nop"` view can hide a delay-slot argument (see below).
chkdiff.py CHK prints the differing lines of `build/try/alchemy_1DDC30.chk` (ours LEFT).
Run try.sh, cp, py and git as separate plain commands; write scripts with the Write tool.

alch399 (three exact, 4764 bytes, all bare; one guarded)
- `func_0021B890` (2200, igIniShaderFactory registry loader): three `igRef<T> x(NULL);` locals
  declared in frame order (first declared = highest slot), `return NULL;` / `return registry;`,
  `x.instantiate(func_00160E30(factory))`. Check the pool argument in the full asm: a
  `move a0, s1` in a branch delay slot was the only diff of the first build.
- `func_00214EE0` (2268, interface loader): igStringRef locals before the first registry call,
  igRef locals after it; every `func_00166360` result through a `bool` local (in a condition the
  target's `andi 0xFF` is missing).
- `func_002157C0` (296): `return igStringRef();` on failure, `return fileName;`.
- `func_00211920` (540 instr.): guarded at 275 diff with a row (colouring of the igRef array's
  element-pointer temporaries against the parameter and counter).

Open targets, in order
1. `func_0021F4D0`, `func_0021D7D0`, `func_001FCE90`, igSorter `vfunc54`; then the rest of
   `cands_range.py alchemy/alchemy_1DDC30 1DDC30 23DC20 500 900`.
2. `func_002239D0` (300).
3. Other igIniShaderFactory helpers near 0x2158F0..0x21CA90 (the class is well typed now:
   `_fileCachingMode`, `_fileCache`, the registry calls `func_00165E70`/`func_00166360`).
4. igRef builder families: `build/alch399/fam.py`.

Skip: the brief's Skip list; every function with a hard-functions row.
Rows to read: func_00211920 (alch399); func_00202F60; func_00209FF0.
