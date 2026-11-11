# alch252 chain hand-off (after alch326; unit alchemy_1169E0 from 0x160000 up)
Scripts: `build/alch326/` (apply.py, guard.py, addlog.py with R set; combine.py; split.py
SRC OUT NAME... copies chosen //== blocks; rt.py was the one-off bool retype; docs1.py).
Set `R` with Edit when you copy them. One try of this unit takes ~60 s.

Done in alch326
- func_001668A0 (registry bool read) exact: twin of func_00166100 with bool* / bool default.
  The `andi 0xFF` before func_00167150 went once func_00167150 and func_0016B050 take
  `bool value` (definitions + prototype retyped, full build OK).
- func_00165E70 (section lookup) guarded: create path nested, `return -1;` last is right; the
  rest is the null-default delay slot (`getString()` as an argument; target puts `move a0` in
  the jal slot and the fall-through `lui at` in the bnez slot). Row.
- func_001679D0 (#include line) guarded, 17 diffs: `switch (open) { case '<': case '"':
  break; default: return; }` gives the separate `li a0, 34` and '"'-first order; the if forms
  CSE the constant (102). Left: the target leaves the '<'/'>' test through `b` epilogue while
  the bad '"' close and the default fall to the end. Needs a switch ruling. Row.

Open targets, in order
1. func_001664F0, func_00166960 (registry neighbours; 166960 is a ctype-table number parser
   with sscanf "0x%x", big: draft from m2c `alchemy_161510/func_00166960.c`).
2. func_001679D0: try the include body inside the switch case, bad '"' close as `break`,
   '<' test as `return` (one try left this chain before the cap).
3. cands_range.py candidates 100..256 from 0x160000 (smallest first).
4. func_00169540, func_00169420.
5. The null-default delay slot (func_00166360, func_00167F50, func_00165E70): the join shape.

Skip: as before (git show 48438e7c:handoff/alch252.md), func_00167270 (owner question),
func_00219930, func_0015D390, update__10igDataPumpFl, igStackMemoryPool vfuncE4/E8, the
igDriverDatabaseEntry family, everything below 0x160000 (alch327's), every hard-functions row.
Read: matching-log "## alch326"; hard-functions rows func_00165E70, func_001679D0,
func_00166360.
