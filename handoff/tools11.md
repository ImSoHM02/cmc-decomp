# tools11 hand-off

## Done
- `tools/m2c_context.py [--check]`: a C context for m2c from clang's view of every header (672 records, 41 typedefs, 44 globals, 611 prototypes), written from clang's record layouts; `--check` reads it back with m2c's own parser: 672 records, 6180 fields, 0 mismatches.
- `tools/m2c_drafts.py --context [--region R]`: typed drafts in `build/tools-shared/m2c-typed/`, untyped fallback, `--compare [--against DIR]`.
- `tools/fieldxref.py TYPE.FIELD|TYPE+0xOFF [--no-c]`: C uses (fieldref.py) plus typed-draft uses, `unit function line read|write|address source`.
- `docs/building.md`: the typed drafts and fieldxref.py, under the shared inputs list.

## Results (typed run of all 2,667 functions, against the 2026-11-06 untyped drafts)
- game: 957 of 1,172 better, 9 worse; raw offset accesses 32,087 -> 16,531; named members 210 -> 20,345; guessed prototypes 4,624 -> 2,721. Alchemy 380/535 better (raw 18,129 -> 12,663). sdk 197/867 better. No function lost: 0 fell back; 6 sdk functions fail with or without the context.
- Spot check: 9 of 10 random game drafts have the same control flow as the old drafts; the tenth (`script_op_ai_add_order`) matches a fresh untyped run of today's asm.

## Open, in order
1. Bit-fields are left out of the context (their bytes stay unknown), so `Flags8`-style fields show as `unk_XX`; m2c supports bit-fields, the layout dump gives bit ranges.
2. `fieldxref.py` resolves the object through declarations, casts and field types only; an object reached through a call's result or pointer arithmetic is missed.
3. The shared untyped drafts in the main checkout are from old asm (old names); a fresh `m2c_drafts.py` run there would refresh them.
