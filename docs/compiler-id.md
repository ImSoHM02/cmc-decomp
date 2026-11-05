# Compiler identification

| Region | Range | Compiler build | Flags | Confidence |
|---|---|---|---|---|
| zlib 1.1.3 | `0x2753a0`–`0x278e10` | MWCC PS2 **3.0b38-030307** | `-O4,p -sdatathreshold 0 -str readonly` | **Proven and linked**: all 23 functions build from the official source, with their data, and the executable stays byte-identical. No other build or flag set reaches 20 of 20 on the test set. |
| libpng 1.0.8 | `0x262280`–`0x2753a0` | **3.0b38-030307** | `-O4,p -sdatathreshold 0 -str readonly` plus the configuration in "libpng configuration" | **Proven and linked**: all 126 functions build from the official source, with their data, and the executable stays byte-identical. |
| Intrinsic Alchemy v3.0 | `0x1027f0`–`0x262280` | 3.0b38-030307, inferred | `-O4,p`; most files `-sdatathreshold 0`, but 181 functions use `$gp` small data, so some files used a nonzero threshold | Inferred from the shared block and the 3.x idiom set. No source to test. |
| Game code | `0x2a7270`–`0x3d8748` | **None of the 23 public builds.** It mixes traits of the 2.x builds (2.3-991202 to 2.4-001213) and the 3.x builds (3.0-011126 and later). | `-sdatathreshold 0` (no `$gp` use apart from 2 functions). `-O4,p` or `-O3,p` probable. | **Unresolved.** The closest single build is 2.3-991202 (`mwccmips.exe`): 10 of 22 test functions exact once the move and `$ra` width are ignored. See "Game code". |
| MW C++ runtime | `0x100000`–`0x1027f0` | Same unknown build as the game | as the game | Same three idiom markers as the game code (table below). |
| Sony SDK 2.7 + newlib | `0x2790b8`–`0x2a7270` | Sony's prebuilt ee-gcc | n/a | Not examined in this lane; stays assembly. |

No flag change makes zlib match with any build except 3.0b38. For the game code, no flag, pragma or option in any public build produces the game's idiom set (see "Ruled out"), so flags cannot close that blocker either. It needs a different compiler build.

## Method

`tools/compiler_fp/fp.py` compiles a source file with every build and flag set, takes each function from the object (MWCC emits one `.text` section per function), masks the bits that the object's relocations fill in, and compares the words against the original at the mapped address. Its README has the commands. The lane's scripts, maps and candidate C are kept outside the repository (`build/tools-shared/worker_tools/compid1/`, gitignored).

### Builds

