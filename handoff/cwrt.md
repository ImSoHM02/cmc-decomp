# Hand-off: chain cwrt (CodeWarrior runtime, `0x100000`-`0x1027D0`); last lane cwrt4, merge its branch
## State
- Two units: `src/cw/runtime.c` (`-Cpp_exceptions on`) and `src/cw/runtime2.c` (exceptions off).
- 25 of 45 linked from C (unchanged). Guarded exact: `func_001005F0`, `func_00101370` (cwrt2's
  written-out base body). NonMatching C (gates clean): `func_00100110`, `func_00100200`,
  `func_00100270`, `__dl__FPv`, `func_00100590`, `__nw__FUi`, and new `func_00100CA0`.
- Named in cwrt4: `__nw__FUi` (`0x100660`), `__throw` (`0x102380`). Third class: `std::bad_exception`.
- `docs/compiler-id.md` differences 7 (16-bit destructor flag) and 8 (exception-spec pad) record
  the compiler blocks on `0x1005F0`, `0x101370`, `0x1004F0`, `0x100590`, `0x100660`.

## Open targets, in order
1. Rename for the class form (orchestrator): `__dt__Q23std9bad_allocFv` `0x1005F0`,
   `__dt__Q23std13bad_exceptionFv` `0x101370`, `__dt__Q23std9exceptionFv` `0x100530`; then swap the
   guarded bodies to `std::bad_alloc::~bad_alloc() {}` etc. (not before: try.py "not found (base)").
2. `func_00102140` (index lookup): body written, WARN on the pc's `int` extensions; see its row.
   The block was `build/cwrt4/d1.txt` (lane worktree, gitignored; copy it from the log's description
   if the worktree is gone: binary search on `IndexEntry`, then `{length, gap, action}` triples).
3. Unwinder still `INCLUDE_ASM`: `func_001013D0`, `func_00101E20`, `func_00102520`, `func_00100E30`,
   `func_001015A0` (581 lines), `func_001003A0`, `func_00100720`, `__unexpected`.

## What worked / avoid
- Types now in the unit: `ThrowContext` {type, object, destructor, unkC, unk10 (pc), ...},
  `ExceptionRange` (24 bytes: code start, table, action, index begin/end), `IndexEntry`,
  `HandlerRecord`, `CatchInfo`. `func_00102450(range, pc)` is still exact.
- `long long` locals reproduce the original's `ld` + `dsll32`/`dsra32`; equiv_check flags a body
  that lacks those constants ("constants differ: sll 32, sra 32"), so keep them in NonMatching C.
- MWCC 2.3 narrows a `long long` read used only as `int` to `lw`; an explicit copy keeps the `ld`.
- Inline bodies of a helper class go in the `@head`; try.py looks up the defined symbol's name.
- Standalone compiles: `bash build/cwrt3/cc.sh FILE [COMPILER] [OPT]`.

Rows: `docs/hard-functions.md` cw/runtime (six rows). Log: `docs/matching-log.md` "## cwrt4".
