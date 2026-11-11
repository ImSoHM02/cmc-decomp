# Hand-off: colour (after colour1)

Open targets, in order (all alchemy_1169E0, all guarded NON_MATCHING):
1. func_00188020: 4 diffs. Source now writes the appends out with one function-level
   `int length;` (`length = string->_length; func_0016AD80(string, x, length, strlen(x));`).
   Only the first append (inside `if (name[0] != '\\' && name[0] != '/')`) still has string s1 /
   length s3 (target s3 / s1). Try that site's shape alone: `length` in another scope, the
   test written differently, the if body's order. (`int length;` before the igRef: also 4.)
2. Carry the function-level `length` to func_00189B90 (20), func_0013DD90, func_0013DE50 once
   the orchestrator rules on it (it replaces alch330's appendText inline at those sites).
3. func_001689F0 (23) and func_00167610 (153): igRef release at a return; target copies to a0.

What does not move (A): the inline in any form (parameter order, length as a parameter,
igRef& parameter, local order, renamed locals); the dump numbers the inline's length below
the string temp (v40 vs v48) whatever the form. Sharing the loop `end` with the length: 9.
What does not move (B): `return file._ptr;`, a named result, the igRef in an inner block with
`directory = file;`. Dump: r35 (return) = r63 (_ptr load) = r44 (release param), all s0.

Rows: docs/hard-functions.md func_00188020, func_00167610, func_001689F0 (colour1 notes);
docs/matching-notes.md 3.0b52 "Inlined append and the igRef return copy".
Scripts: build/colour1/genA.py (append variants), genB.py (return variants), mkovg.py
(guarded-block override for mwdump), scanb.py (release-shape scan). Dumps were in build/colour1/.
