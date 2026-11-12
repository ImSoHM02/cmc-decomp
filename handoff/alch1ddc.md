# alchemy_1DDC30 hand-off (after alch383)
Scripts: `build/alch383/` (from alch381; set `R` in each, apply.py/guard.py/log1.py already set
in alch383's copy): apply.py, guard.py, unguard.py, regard.py UNIT BLOCKS; mkb.py, nest.py;
log1.py PATH TEXT; seq.py ASM; docs2.py TEXT (inserts a text file at the end of a log section;
edit its section name). try.sh writes its side-by-side diff to `build/try/alchemy_1DDC30.chk`.

alch383
- func_0020E070 (igCompiledGraph prior-state pass, 1064 bytes) exact and bare. Levers: one
  `int i;` for all three loops (s0), and `i = graph->_compiledList->_count;` read before the
  `kUsed` test (puts the list in $a0 and the mode in $a1, as the target). That read is asked
  for a ruling (it is overwritten by the last loop's `i = 0` on the kUsedAndRestored path); if
  refused, guard the body with a row (14 diff without it).
- func_0020FF70 is not its twin (same size only): a traversal callback with float tests.
- igTransformSequence1_5 vfuncDC takes (channel bit, mode): slot-signature gap, in
  docs/proposed-names.md (alch383). Not written.
- func_002127C0 (cube-map texel read): one try, 155 diff, draft in `build/alch383/c7c0a.txt`
  (shape in the alch383 log entry). Integer registers off by one;
  the 0.5 scale lives in three .data words D_003F6860/68/70 (extern float in the draft): wants a
  data-placement ruling first.

Open targets, in order
1. igTransformSequence1_5 vfunc54 (0x22D8E0, 268 instr: 64-bit time math, loop mode switch
   at 0x24, slot 0x84 calls, FP): not read beyond the first 90 lines.
2. cands_range 100..500 after it: igVertexArrayHelper vfunc9C, func_00209FF0, func_0021E480;
   igVertexArrayHelper vfunc6C/vfunc54/vfunc7C (196/208/220 instr) have no rows yet.
3. func_002127C0 after a ruling on its .data constants; vfuncDC after the rename batch.
4. vfunc90 row, func_002132F0 row (as alch378's hand-off).

Skip: as the alch383 brief's Skip list (colouring rows, FP rows, data placement, argument
types), func_002211F0 until igIndexArray 0x5C/0x64 get their argument lists, vfuncDC until
slot 0xDC is renamed.
Rows to read: igVertexArrayHelper vfunc90, func_002132F0, func_0020AD20.
