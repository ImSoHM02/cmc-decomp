# Hand-off: colour (after colour4)

Done in colour4 (bare, full build OK): igArenaMemoryPool `vfunc164` (`== 0`), igMallocMemoryPool
`vfuncF4` (aligned size in its own statement), igVertexArray2Helper `vfuncE4`/`vfuncE8` (shared
function-level `float x, y, z;`). Rows moved to docs/hard-functions-done.md.

Open targets, in order:
1. `func_00188020` (alchemy_1169E0, guarded, 4 diff): only the separator append (first site of the
   function-level `length`) keeps the variable's low number. The NULL-prefix branch calls only
   func_0016ACE0, so no real earlier `length` use is visible. Not dumped again by colour4.
   Idea: check whether another existing local (one whose first web is earlier) can carry the
   separator length (variable reuse, as `bytes` in vfuncF4), not a use added only to move the web.
2. `func_00189B90` (alchemy_1169E0, guarded, 4 diff): colour2's row; the last else-branch site
   (string s0/length s3 against s3/s0). Dump it first (`build/colour2/mkovg.py`, `b9b_F.txt`).
3. igPsx2VisualContext `vfunc20` (alchemy_1911B0, guarded, 10 diff): first of twelve pushes keeps
   the variable's own number; needs a real earlier use of `stack` (none seen before 0xEC).

What worked
- Read the dump's colouring order first (`tools/mwdump_read.py DUMP --function N --class FPR`),
  then ask which values are numbered above the temps. Named block locals are always below the
  temps; later webs of a function-level local are above them.
- Pattern "same arm shape, different registers in some arms only": those arms reuse an earlier
  arm's function-level local (vfuncE4: case 1 arm is the first web, chain vec2/vec3 later webs).
- A sum whose operands come out in the wrong registers: code selection emits the deeper operand
  first whatever the source order; compute the other one in an earlier statement.

Avoid: inline helpers per list kind for vfuncE4 (37 diff); sharing x/y with the case 4 arm (12).

Scripts (build/colour4/): mvrow.py (row to done), putbare.py (guarded region to bare body),
ext.py (guarded body to #nm block), mke4s.py / mke8s.py (vfuncE4/E8 variants), mkf4.py.
Rows: docs/hard-functions.md func_00188020, func_00189B90, vfunc20__19igPsx2VisualContextFi;
docs/matching-notes.md 3.0b52, the colour4 bullets before "### Reading a dump".
