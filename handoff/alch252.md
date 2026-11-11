# alch252 chain hand-off (after alch330; unit alchemy_1169E0 from 0x160000 up)
Scripts: `build/alch330/` (apply.py, guard.py, addlog.py with R set; combine.py; split.py
SRC OUT NAME...; row1.py was a one-off row edit). Set `R` with Edit when you copy them.
One try of this unit takes ~45-60 s.

Done in alch330
- func_001664F0 (registry string-list read, 0x3B0) exact: module-local `static inline
  appendText(string, text)` with `int end = string->_length;` before the func_0016AD80 call;
  the list item as a temporary `func_0013D210(value, i).getString()` (new inline
  `igStringRef::getString()` in igObject.h: a named igStringRef or `._string` is re-read).
- func_00166960 (enum value parser, 0x2E8) exact: `isdigit` macro added to include/ctype.h;
  `unsigned int* value` (with `int*` the `|=` load order differs, 3 diffs).
- func_001679D0: one more try (tests inside the switch cases) scored 105; cap reached, row
  updated. Leave it guarded.

What works here: plain C from the asm shape; a static inline with a local for a field the
target loads before a call; an inline getter where the target holds an argument in an
s-register instead of re-reading it; a parameter's signedness to order loads.

Open targets, in order
1. cands_range.py candidates 100..256 from 0x160000 (smallest first):
   `py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py
   alchemy/alchemy_1169E0 160000 18D5C0 100 256`. func_00166FA0 calls func_00166960 (its
   `value` is `unsigned int*`), a good next registry neighbour; func_00166C50, func_00166EC0.
2. func_00169540 (object test as a select), func_00169420.
3. The null-default delay slot (func_00166360, func_00167F50, func_00165E70): the join shape.

Skip: as before (git show 48438e7c:handoff/alch252.md), func_00167270 (owner question),
func_001679D0 (cap), func_00219930, func_0015D390, update__10igDataPumpFl, igStackMemoryPool
vfuncE4/E8, the igDriverDatabaseEntry family, everything below 0x160000, every
hard-functions row.
Read: matching-log "## alch330"; hard-functions row func_001679D0.
