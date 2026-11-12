# link2 hand-off

Lane: link template and inline copies (bare `INCLUDE_ASM` that objdiff scores 100%) from C,
units alchemy_1169E0 and alchemy_1DDC30. Bare count 155 -> 152.

Done:
- 1169E0: `__dt__14igRefMetaFieldFv` (0x11AB90), `__dt__20igRef<11igMetaField>Fv` (0x1212F0).
- 1DDC30: `__dt__28igRef<19igDataPumpInterface>Fv` (0x215E20).

What works:
- Before any full build, compile the unit's object with and without the lines and compare each
  copy's predecessor (`build/link2/pred.py OLD NEW LIST` on two `textorder.py` listings). A copy
  whose predecessor differs never lands, and a wrong one shifts every later function, so the
  `where.py` output after a failed batch says nothing about the copies after it.
- Scripts (gitignored, in build/link2/): link1's `unlink.py`, `where.py`, `textorder.py`, plus
  `pred.py`, `loglines.py` (one log line per copy left, from a causes file) and `final.sh`
  (fresh build, objdiff report, guarded list; no checkers).

Blocked (every copy left in both units, listed one per line in docs/matching-log.md "## link2"):
1. Inline copies at original file ends (1169E0 5, 1DDC30 13): the units span several original
   files; they need a split at those boundaries (orchestrator decision, like 1027D0).
2. Both tails: NonRefCounted vfunc58, all igTDataList vfunc54, all igTObjectList vfunc58, all
   igTDataList vfunc44 reversed. Same as 1C9820: needs igDataList.h split into two templates
   (header lane). Asm igRef destructor bodies follow each tail (1169E0 func_0018D540,
   1DDC30 func_00238590-func_00238710) and must come out after the members too.
3. 1169E0 `vfunc44__26igTDataList<11igStringRef>Fv` (0x18C8E0) sits mid-unit at a file end.

Next: other units in count2's list with the same method; run pred.py first.
Read: docs/matching-log.md "## link2", "## link1"; hard-functions row
"alchemy/alchemy_1C9820 | template and inline copies".
