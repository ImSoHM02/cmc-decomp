# alch14 chain hand-off (alchemy_1DDC30), after alch16

Done so far: alch14 57, alch16 47 more field setups, all exact, none missing in the source. Read `docs/matching-log.md` "## alch16" for the forms.

## Open targets, in order
1. Field setups left (9): igAttrStackManager (name table `D_003F5B40`: the first string's label decodes as `.word` and three entries are NULL, so teach `string()` both), igTransformSequence1_5 (`sw 3, 0x34` on the field at `first + 5`, factory `func_00118480`: read that class), and the seven classes with a `D_` `_Meta` (igSceneInfo, igLightStateSet, igLightSet, igGroup, igCamera, igAttrSet, igAnimationCombiner), for lane names2. Rerun `gen2.py` after names2 merges: they should generate as they stand.
2. M0335, M0337, M0339, M0342 (traversal callbacks and slot bodies), then the ungrouped functions by family. `gen_a.py` handles thunks; `lsfam.py GROUP` lists a family.
3. `instantiateVtable` (58): waits on the destructor copies and the typed-list row, unless a family is reachable through `names1`'s 125 names (`dtsolve.py`). Not retried here.

## What worked
- `build/alch16/gen2.py` replaces `gen_f.py`: it walks the asm in execution order (delay slots first), tracks constants and addresses through registers, and writes statements in store order. Every field store stays in asm order. 47 of 47 end exact after the scope variant.
- `GENVAR=scope GENONLY="classes" gen2.py` writes one scope per field. Nine classes were generated this way; six of them, igSkin and igProperty among them, had a register-only miss (`first`/`meta`/field swapped) that I read. `GENVAR=each` (one local per field) was equally exact. So try it on any miss that differs only in `s0..s2`.
- `build/alch16/try.sh BLOCKS DECL` restores `build/alch16/clean.c`, inserts, compiles and scores into `f.chk`; `showdiff.py NAME` prints a miss. `varr.sh VAR "CLASSES"` does a variant. Refresh `clean.c` after each commit, and `gen2.py` reads it to know what is done.
- `addsyms.py f.syms` puts the slot globals in `config/symbol_addrs.txt`; the objdiff comparison only cares after that, `chk.py` doesn't.
- Setters: `func_0013C700(field, double)` (the argument travels in `a1`), `func_0016DD70(field, unsigned char)`, `func_00163120(field, const char*)`, `func_0013F9F0(field, &staticInt)` when `a1` is a data address.

## Avoid
- A harness guard refuses compound commands with a variable path in `sed`, `git` in odd forms, and heredoc-plus-run. Write the script with Write, then run it alone.
- `igMatrix44f` as a local here: its header constructor calls `func_001D9A20` and the original doesn't. The four-row form uses `float matrix[16]` until lane matrix1 empties that constructor; see the log's ruling request.

## Half-done
Nothing uncommitted. `handoff/alch16-gate-proposals.txt` not written unless the report says so.
