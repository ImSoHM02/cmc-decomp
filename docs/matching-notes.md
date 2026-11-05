# Matching notes (digest)

Rules and levers for matching work, one or two lines each, with a pointer to the full text in `docs/matching-log.md` ("log: <unit or lane>"). This digest wins over an old log section. **Keep it under about 25 KB.** When an entry grows, move its text to the log and leave the line.

Entries marked *(GC)* come from the owner's previous project, a GameCube game built with CodeWarrior for PowerPC. They are the kind of rule to look for here, not proven facts for MWCC PS2. Replace each with the PS2 finding (or delete it) once a lane checks it.

## 1. The gate and what to trust
- A unit is matched only when it is marked matching and the build itself prints the OK line (delete the marker first). A hash of a binary that may be stale proves nothing.
- objdiff pairs functions by name, so per-function 100% can still link in the wrong order: compare symbol order before linking.
- Masked pool and relocation fields hide wrong literals: compare the literal bytes too.
- The splitter can invent relocations from data words that look like addresses (`lui`/`addiu` pairs, `%hi`/`%lo` in data).
- Register-only diffs can hide behaviour differences: `a < b` and `b < a` can share instructions. Run all three checkers (section 7).
- m2c (`mipsee-mwcc-c++`) gets control flow right and types and expression grouping wrong; it has no VU0/COP2 or EE FPU extras (`madd.s`, `adda.s`, `min.s`). Read the disassembly.

