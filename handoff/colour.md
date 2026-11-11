# Hand-off: colour (after colour2)

Open targets, in order (alchemy_1169E0 unless noted; all guarded NON_MATCHING or INCLUDE_ASM):
1. func_00189B90: 4 diffs (was 20). Only the else-branch name append (`appendText`) still has
   string s0 / length s3 (target s3 / s0). Written out there (`text = name._string; length = ...;`)
   gives 7, length read before text 7. Next: one dump of that site (build/colour2/mkovg.py with
   build/colour2/b9b_F.txt, then tools/mwdump.py ... --src-override) and read its webs.
2. func_00188020: 4 diffs. Cause found (dump): `length` is split into one web per append; the
   first web in code order keeps the variable's number (r35, below the string temps), the later
   ones get numbers above the temps, which is the target's pairing. The separator append is the
   first web. Need a C shape giving `length` an earlier use (func_00189B90 has one naturally:
   the device-prefix length). Tried at the first site: inner `sepLength` (8), read before the if
   (141), `char c` test, nested ifs (4).
3. func_0013DE50 (bare INCLUDE_ASM; draft build/colour2/de50_a.txt): 36 diffs, mostly a
   sign-extension (`dsll32/dsra32`) on the `*p == ';'` compare inside the for loop, plus the
   expected raw/length swap (length is a single-web named local, numbered below the raw temp).
4. func_0013DD90 (not started this lane), func_001689F0 (23), func_00167610 (153): the igRef
   return copy, untried by colour2 (additive igRef member returning `_ptr` from a release).
5. igSkeleton vfunc54 (alchemy_1DDC30, 13): not started.

What worked: one function-level `length` reused for an earlier int (prefix length) so every
append site is a split web; `text` reused for a name the target loads once.
What to avoid: writing every append out when the text is a field read (two loads; 155 diffs).

Rows: docs/hard-functions.md func_00188020, func_00189B90 (colour2 notes);
docs/matching-notes.md 3.0b52 "A reused local is split into webs".
Scripts (build/colour2/): gen88.py (188020 variants), gen9b.py, mkF.py, mkG.py (189B90),
mkovg.py (R set), rowadd.py.