23 builds were tested: the decomp.me `mwcps2` builds from 2.3.3-000906 to 3.0.1b103-040528, plus 2.3-991202 (`mwccmips.exe` from decomp.me's `ps2_compilers` bundle, run under the name `mwccps2.exe`). Each runs natively on Windows with the 11 KB `LMGR326B.DLL` stub from `files.decomp.dev/compilers_20250812.zip` (`GC/3.0a3/`).

These builds were **excluded**:
- 3.0.1b119-040914, b145-050209, b151-050317, b198-051011, b205-051227 and b210-060308. They are dated after the game's link date (2004-08-06), so they cannot have built it.
- b145 and later also load `LMGR8C.DLL` (FlexLM 8), which the stub does not replace. They open a "FLEXlm License Finder" dialog on screen, so they must never be run.
- 3.0b22-011126, 3.0b22-020123 and 3.0b22-020716 in the `ps2_compilers` bundle are byte-identical to 3.0-011126, 3.0.1-020123 and 3.0.3-020716 (same MD5). Each was tested once.

## zlib, libpng and the Alchemy build

The official zlib 1.1.3 and libpng 1.0.8 releases were compiled whole, file by file, against minimal libc headers. `locate` placed the zlib functions. libpng sits in front of zlib, from `0x262280`, and zlib runs from `0x2753a0`.

Located zlib functions (21 in the map, in link order): `adler32` `crc32` `deflateEnd` `inflate_blocks_reset` `inflate_blocks_new` `inflate_blocks` `inflate_blocks_free` `inflate_codes_new` `inflate_codes` `inflate_codes_free` `inflate_fast` `inflateReset` `inflateEnd` `inflateInit2_` `inflateInit_` `inflate` `huft_build` `inflate_trees_bits` `inflate_trees_dynamic` `inflate_trees_fixed` `inflate_flush`, then `zcalloc` (`0x278dd0`) and `zcfree` (`0x278de0`).

Ranking on the 20 inflate-side functions (17 flag sets × 17 builds, plus `-sdatathreshold` variants). The table lists the best builds at the winning flags, then b38's other flag sets:

| Build | Flags | Exact of 20 | Words differing |
|---|---|---:|---:|
| **3.0b38-030307** | **`-O4,p -sdatathreshold 0`** | **20** | **0** |
| 3.0b50-030527, 3.0b52-030722 | same | 18 | 486 |
| 3.0b22-020926 | same | 17 | 267 |
| 3.0.3-020716 | same | 5 | 3002 |
| 3.0-011126, 3.0.1-020123, every 3.0.1bNN | same | 4 | 2920–3278 |
| 2.3-991202, 2.3.3-000906, 2.4-001213 | same | 0 | 3268–3345 |
| 3.0b38 | `-O4,p -sdatathreshold 4` | 19 | 11 |
| 3.0b38 | `-O4,p` (default threshold) and `-O4,p -inline off` | 18 | 17 |
| 3.0b38 | `-O4,p -inline auto` | 16 | 201 |
| 3.0b38 | `-O3,p` | 14 | 754 |
| 3.0b38 | `-O4`, `-O4,s`, `-O3`, `-O2`, `-O1`, `-O0`, `schedule off`, `peephole off` | 0–5 | ≥ 2892 |

`deflateEnd`, `zcalloc` and `zcfree` are exact too (b22 to b52 tie on these).

The two functions that need `-sdatathreshold 0` (`inflate_trees_fixed` and `inflateInit2_`) address small statics through `lui $at` and not through `$gp`.

The unit layout also matches. Within each unit, functions follow the object's section order, each aligned to 16 bytes, and the linker drops unreferenced functions. For example, `get_crc_table`, `inflate_set_dictionary`, `inflate_blocks_sync_point`, `inflateSetDictionary`, `inflateSync` and `inflateSyncPoint` are absent. Units link in the order adler32, crc32, deflate, infblock, infcodes, inffast, inflate, inftrees, infutil, zutil.

libpng: `png_struct` has no `jmp_buf` at the start (`png_warning` reads `warning_fn` at offset 4), so the build defined `PNG_SETJMP_NOT_SUPPORTED`. With that define, 4 of the 20 confidently located functions are exact (`png_sig_cmp`, `png_error`, `png_check_chunk_name`, `png_set_sRGB_gAMA_and_cHRM`). The rest differ in field offsets and code that depends on configuration, so fitting the libpng configuration is a matching task, not a compiler question.

### String literals and data layout

Both libraries were built with `-str readonly`: their string literals sit in the read-only part
of the image beside `crc_table`, `border` and the jump tables, in each object's section order
(without the flag MWCC puts them in `.data`). Every data object is at least 8-aligned in the
image (a 4-byte `fixed_bl` or a 5-byte `png_IHDR` takes 8 bytes), which the build reproduces
by raising the alignment of the imported objects' data sections (`docs/building.md`).

### libpng configuration

The link order is `png`, `pngerror`, `pngget`, `pngmem`, `pngread`, `pngrio`, `pngrtran`,
`pngrutil`, `pngset`, `pngtrans`, `pngwrite` (only `png_destroy_write_struct` and
`png_write_destroy` survive from the last). The configuration, with its evidence:

| Setting | Evidence |
|---|---|
| `-DPNG_SETJMP_NOT_SUPPORTED` | `png_struct` has no `jmp_buf`: `warning_fn` is at offset 4; `png_default_error` ends in `abort()`. |
| `-DPNG_USER_MEM_SUPPORTED` (experimental in 1.0.8, off by default) | `png_create_struct_2`, `png_malloc_default`, `png_set_mem_fn` and `png_create_read_struct_2` are present; `png_create_info_struct` and `png_destroy_info_struct` match only with it. |
| `-DPNG_NO_READ_iCCP -DPNG_NO_WRITE_iCCP` | No `png_handle_iCCP`, no `png_iCCP` name; `png_info` is 0x110 bytes, 16 less than with the iCCP fields. |
| `-DPNG_NO_PROGRESSIVE_READ` | `png_struct` fields after `trans_values` sit 76 bytes earlier, the size of the progressive-reader block. |
| `pngconf.h`: `png_uint_32` and `png_int_32` are `int` | `long` is 64 bits with this compiler (zlib's `adler32` calls `__umoddi3`), but libpng's struct fields are 32-bit (`transformations` at 0x30, `lw`/`sw`). libpng's own comment asks for this change on 64-bit targets. |
| `pngconf.h`: no `PNG_READ_INTERLACING_SUPPORTED` | `png_do_read_interlace` is absent and `png_read_row` is 784 bytes, not 1544; the line is unconditional in 1.0.8 ("unless you change the following line"). |

Everything else is libpng's default. The double-precision code calls Metrowerks' runtime
names (`dpadd`, `dpmul`, `dpdiv`, `fptodp`, `dptofp`, `dptoul`, `litodp`, `_dpfgt`, ...), which
resolve to `0x2a64a8`-`0x2a7270` at the end of the Sony block and to the start of the CW runtime
(`0x100000`-`0x1000e0`).

Alchemy: the zlib and libpng code sits inside the Alchemy block and shares its idiom set (`daddu` moves, `sd $ra`, no branch-likely instructions). Alchemy was built on 2004-06-14, so any build up to 3.0.1b103 is possible by date. b38 is the working assumption until the first Alchemy functions match. 181 Alchemy functions address `$gp` small data (550 accesses), so at least some Alchemy files used a nonzero `-sdatathreshold`. Per-file flags are expected there.

## Game code

### Three idiom markers

Three code-generation traits split the public builds into two families. The game code has one trait from the first family and two from the second, a combination no public build produces.

| | Register moves (`rd = rs`, and `rd = 0`) | Branch-likely (`beql`, `bnel`, …) | `$ra` save/restore |
|---|---|---|---|
| 2.3-991202, 2.3.3-000906, 2.4-001213 | `paddub rd,rs,$zero` | used | `sq` / `lq` |
| 3.0-011126 to 3.0.1b103 (all 14) | `daddu rd,rs,$zero` | never | `sd` / `ld` |
| **Game code** (`0x2a7270`–`0x3d8748`) | **`paddub`** (17,612) | **used** (1,789) | **`sd` / `ld`** (1,956 `sd $ra`, 0 `sq $ra`) |
| MW runtime (`0x100000`–`0x1027f0`) | `paddub` (179) | used (13) | `sd` (32) |
| Alchemy + libpng + zlib | `daddu` (34,467) | none | `sd` |

The builds' rows come from the 8 zlib inflate units at `-O4,p -sdatathreshold 0`:

| Builds | `paddub` / `daddu` moves | Branch-likely | `sq $ra` / `sd $ra` |
|---|---|---|---|
| 2.3-991202, 2.3.3, 2.4 | 318–326 / 0 | 25–28 | 21 / 0 |
| every 3.x build | 0 / 320–328 | 0 | 0 / 18 |

### Where the compiler decides

The decision points were traced in the compiler executables. Each build registers its MIPS opcodes in a table at startup: `move` = 0xAA (`addu`), `dmove` = 0xAB (`daddu`), `qmove` = 0x1A3 (`paddub`), `sq` = 0x1A9, `lq` = 0x1A8. A processor-setup routine then picks opcodes for the target CPU.
- **2.4-001213:**
  - The R5900 case sets the general move opcode to `qmove`. There is no separate 128-bit move variable.
  - The `$ra` save and restore routine hard-codes `sq`/`lq` for register 31.
  - `#pragma processor VR4300` (or another CPU) switches the moves to `daddu`, but `$ra` stays `sq` and branch-likely stays on.
- **3.0-011126 and 3.0b38:**
  - The R5900 case sets a new 128-bit move variable to `qmove` and the general move to `dmove`.
  - The `$ra` routine takes its store and load opcodes from two separate variables. The setup routine sets them to `sd` (0xC3) and `ld` (0x93) after the processor switch, whatever the CPU.
  - `#pragma processor` changes neither the moves nor the `$ra` save.

So the `$ra` width and the move opcode are independent settings, and the game's build has the 3.0 `$ra` routine with the 2.4 move choice. That fits a build made between 2.4 Engineering Build 0017 (2000-12-13) and 3.0 (2001-11-26), when the `$ra` change had landed but the move change had not. Branch-likely use and the scheduling traits below point the same way.

### Per-function table (22 functions)

Candidate C for 22 small game functions was written from the disassembly: leaf functions, calls, tail calls, loops with early exit, a `switch`, float math (`adda.s`/`madd.s`), a vector subtract, a script-interpreter opcode, a delete-then-new sequence, and bit tests. The candidate C stays in scratch (`gtest/g2.c`, `gtest/g3.c`).

Values are the number of differing words under `rank --norm moves,ra`, which treats `paddub` and `daddu` moves as equal and ignores the `$ra` save width. With the raw comparison, no build gets more than the 4 functions that have neither a move nor a frame.

| Function | 2.3-991202 | 2.3.3 | 2.4 | 3.0 | 3.0.1 | 3.0.3 | 3.0b22 | 3.0b38 | 3.0.1b44 | 3.0.1b103 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| `2a7270` | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 2 | 2 |
| `2a7290` | 0 | 6 | 6 | 0 | 0 | 0 | 8 | 8 | 15 | 14 |
| `2a72c0` | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| `2a72d0` | 3 | 19 | 19 | 7 | 23 | 23 | 25 | 25 | 22 | 22 |
| `2a7340` | 3 | 17 | 17 | 7 | 21 | 21 | 23 | 23 | 20 | 20 |
| `300eb0` | 1 | 0 | 0 | 2 | 2 | 2 | 10 | 10 | 3 | 3 |
| `303f10` | 4 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 8 |
| `303f40` | 10 | 10 | 10 | 13 | 13 | 13 | 13 | 13 | 14 | 14 |
| `304940` | 0 | 8 | 8 | 0 | 0 | 0 | 5 | 5 | 0 | 0 |
| `304970` | 15 | 16 | 16 | 11 | 11 | 11 | 16 | 16 | 16 | 16 |
| `3049c0` | 18 | 18 | 18 | 4 | 4 | 4 | 19 | 19 | 18 | 18 |
| `305a30` | 0 | 0 | 0 | 18 | 18 | 18 | 18 | 18 | 21 | 21 |
| `305a90` | 0 | 2 | 2 | 2 | 2 | 2 | 2 | 2 | 5 | 5 |
| `305e40` | 8 | 8 | 8 | 2 | 2 | 5 | 12 | 11 | 11 | 11 |
| `305e80` | 11 | 4 | 4 | 2 | 2 | 8 | 15 | 15 | 9 | 15 |
| `306310` | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| `344530` | 18 | 9 | 9 | 2 | 2 | 2 | 17 | 17 | 10 | 10 |
| `377660` | 0 | 0 | 0 | 4 | 4 | 4 | 4 | 4 | 4 | 4 |
| `37d5a0` | 7 | 7 | 7 | 7 | 7 | 7 | 7 | 7 | 12 | 12 |
| `38b460` | 0 | 0 | 3 | 9 | 9 | 9 | 9 | 9 | 16 | 14 |
| `3a7220` | 0 | 16 | 16 | 4 | 4 | 4 | 21 | 21 | 16 | 16 |
| `3d54d0` | 11 | 11 | 11 | 13 | 13 | 13 | 13 | 13 | 18 | 18 |
| **exact** | **10** | **8** | **7** | **6** | **6** | **6** | **4** | **4** | **4** | **3** |
| words differing | 109 | 151 | 154 | 107 | 137 | 146 | 237 | 236 | 232 | 243 |

`-O4,p`, `-O3,p` and `-O4,s` give the same exact counts for 2.3-991202, 2.4 and 3.0. The other 3.0.1bNN and 3.0bNN builds score like their neighbours here.

12 of the 22 functions are exact under some build, and no build gets all 12. In the other 10, the candidate C is probably still wrong, so they say little. In the 12, these traits separate the families:
- **Like 2.x, unlike 3.x:**
  - branch-likely in loops and in `if` blocks with one instruction (`305a30`, `304970`, `3049c0`);
  - the prologue keeps `sd $ra` ahead of a `lui $at` (`300eb0`);
  - `rd = 0` is written as `paddub rd,$zero,$zero`;
  - the jump into the test of a `while` loop lands after the padding `nop` (`305e40`, `305e80`; 3.x lands on the `nop`).
- **Like 2.3-991202 only:** a `lui $at` shared by both arms of an `if` goes into the branch delay slot (`3a7220`), and the moved value is taken from the delay slot (`2a72d0`, `304940`; 2.3.3 and 2.4 copy it again).
- **Like 2.3.3, 2.4 and 3.x, unlike 2.3-991202:**
  - the dot product is `mul.s`, `mul.s`, `adda.s`, `madd.s` (`303f10`; 2.3-991202 uses `mula.s`/`madda.s`);
  - an unsigned byte compares with `slti` (`300eb0`; 2.3-991202 uses `sltiu`).
- **Like 3.x, unlike 2.x:** the `$ra` save width, and loops over a global array of structs. The game code reaches each element as base plus a strength-reduced byte offset (`addu`, then `lhu 0x2`), where 2.x advances a pointer. This held for `304970` and `3049c0` in three source spellings (`g_ents[i].f`, `e[i].f` from a local base, and `Ent *e = &g_ents[i]` with `continue`): 2.3-991202 and 2.4 kept the pointer every time, and 3.0 kept the offset.

### Ruled out

None of these change the move idiom, the `$ra` width or the branch-likely use, on 3.0b38, 3.0-011126 and the 2.x builds (test file `mv.c` and the zlib units):
- **Optimiser levels:** `-O0` to `-O4`, `,p` and `,s`; `-opt level=4,intrinsics`.
- **Inlining:** `-inline auto|off|deferred|level=8`.
- **Language:** `-lang c++`, `-char signed|unsigned`, `-Cpp_exceptions off`, `-RTTI off`.
- **Code model and debug:** `-farcall on`, `-fp off`, `-model absolute`, `-g`, `-sym on`, `-profile`, and `-sdatathreshold` 0, 4 and 8.
- **Backend pragmas through `-pragma "… on|off"`:**
  - `little_endian`, `longlong`, `fp_library`, `debug_listing`, `inline_intrinsics`, `far_call`;
  - `peephole`, `schedule`, `tailcall`, `conditional_move`, `gencvtcheck`, `trunc`;
  - `prefetch`, `sqrt`, `floatsp32`, `nofpregforblkmv`, `divbyzerocheck`, `nomacro`;
  - `cats`, `usefloatacc`, `padloop`, `dividefix`, `fast_fptosi`, `irocseglobaladdresses`;
  - `fastmath`, `enable_vu0_registers`, `volatileasm`, `memoryrewrite`, `optEH`, `optEH2`;
  - the `opt_*` pragmas and `global_optimizer`.

  `interrupt on` saves `$ra` with `sd`, but only by saving every register, which is not the game's frame.
- **Processor pragmas:** `#pragma processor` (VR4300, VR5400, RM7000, IDT4650, SONY4500, TR4101, VR4100, reset) and `cgswitch`.
- **gcc-style options:** the 3.0bNN builds carry a gcc-style option table (`-m gp64` and similar). They accept `-m X` but it changes nothing.

`mwccps2.exe -help all` lists no other backend options. The bundles hold no other compiler executables: `asm_r5900_elf.exe`, `mwldps2.exe`, and in later bundles `eefixup`, `eelibgen` and `eelibld`. The decomp.me 2.4 is "Version 2.4 (Engineering Build 0017)", the same image that `Raikaru/mwccps2-debugger` profiles. A release 2.4 was not available to test.

### Releases that could fit

- **CodeWarrior for PlayStation 2, Version 2.5**, announced 2001-01-18 (Game Developer, "New version of CodeWarrior for PlayStation 2 adds multi-core debugging"). This is the only public release found between 2.4 EB0017 (2000-12-13) and 3.0 (2001-11-26).
- Any 2.4 release or patch after Engineering Build 0017, and any 2.5.x or 2.6 update during 2001. No public record was found.
- Nothing after 3.0 fits, because every 3.x build tested, through 3.0.1b103 (2004-05-28), has the 3.x marker set.

A Konami game that shipped in August 2004 on a 2001 compiler is plausible. DotR (Konami, 2002) matched with 2.3.3-000906 from 2000.

## Open questions and next steps

1. **Find the game's build.**
   - Ask the PS2 decomp community whether anyone holds a CodeWarrior PS2 2.5 or 2.6 compiler, or another 2001 build. Look only on decomp.me (`decompme/compilers`) and files.decomp.dev.
   - A build from 2001 would show `paddub` moves, branch-likely, and `sd $ra` with `sq $sN`. Rerun `fp.py rank --map gtest/comb.map` on it.
2. **If no build turns up, the orchestrator and owner decide.** One option is a toolchain wrapper that patches a public build's opcode choice, for example 3.0-011126 with the general move set to `qmove` and branch-likely re-enabled. Another is 2.3-991202 or 2.4 with the `$ra` opcode set to `sd`. Both are compiler modifications, not flags, and need a ruling. The per-function table suggests the 2.x scheduler is the closer base.
3. **Refine the 10 unresolved candidate functions** before relying on the trait list for the strength-reduction point.
4. **Fit the libpng configuration** (`pngconf.h` defines) as the first libpng matching step, with 3.0b38 at `-O4,p -sdatathreshold 0`.
5. **Confirm Alchemy's build** once the first Alchemy functions are written; 3.0b38 against the later 3.0.1bNN builds is the question.
6. **ee-gcc for the Sony block** was not examined. It is low priority while that block stays assembly.
