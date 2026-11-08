# Hand-off: chain cwrt (CodeWarrior runtime, `0x100000`-`0x1027D0`); last lane cwrt3, merge its branch
## State
- Two units: `src/cw/runtime.c` (`-Cpp_exceptions on`) and `src/cw/runtime2.c` (exceptions off).
- 25 of 45 linked from C (unchanged in cwrt3). Guarded exact: `func_001005F0`, `func_00101370`
  (cwrt2's written-out base body). NonMatching C (equivalent, gates clean): `func_00100110`,
  `func_00100200`, `func_00100270`, `__dl__FPv`, `func_00100590`, `func_00100660` (operator new).
- `0x1011A0` is now `__unexpected`. Hand-written, stay `INCLUDE_ASM`: `func_00102310`,
  `func_00102380` (MWCC's `__throw`: same arguments as a compiled `throw`; rename proposed).
- `std::exception` / `std::bad_alloc` declared as classes in the unit (type strings in the image).

## Main finding: the rest of the matched-but-missing code is the compiler
- 2.3.3-000906 gives the original's exception-spec pad layout and the 16-bit destructor flag
  re-extension; the project's 2.3 build gives neither (any `-O4` mode). 2.3.3 saves `$ra` with `sq`,
  so the runtime was built by something between them. Class destructors on 2.3 lose two words
  (`dsll32`/`dsra32`), so the ruled class form can't link `func_001005F0`/`func_00101370` today.
- The post-loop and in-loop `nop`s (`0x100110`, `0x100200`, `0x100270`) are mechanism 4 / long-loop
  nops (`matching-notes.md`), not source. Don't spend more spellings on them.
- Next for the orchestrator: a cpatch lane (2.3.3's pad placement and short destructor flag in the
  project's build), or a ruling to accept cwrt2's written-out destructors.

## Open targets, in order
1. The unwinder, all still `INCLUDE_ASM`: `func_001003A0`, `func_00100720`, `func_00100CA0`,
   `func_00100E30`, `__unexpected`, `func_001013D0`, `func_001015A0`, `func_00101E20`,
   `func_00102140`, `func_00102520`. Check each for exception-spec pads first (compiler-blocked).
2. Read the third class name (vtable `0x45BC40`, type record at `0x4253F0`).

## What worked / avoid
- Inline bodies of a helper class go in the `@head`; a `Class::~Class()` line inside a `func_`
  block makes try.py look for the member's mangled name ("not found (base)").
- `constructed(elemCount)` in the initialiser gives the original's re-read of the count.
- `operator new` as `for (;;) { p = malloc(size); if (p) return p; ... }`: a `while` with the call
  in the condition makes 2.3 copy the call (equiv_check WARN on call count).
- `-O4,s` for the unit breaks the exact `func_00100AC0`.
- Standalone compiles: `bash build/cwrt3/cc.sh FILE [COMPILER] [OPT]` (worktree; `t1.cpp`-`t3.cpp`).

Rows: `docs/hard-functions.md` cw/runtime (four rows). Log: `docs/matching-log.md` "## cwrt3".
