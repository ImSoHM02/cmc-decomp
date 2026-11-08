# Hand-off: chain cwrt (CodeWarrior runtime, `0x100000`-`0x1027D0`)

Last lane: cwrt2. Merge its branch and start from here.

## State
- Two units: `src/cw/runtime.c` (`0x100000`-`0x102790`, `-Cpp_exceptions on`, own line in
  `config/cflags.txt`) and `src/cw/runtime2.c` (`func_00102790`, `func_001027A0`, exceptions off).
  `.exceptix` from the first is dropped by `linker/main.ld`; the image's index range is empty.
- 25 of 45 linked from C. Guarded exact, waiting for a ruling: `func_001005F0`, `func_00101370`
  (base destructor body written out inline). NonMatching: `func_00100110`, `func_00100200`.
- Hand-written, stay `INCLUDE_ASM`: `func_00102310` (context restore), `func_00102380` (throw: saves
  the context, calls `func_00100CA0`).

## Open targets, in order
1. Ask for the ruling on `func_001005F0`/`func_00101370`; if accepted, `tools/unguard_loop.sh
   cw/runtime REPORT` links them.
2. `__dl__FPv`, `func_00100590`, `func_00100660`: landing-pad layout and the `$fp` frame. Row in
   `docs/hard-functions.md`. Needs `func_001011A0` renamed `__unexpected` (MWCC emits that name) and
   probably the thrown objects as C++ classes with destructors (vtables `0x45BC20`/`30`/`40`).
3. `func_00100110`/`func_00100200`: one post-loop `nop` the compiler doesn't emit (row).
4. `func_00100270` (array construct with a cleanup, spills to the stack), `func_001003A0`,
   `func_00100720`, then the unwinder: `func_00100CA0`, `func_00100E30`, `func_001011A0`,
   `func_001013D0`, `func_001015A0`, `func_00101E20`, `func_00102140`, `func_00102520`.

## What worked
- The four one-call functions were exact as soon as the file had exceptions on.
- 16-bit destructor flags: `int flags` and `(short)flags > 0` (the original re-extends; ruling asked).
- `__int128` compiles to `lq`; a saved-register slot read as `(int)ctx->unk200` gives `lq`+`dsll32`/`dsra32`.
- `(unsigned long long)(count * size) + sizeof(ArrayHeader)` gives the original's 64-bit add words.
- `@head` lines: give each declaration its own `extern "C"` (the unit's `extern "C" {` line is
  dropped as a duplicate, so a block in the head loses its linkage).

## Half done
- `func_00100270` (`build/cwrt2/b6.txt`): a local cleanup struct with a destructor (fields: base,
  size, count, destructor, constructed = count, then 0 in the loop). It compiles (adds a `.exception`
  action table, dropped like `.exceptix`, and an out-of-line `__dt__21ArrayConstructCleanupFv`), but
  try.sh scores it "not found (base)"; not looked into. Avoid head lines that repeat a line already in
  the unit (`    unsigned int size;`, `    }`): try.py drops them.

## Avoid
- Calling `func_00100530(self, 0)` from the derived destructors: no inlining, 24 diffs.

Blocks: `build/cwrt2/b1.txt`..`b5.txt` (worktree). Log: `docs/matching-log.md` "## cwrt2".