## 2. Compiler and flags
Per-region and per-file flags: the box at the top of `docs/compiler-id.md`.
- Three toolchains in one ELF: the game and CW runtime (`paddub` moves, `sq` saves, `sd $ra`), Alchemy with zlib/libpng (`daddu` moves, `sq` saves), and Sony's ee-gcc block (`sd` saves). Recon: `docs/recon.md`.
- Expect flags to differ per file. *(GC)* The inline mode (`off`, `deferred`, `auto`) showed in the order of the read-only literal pools.
- Once the flags are proven, `docs/compiler-id.md` says "no flag or compiler change closes a game-code blocker", and lanes stop trying flags.
- Include traps *(GC)*: a math header under one inline mode turned a math call into a mangled C++ call; a missing prototype for a varargs function dropped an instruction. Declare prototypes before use.
- MWCC PS2 (3.0b38) `long` is 64 bits (`ld`/`sd`, `__umoddi3`); 32-bit fields need `int`. A library typedef on `long` that should be 32-bit points to a config change (libpng's `png_uint_32`). (zlib1)
- `-str readonly` moves string literals from `.data` to `.rodata`; zlib and libpng used it, which the image shows as strings beside const tables and jump tables. Check Alchemy's strings the same way. (zlib1)
- Double-precision arithmetic calls Metrowerks runtime names (`dpadd`, `dpmul`, `dpdiv`, `fptodp`, `dptofp`, `dptoul`, `dptoli`, `litodp`, `_d_utod`, `_dpfgt`...); they are named in `config/symbol_addrs.txt`. (zlib1)
- Imported library code: compile the official file whole; find the configuration from struct offsets (`png_struct`, `png_info`), missing functions and the string set, never by editing code. (zlib1)

## 3. Data and pool layout
- *(GC)* Definition position decides addressing: three or more objects of one section defined earlier in the unit share one base anchor; others use their own symbol.
- *(GC)* `.rodata` order: file-scope constant aggregates, local templates at parse time, literals in code order, the int-to-float constant after a function's other literals.
- *(GC)* `.bss`: uninitialised globals in reverse definition order; zero-initialised scalars first.
- Literals are the nearest float, not always the short decimal.
- One short `.rodata` shifts every later displacement and leaves everything at 99.9%: check the section sizes first.
- A stripped earlier function changes its unit's pools and codegen; a stand-in for its literals is a listed fakematch only.
- MWCC gives every function and every data object its own section, in source order (strings and jump tables after the function that uses them, before the next one). The original linker dead-stripped unreferenced ones; `tools/cc.py` does it for `src/zlib/` and `src/libpng/` from `config/symbol_addrs.txt`. (zlib1)
- Every data object lands at least 8-aligned in the image (4- and 5-byte objects take 8 bytes); objects of 16 bytes or more are 16-aligned. An object's data ends unpadded: the next unit's start shows the gap. (zlib1)
- C units' `.rodata` goes in the yaml as `{ type: .rodata, linker_section_order: .data }` at its image position, since the image has one merged section. (zlib1)
- Small data: the game region shows no `$gp` use (so probably `-sdatathreshold 0`). Every Alchemy file addresses its module-init flag through `$gp` (`.sbss` items of 1, 2 and 4 bytes, 4 apart), so none of the seven was built with threshold 0, yet its 4-byte `_Meta` pointers sit in `.bss`: each file's threshold is still open; it goes in `config/cflags.txt`. (alchinfra1)

### Working in a big unit (every Alchemy lane; alchinfra1)
An Alchemy unit's data (`.data`, `.rodata`, `.init`, `.ctor`, `.vtables`, `.sbss`, `.bss`) stays in assembly pieces until the whole unit is C; then the pieces are deleted and the C object supplies its sections (`docs/building.md` "C++ sections"). Until then, per function:
- No data of its own (arguments, struct fields, calls, other functions' addresses, `extern "C"` data under its `D_` name): replace the `INCLUDE_ASM` line with the C and link it. Tested on `func_00102980` (a tail call passing a function pointer): build byte-identical, objdiff 100%, counted as linked.
- Data of its own (a string or float literal, a switch table, a static or local static, an initialised table, a vtable, a static object; also a `D_` symbol that the C defines): C behind `#ifdef NON_MATCHING`, then `#else`, the `INCLUDE_ASM` line, `#endif`. Linked from C, the data lands in front of the unit's assembly piece and shifts everything after it (tested on `func_001050A0`: 0x20 bytes of `.data` at `0x3EC720`, build check failed). Behind `NON_MATCHING` it counts as matched one by one when the code and the data both match: the report compares relocations by name and `tools/cc.py` names the object's data after the original where the bytes agree (`func_001141C0` with its string: 100%; one character changed: 99.44%; one string changed inside a pointer table: the table keeps its own name and the operands differ).
- A vtable compares through its entries' names: a constructor scores 100% only when every virtual function in its vtable has its address in `config/symbol_addrs.txt` under the name the C uses.
- When the last `INCLUDE_ASM` of a unit is gone, one lane moves the unit's data: drop `NON_MATCHING`, delete the assembly data pieces in the yaml, and get the build's OK line. Static initialisers and the module-init function belong to that step.

## 4. Register allocation and scheduling
- Dump the compiler's internals for register puzzles. For MWCC PS2 the base is `Raikaru/mwccps2-debugger` (frontend IR, backend passes, allocator priorities, scheduler decisions); a profile for our build is a Phase 1 tool.
- Dimensions that move registers: declaration order; declaration point and initialiser; block or function scope; reusing a variable or a fresh local; expression or named local; field re-read or cached; loop form; counter or derived index; operand order of commutative operations; store order in a run; callee prototypes; local types.
- *(GC)* `int` copies are propagated and `long` copies kept; constant CSE targets only temporaries; the scheduler breaks ties by opcode class; blocks are cut after 100 instructions; code leaves conditional blocks only in loops of at most 25 instructions.
- An apparent unused stack slot is the unused end of a real object. Map every original stack offset to an object before touching registers. Never-read stores are array elements or struct temps.
- *(GC)* Address-taken locals sorted ascending by size class, in reverse declaration order within a class. Check the PS2 rule before relying on it.

## 5. Structure and inlining patterns
- An unfolded `bne body; b exit` is an `||`/`&&` chain in one `if`. A shared tail is a `goto` in the original. Probe shapes in a ten-line file.
- `switch`: a few cases give a compare tree, ranges a range tree, dense cases a jump table; bodies come in source order.
- Inline helpers show as repeated blocks, fresh address loads of a global mid-function, or temps numbered as a helper's locals. Write a module-local helper only with that evidence.
- Unrolled loops show as identical statements or a dead counter beside pointer induction variables.
- Duplicate bodies (templates, shared helpers): match one body and apply it to every twin.
- Compiled-out debug code leaves traces: empty loops, unread buffers, empty calls.

## 6. Headers and shared types
- Cross-file prototypes come from the defining unit's header; local copies drift.
- A prototype's types change callers' code. Change a shared prototype only with the orchestrator, and re-check the dependents.
- Use the array shapes the code shows. A value used both as an integer and as a struct is a union.
- Alchemy's reflection strings give class and field names (457 classes, about 1,260 fields); asserts and file names in data give original identifiers.

## 7. Tools and workspace
- **Gates** (run after the build, from the repository root; a merge adds no `WARN` and no `HIT`). Baselines: not built yet.
  - `tools/equiv_check.py`: compares each non-exact function's calls, data symbols, constants, memory accesses (offset, width, signedness), compares and branch polarity with the original's, ignoring registers and order. Read `WARN` lines; its blind spots are in `tools/README-gates.md`.
  - `tools/behav_check.py`
  - `tools/defuse_check.py`
  - `tools/data_check.py`
- **Known benign hits:** none yet.
- **Diagnosis tools** live in `build/tools-shared/worker_tools/`, each with a README.
- **Workspace:** copy tool folders into a worktree; never junction or symlink them (removing the worktree deletes the target). Write scripts to files (no `python -` heredocs: they hang on stdin in worktrees), and write sources with `newline=""` (Windows writes CRLF otherwise). Don't name scripts like stdlib modules. Keep work paths short and without spaces.
- **Agents stuck on a function try shortcuts:** forking the compiler, register pins, toolchain changes, junk statements. They are refused. Instrumentation that doesn't change the output is fine.
