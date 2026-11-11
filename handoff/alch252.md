# alch252 chain hand-off (after alch323; unit alchemy_1169E0 only)
Scripts: `build/alch323/` (apply.py, addlog.py, rowcheck.py with R set; guard.py, combine.py,
cands2.py; retype.py). Set `R` with Edit when you copy them. One try of this unit takes ~60 s.

Done in alch323
- Registry section retyped `int` in the unit's declarations (func_00167610, func_00166100,
  func_00166360, func_001670B0, func_00167100, func_00167150); byte-identical.
- func_001661C0 exact (h1.txt without casts, func_00167100 declared before it).
- func_00167450 (registry file line reader) exact; final clamp `if (!(length < 0x1000))` is
  waiting for a ruling (the `> 0xFFF` spelling gives `slti at`, 4 diffs).

Null-default delay slot (func_00166360, func_00167F50, igPsx2Folder vfunc58/5C)
- `getString()` changes nothing in all three. fillprobe on func_00166360: no optimiser change;
  the filler's step 1 takes the join head (`lui r1`), ftcheck fails, nop. The original refused
  step 1 (flags or liveness of the join head). Read the hard-functions row for func_00166360.
- Don't retry statement forms of the null test; look at the join (the operator= inline).

Open targets, in order
1. func_00167270 (registry file parser, 120 instructions): sscanf (func_0029E670) loop over
   func_00167450 lines; `#` lines to func_001679D0, `[section]` to func_00165E70, `name = value`
   to func_00167100 unless present and not overwriting; then "showRegistryQueries" via
   func_001668A0. m2c draft in tools-shared m2c/alchemy/alchemy_161510. The count tests are
   `blez n; beq n,1; slti at,n,2 / bnez` then `sep == '='`: probably compiled-out error reports
   (`n == 1`, `n >= 2 && sep != '='`); try `n > 0 && n != 1 && (n < 2 || sep == '=')` first.
   The end re-reads igRegistry's byte 0x14 (show-queries flag) after storing it.
2. rowcheck candidates 100..256 (`build/alch323/rc.txt`, smallest first; recheck INCLUDE_ASM).
3. func_00169540, func_00169420.
Not the tracker family: func_00158190 is a pool report (qsort + vfunc78 with 15 stack args) and
func_00157810 a big pool setup from the registry; neither uses the dedupe loop.
Skip: as before (git show 48438e7c:handoff/alch252.md), func_00219930, func_0015D390,
update__10igDataPumpFl, func_0013E300/func_0013E5B0, igStackMemoryPool vfuncE4/E8, the
igDriverDatabaseEntry family, and every function with a hard-functions row.
Read: matching-log "## alch323"; hard-functions rows func_00166360, func_00167F50.
