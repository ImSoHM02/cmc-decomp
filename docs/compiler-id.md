# Compiler identification

Summary by tool (builds, flags, patches, codegen rules, tools): `docs/toolchain.md`. The evidence stays here, by lane.

Differences 22 (second pipeline) and 16 (unrolling), where each comes from and what a port would cost: `docs/compiler-study-kd22.md` (kd22, 2026-11-22).

Differences 20 (64-bit zero-extension: 2.3's peephole; a shift spelling gives it), 15 and 25 (constants as common subexpressions, 2.4/3.0-011126's IR CSE) and 34 (2.x's if-conversion of an arithmetic arm into `movz`): `docs/compiler-study-kd20.md` (kd20, 2026-12-01).

The order of `a * b / 205` (`colornode_get_color`, `image_rect_is_empty`; the candidate under 22): 2.3's scheduler gives a multiply the latency of its table (1 for the three-operand `mult`), 2.3.3 and later that of the unit occupancy routine (4); a 4-byte study patch gives the game's order and moves no identical function: `docs/compiler-study-kdmul1.md` (kdmul1, 2026-12-07).

Differences 3 (a loop offset started with `sll sN, zero, k` in a loop with a call: 2.3's IR copy and constant propagation refuses variables with flag `0x4000`, which 2.3.3 dropped; the pointer-walk half is closed by `lc`) and 20 (no donor build): `docs/compiler-study-kd3.md` (kd3, 2026-12-02).

| Region | Range | Compiler build | Flags | Confidence |
|---|---|---|---|---|
| zlib 1.1.3 | `0x2753a0`–`0x278e10` | MWCC PS2 **3.0b38-030307** | `-O4,p -sdatathreshold 0 -str readonly` | **Proven and linked**: all 23 functions build from the official source, with their data, and the executable stays byte-identical. No other build or flag set reaches 20 of 20 on the test set. |
| libpng 1.0.8 | `0x262280`–`0x2753a0` | **3.0b38-030307** | `-O4,p -sdatathreshold 0 -str readonly` plus the configuration in "libpng configuration" | **Proven and linked**: all 126 functions build from the official source, with their data, and the executable stays byte-identical. |
| Intrinsic Alchemy v3.0 | `0x1027d0`–`0x262280` | **3.0b52-030722** (3.0b50-030527 ties) | `-O4,s -inline level=8,bottomup -prefix config/alchemy_prefix.h -flag explicit_zero_data -sdatathreshold 2 -str readonly -lang c++ -Cpp_exceptions off -RTTI off`; `-flag explicit_zero_data` on every unit (the zero field defaults of `arkRegisterFields` sit in `.data`, and six units stop linking without it; alchemy_1C9820, which has no such data, builds either way and keeps it); `-sdatathreshold` per file (every file addresses its module-init flag through `$gp`, so none used 0; each file's first lane finds its value); other per-file flags with evidence in `config/cflags.txt` (`alchemy_18D5C0`: `-O4,s -inline level=4 -flag explicit_zero_data`) | **Calibrated on `alchemy_18D5C0`** (alch1, unify1): 99 of the 100 functions written are exact, the last a register-only miss. 3.0b38 emits `addi` for a switch's case base where the original and b50/b52 emit `addiu` (`getPressureIndex__16igPsx2ControllerFi`), so b38 is out (owner ruling 2026-11-06: b52 for Alchemy's own code; zlib and libpng stay b38, where b50/b52 lose). b50 and b52 tie: with every Alchemy C file of the tree built by both, the code of every object is identical (unify1); no function tells them apart yet, and b52 is the working choice. Flags from the image (accepted 2026-11-06): tail calls survive only with exceptions off, no exception tables, every vtable's word 0 is 0 (no RTTI), strings in `.rodata`. log: zdata1, alchinfra1 |
| Alchemy's PS2 layer (plain C) | `0x23dc20`–`0x262280` | **3.0.3-020716** (ruled), with `blockend_nop` added later (`3.0.3-020716-bn`); log: alch27, hazard2 | `-O4,s -sdatathreshold 1 -str readonly -lang c++ -Cpp_exceptions off -RTTI off` (the six units' lines in `config/cflags.txt`; the table said 0 until 2026-11-20) | On 116 written bodies 3.0.3 matches 100 and 3.0b52 90; every gain is a scheduling `nop` or a filled delay slot, the loss is `ig_ps2_microcode_set_parent` (operand order of two shifts). -O4,s gives the counted loops' shape (`sll` in the bottom test's delay slot; -O4,p strength-reduces to an add of 64) and loses no body. 3.0.3 narrows an `int` load that feeds a `short` store to `lh` where the game has `lw` (`p2SetDisplayFrameCount`). log: alch28 |
| Game code | `0x2a7270`–`0x3d8748` | Original: **none of the 23 public builds** (it mixes traits of the 2.x and 3.x builds). Used: the **reconstructed compiler**, the public 2.3-991202 with byte patches and ported passes, based on 2.3-991202 + `ra_sd` by owner ruling of 2026-11-06. The current build, its patches and passes are stated once in `docs/contributing.md` "Goal" and `docs/toolchain.md` section 1 (one row per suffix in 5.2; output hashes in `tools/download_tools.py`). | `-O4,p -sdatathreshold 0 -lang c++ -Cpp_exceptions off`. C-style code compiles to the same words as with `-lang c` (47 candidate functions); with exceptions on, C++ drops the tail calls the game has (`2a7270`, `2a7290`, `2a72c0`). | **Original unresolved**; the first reconstruction (`ra_sd` alone) reached 32 of 50 sampled functions, and the rest differed in at least five compiler passes ("Patched build experiment"); the open differences of the current build are in `docs/toolchain.md` 5.11. Functions it reproduces count as "matched with the reconstructed compiler"; the README's "Progress" section counts them. |
| MW C++ runtime | `0x100000`–`0x1027d0` | Original: the game's build. Used: the reconstructed compiler, as the game. | as the game | Same three idiom markers as the game code (table below); 8 of 9 sampled runtime functions exact with the reconstruction. |
| Sony SDK 2.7 + newlib | `0x2790b8`–`0x2a7270` | Sony's prebuilt ee-gcc | n/a | Not examined in this lane; stays assembly. |

No flag change makes zlib match with any build except 3.0b38. For the game code, no flag, pragma or option in any public build produces the game's idiom set (see "Ruled out"), so flags cannot close that blocker either. It needs a different compiler build.

## Source formatter

The formatter is **clang-format 19.1.7** (`pip install clang-format==19.1.7`), with the repository's `.clang-format`: LLVM style with `IndentWidth: 4`, `ColumnLimit: 0`, `DerivePointerAlignment: true`, trailing comments left in place, `SortIncludes: Never` and `ReflowComments: false`. Other versions format differently, so only this one is used. On five units (`game_2D2310`, `game_3BC880`, `alchemy_18D5C0`, `alchemy_241750`, `runtime`; 7,992 lines) it changes 185 lines, against 4,586 to 5,088 for the plain LLVM, Google, Chromium, Mozilla and GNU styles, 901 for WebKit and 1,844 for Microsoft. What it still changes: one-line `struct` definitions (clang-format 19 and 20 have no option that keeps them), several declarations on one line, and long initializer lists, which it puts one entry per line. clang-format 20.1.8 with the same file changes 200 lines.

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

PS2 layer, block-end load `nop` (hazard1, 2026-11-12): with `-O4,s` and a list walk (`p = p->next;` ending a fall-through block before the `while (p)` test), 2.3-991202, 2.3.3, 2.4, 3.0-011126, 3.0.1-020123 and 3.0.3-020716 put a `nop` between the load and the test, and 3.0b38-030307, 3.0b50, 3.0b52 and 3.0.1b44 to 3.0.1b103 do not. The game's PS2 layer has no such `nop` (89 sites), so its build has the newer rule and is not exactly 3.0.3; built with 3.0b38 instead, 33 of the layer's exact functions change. In 3.0.3 the `nop` comes from the block-end case of the nop-fill pass (`0x4B11A9`-`0x4B11FE`): the last instruction's load flag (`[insn+0xC] & 2`) is enough, where the in-block case also tests the next instruction and the interlock flag `0x57DB4F`.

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

Alchemy: the zlib and libpng code sits inside the Alchemy block and shares its idiom set (`daddu` moves, `sd $ra`, no branch-likely instructions). Alchemy was built on 2004-06-14, so any build up to 3.0.1b103 is possible by date. b38 was the working assumption until the first Alchemy functions matched; moved Alchemy's own code to 3.0b52 (table above) (log: alch1, unify1). 181 Alchemy functions address `$gp` small data (550 accesses), so at least some Alchemy files used a nonzero `-sdatathreshold`. Per-file flags are expected there.

## Game code

### Three idiom markers

Three code-generation traits split the public builds into two families. The game code has one trait from the first family and two from the second, a combination no public build produces.

| | Register moves (`rd = rs`, and `rd = 0`) | Branch-likely (`beql`, `bnel`, …) | `$ra` save/restore |
|---|---|---|---|
| 2.3-991202, 2.3.3-000906, 2.4-001213 | `paddub rd,rs,$zero` | used | `sq` / `lq` |
| 3.0-011126 to 3.0.1b103 (all 14) | `daddu rd,rs,$zero` | never | `sd` / `ld` |
| **Game code** (`0x2a7270`–`0x3d8748`) | **`paddub`** (17,612) | **used** (1,789) | **`sd` / `ld`** (1,956 `sd $ra`, 0 `sq $ra`) |
| MW runtime (`0x100000`–`0x1027d0`) | `paddub` (179) | used (13) | `sd` (32) |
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
5. **Confirm Alchemy's build** once the first Alchemy functions are written: done for 3.0b52 against b38 (alch1, unify1); b50 against b52 is still open (no function yet tells them apart).
6. **ee-gcc for the Sony block** was not examined. It is low priority while that block stays assembly.

## Patched build experiment

Lane compid2 (2026-11-06) tested whether a small, documented byte patch to a public build reproduces the game's code generation. It does not. Patching the `$ra` save into 2.3-991202 brings 32 of 50 candidate functions to exact, but the other differences come from at least five separate compiler passes, and each needs code that exists only in another build. The rest of this section has the evidence.

### Where the builds decide

The addresses are virtual addresses in each `mwccps2.exe`; `.text` starts at `0x401000`, file offset `0x400`.

| Decision | 2.3-991202 | 2.4-001213 | 3.0-011126 |
|---|---|---|---|
| Callee-saved GPR save and restore (one routine, registers 31 down to 0, 16-byte slots) | `0x49f5xx`; opcode in `[esp+4]`: `sq` 0x1a5 on save, `lq` 0x1a4 on restore, for every register | `0x4a4a50`; opcode in `esi`: `sq` 0x1a9 / `lq` 0x1a8, for every register | `0x4a94xx`; register 31 takes its opcode from words `0x57ddec` (`sd` 0xc3) and `0x57df86` (`ld` 0x93), the others `sq`/`lq` |
| General register move, set in the processor setup's R5900 case | word `0x50d194` = 0x1a1 (`qmove`, `paddub`) at `0x4347ad` | word `0x572c5a` = 0x1a3 (`qmove`) at `0x4362ff` | word `0x57dc3a` = 0xab (`dmove`, `daddu`) at `0x43692f`; a separate 128-bit move word `0x57df88` = 0x1a3 |
| Code that builds `nop` instructions (`push <nop index>`) | 6 sites, no cluster | 36 sites, 25 of them in one block at `0x43dff5`–`0x43f22a` | 38 sites, the same block at `0x43f145`–`0x44037a` |

2.3-991202 also has `sd`/`ld` opcode words (`0x50d1ea`, `0x518724`), but its save routine does not read them.

The `nop` block in 2.4 and 3.0 holds the R5900 loop and hazard padding. Both builds pad short loops with `nop`s, for example `nop; bltz; nop` in `2b1f70` and the `nop` left in the delay slot of `2c36d0`'s copy loop, and the game does the same. 2.3-991202 has no such block and leaves 4-instruction `bnel` loops unpadded. In the game, only 5 of 2,160 backward branches close a loop shorter than 6 instructions, and 3 of those are 2-instruction idle loops.

The setup routines of 2.4 and 3.0 set the same R5900 feature flags (`0x572b6d`, `b70`, `b74`–`b77`, `b88`, `b8a` in 2.4, which map to `0x57db5f`, `db47`, `db49`–`db4c`, `db44`, `db5d` in 3.0). So 3.0's lack of branch-likely does not come from a processor flag. Its decision point was not found in this lane, and the result below does not depend on it, because the best base already has branch-likely.

### Patches

`tools/mwcc_patch/patch.py` holds the patches; its README lists every byte.

- `ra_sd` (2.3-991202, 2.3.3-000906, 2.4-001213): register 31 is saved with `sd` and restored with `ld`. The other registers keep `sq`/`lq`, and the slots stay 16 bytes, as in the game's frames. The patch redirects the opcode push in the save routine to 34–36 bytes of new code in the zero padding after the last function in `.text`, and raises `.text`'s VirtualSize to map it.
- `move_qmove` (3.0-011126): the R5900 setup stores `qmove` instead of `dmove` as the general move, a 2-byte change.

The patched builds give exactly what `fp.py rank --norm ra` and `--norm moves` predicted, which confirms that the opcode choice is the only thing these settings control. No further patch was added, because no remaining difference is an opcode or flag choice (see "Remaining differences").

### Candidates

50 functions:
- the 22 from the previous lane;
- 15 more game functions: jump-table switches, 31-bit bitfields, a float argument passed by address, a saved float register, slot arrays in a global struct, a retry loop, local tables of handler pointers (initialised by `ld`/`sd` or an `lq`/`sq` copy loop) called by state;
- 9 Metrowerks runtime functions: five compare wrappers, `__register_global_object`-style chaining, an initialiser-range loop, and the two exception-table number decoders;
- 2 C++ functions: three virtual calls through `$t9`, and a virtual call with an inlined reference release;
- 2 float functions: float to `short` with a 7-argument tail call, and a 64-bit divide converted to float.

The candidate C is natural C (`docs/contributing.md`). When a first spelling missed in every build, at most two other natural spellings were tried, and the best is counted. Second spellings made 2a72d0, 2a7340, 2b16c0, 2b1720, 2b1ef0, 100b20, 100bc0 and 315b30 exact. The files are in `build/tools-shared/worker_tools/compid2/gt/` (gitignored), with the 22 earlier ones in `compid1/gtest/`.

### Ranking

`-O4,p -sdatathreshold 0`, raw comparison with relocations masked and no normalisation:

| Build | Patch | Exact of 50 | Words differing |
|---|---|---:|---:|
| **2.3-991202** | **`ra_sd`** | **32** | **246** |
| 2.3.3-000906 | `ra_sd` | 22 | 402 |
| 2.4-001213 | `ra_sd` | 21 | 394 |
| 3.0-011126 | `move_qmove` | 16 | 356 |
| 2.3-991202 | none | 11 | 302 |
| 3.0-011126 | none | 11 | 407 |
| 2.4-001213 | none | 5 | 446 |
| 2.3.3-000906 | none | 5 | 454 |

On the 22 earlier functions alone, the scores are 10 for 2.3 + `ra_sd`, 7 for 2.4 + `ra_sd` and 6 for 3.0 + `move_qmove`, the same as the previous lane's normalised table.

These flag sets were tried on the patched 2.x builds over the 47 C functions: `-O3,p`, `-O4,s`, `-O2,p`, `-inline off`, `-char unsigned`, `-lang c++`, and the pragmas `opt_strength_reduction off`, `opt_lifetimes off`, `peephole off`, `alignlabel on` and `padloop on`, plus the other `opt_*` pragmas on the 22. None raises 2.3 + `ra_sd` above 30 of 47. `opt_strength_reduction off` lowers the differing words but makes no new function exact, and `-lang c++` gives 27.

37 of the 50 functions are exact under at least one build. No build gets all 37.

### Per-function results

Each cell is the number of differing words. A cause is given where 2.3 + `ra_sd` is not exact. "Compiler" means another build produces the game's code from the same C, or the difference is a pattern the C cannot control (padding `nop`s, opcode choice for the same operation).

| Function | Shape | 2.3 + `ra_sd` | 2.4 + `ra_sd` | 3.0 + `move_qmove` | Cause of the 2.3 + `ra_sd` difference |
|---|---|---:|---:|---:|---|
| `2a7270` | store two fields, call | 0 | 0 | 0 |  |
| `2a7290` | if, store, tail call | 0 | 6 | 0 |  |
| `2a72c0` | tail call | 0 | 0 | 0 |  |
| `2a72d0` | switch on 0/1 | 0 | 16 | 10 |  |
| `2a7340` | switch on 0/1 | 0 | 14 | 9 |  |
| `300eb0` | unsigned byte compare, two calls | 1 | 0 | 2 | compiler: `sltiu` where the game has `slti` (2.3 front end) |
| `303f10` | dot product | 4 | 0 | 0 | compiler: `mula.s`/`madda.s` where the game has `mul.s`, `adda.s`, `madd.s` |
| `303f40` | vector subtract | 10 | 10 | 10 | C: load and subtract order |
| `304940` | call, store | 0 | 8 | 0 |  |
| `304970` | loop over a global struct array | 15 | 16 | 11 | compiler: pointer induction variable; the game keeps base plus offset (3.0 loop optimiser) |
| `3049c0` | loop over a global struct array | 18 | 18 | 4 | compiler: as `304970` |
| `305a30` | delete then new | 0 | 0 | 18 |  |
| `305a90` | delete | 0 | 2 | 2 |  |
| `305e40` | while loop, index | 8 | 8 | 2 | compiler: `bnel` loop of 4; the game pads the loop with `nop`s and uses base plus offset |
| `305e80` | while loop, index | 11 | 4 | 2 | compiler: as `305e40` |
| `306310` | call, or-assign | 0 | 0 | 0 |  |
| `344530` | unsigned byte compare, multiply | 18 | 9 | 2 | compiler: `sltiu` and a redundant `andi` (2.3 front end) |
| `377660` | call with constants | 0 | 0 | 4 |  |
| `37d5a0` | script opcode | 7 | 7 | 7 | C: register choice and statement order |
| `38b460` | script opcode | 0 | 3 | 9 |  |
| `3a7220` | script opcode | 0 | 16 | 4 |  |
| `3d54d0` | lazy init | 11 | 11 | 13 | C: the game builds a boolean with `movz` |
| `2afaa0` | range test, jump-table switch | 49 | 31 | 0 | compiler: `sltu`, two `addi`, an `andi` per case (2.3 front end) |
| `2b04e0` | float argument by address | 0 | 9 | 8 |  |
| `2b09d0` | flag test, call | 0 | 0 | 0 |  |
| `2b16c0` | 31-bit bitfields | 0 | 0 | 10 |  |
| `2b1720` | table lookup, -1 test | 0 | 8 | 2 |  |
| `2b1ea0` | struct array in a global | 0 | 17 | 8 |  |
| `2b1ef0` | struct array in a global | 0 | 11 | 5 |  |
| `2b1f30` | two compares, boolean result | 5 | 9 | 14 | open: `bnel` where the game has `beqz`, `nop`, `b`; three spellings tried |
| `2b1f70` | retry loop around a call | 8 | 0 | 14 | compiler: no short-loop `nop` before `bltz` (2.4 has it) |
| `2b2810` | vec3 to vec4 | 7 | 9 | 10 | C: load order of the three floats |
| `2b2860` | saved float register | 0 | 0 | 8 |  |
| `2b4da0` | typed load, jump table, memcpy default | 0 | 0 | 3 |  |
| `2c7aa0` | local table of 2 handlers | 0 | 2 | 0 |  |
| `2e7d50` | local table of 3 handlers | 0 | 2 | 2 |  |
| `2c36d0` | local table of 31 handlers (copy loop) | 16 | 8 | 19 | compiler: copy loop's delay slot filled; the game keeps a `nop` (2.4 has it) |
| `100050` | runtime: compare wrapper | 0 | 0 | 0 |  |
| `100070` | runtime: compare wrapper | 0 | 0 | 0 |  |
| `100090` | runtime: compare wrapper | 0 | 0 | 0 |  |
| `1000c0` | runtime: compare wrapper | 0 | 0 | 0 |  |
| `1000e0` | runtime: compare wrapper | 0 | 0 | 0 |  |
| `100a90` | runtime: register global object | 0 | 0 | 3 |  |
| `100ac0` | runtime: call initialiser range | 12 | 20 | 19 | compiler and C: the game adds a `nop` before `bnez`; `$s0`/`$s1` swapped in every build |
| `100b20` | runtime: unsigned varint decoder | 0 | 37 | 36 |  |
| `100bc0` | runtime: signed varint decoder | 0 | 37 | 36 |  |
| `315520` | C++: three virtual calls | 0 | 0 | 0 |  |
| `315b30` | C++: virtual call, inlined release | 0 | 0 | 0 |  |
| `32c250` | float to short, 7-argument tail call | 43 | 46 | 47 | flag or C: every build calls a conversion routine where the game has `cvt.w.s` |
| `3315e0` | 64-bit divide, int to float | 3 | 0 | 3 | compiler: `ld $ra` moved into the `mtc1` gap; the game keeps `nop`s (2.4 matches) |

### Remaining differences

With 2.3-991202 + `ra_sd`, 18 functions differ. Six look like C or flag questions: 303f40, 37d5a0, 3d54d0 and 2b2810 miss by the same words in every build, 32c250's float-to-int conversion calls a routine in every build, and 2b1f30 is open. The other 12 differ for compiler reasons, in six mechanisms that live in different passes:

1. **Narrow unsigned compares** (300eb0, 344530, 2afaa0). 2.3-991202 compares a zero-extended `unsigned char` or `unsigned short` with `sltu`/`sltiu`, extends it again with `andi`, and splits a switch's bias into two `addi`. The game, 2.3.3, 2.4 and 3.0 use `slt`/`slti` with one extension and `lui`/`ori`/`add`. This is front-end or optimiser code that changed after 1999-12.
2. **Float multiply-add selection** (303f10). 2.3-991202 emits `mula.s`/`madda.s`; the game and every later build emit `mul.s`, `mul.s`, `adda.s`, `madd.s`.
3. **Loop induction variables** (304970, 3049c0, 305e40, 305e80). 2.x advances a pointer; the game and 3.0 keep a byte offset and add the base inside the loop. No `opt_*` pragma changes it. Of the builds tested only PS2 3.0-011126 has it; GameCube builds through 2.6 (compiler 2.4.7) still walk a pointer at `-O4,p`, so it is target-specific or the two lines diverged (below). log: gcevid1
4. **R5900 loop padding** (305e40, 305e80, 2b1f70, 2c36d0, 100ac0). The game pads short loops with `nop`s and does not fill a loop branch's delay slot; 2.3-991202 has no code for this (see "Where the builds decide"). 2.4 pads like the game in 2b1f70, 2c36d0 and 305e80 (its jump into a `while` test lands after the padding `nop`, as the game's does, where 3.0's lands on it). But 2.4 adds a trailing `nop` in 100ac0 that the game does not have.
5. **Hazard scheduling in the epilogue** (3315e0). 2.3-991202 moves `ld $ra` into the gap after `mtc1`. The game and 2.4 leave `nop`s there.
6. **Forward branch-likely choice** (2b1f30, open). 2.3-991202 uses `bnel` where the game has `beqz`, `nop`, `b`. Three spellings were tried and none matches in any build, so this may still be the C.
29. **Short destructor flag** (1005f0, 101370; CodeWarrior runtime). A class's deleting destructor tests its hidden flag as a 16-bit value: the original re-extends it with `dsll32`/`dsra32` before the `blez`. The project's 2.3 build compiles the flag as an `int` (`blez a1` straight away), two words short. 2.3.3-000906 re-extends like the original (and swaps one delay slot). This keeps the class form of `std::bad_alloc`'s and `std::bad_exception`'s destructors from linking; they stay guarded with the written-out body (log: cwrt2). log: cwrt3
30. **Exception-specification landing pad** (1004f0, 100590, 100660; runtime; log: cwrt2, cwrt3). With a `throw()` or `throw(std::bad_alloc)` specification, the original keeps the pad between the call and the epilogue (a `b` over it with `move sp,fp` in its slot, the pad, a second `move sp,fp`). The project's 2.3 build puts the pad after the epilogue at `-O4,p` and `-O4,s`. 2.3.3-000906 gives the original's layout exactly. This blocks `operator delete`, `func_00100590` and `operator new` (`__nw__FUi`).

Both 7 and 8 come from the runtime (`0x100000`-`0x1027d0`), which 2.3.3-000906 compiles like the original on these points while it saves `$ra` with `sq`; the runtime's compiler sits between 2.3-991202 and 2.3.3.

Mechanisms 1, 2, 4 and 5 are present in 2.3.3, 2.4 and 3.0, and 3 only in 3.0. The other bases are further away. 2.3.3-000906 + `ra_sd` scores like 2.4 (22 of 50) and has the same exact set apart from 38b460:
- **2.4-001213 + `ra_sd`** misses 15 functions that 2.3 gets.
  - Its if/else block order differs from 2.3-991202, 3.0 and the game. It inverts the test and drops the branch-over: 2a7290, 2a72d0, 2a7340, 2b1720.
  - It fills delay slots differently. It copies an instruction into a branch's delay slot where the game moves it, or leaves a `nop` where the game hoists one: 304940, 305a90, 3a7220, 2b1ea0, 2b1ef0, 100b20, 100bc0.
  - It schedules `sd $ra` after the argument moves and `lui` (2b04e0, 2c7aa0, 2e7d50), and it allocates registers differently in 38b460.
- **3.0-011126 + `move_qmove`** misses 18 functions that 2.3 gets. Its differences from the game:
  - It schedules `lui $at` before `sd $ra` and puts constants ahead of loads (305a90, 377660, 38b460, 3a7220, and in 300eb0 and 344530).
  - It never uses branch-likely (305a30).
  - It also differs in delay-slot filling and in the decoders (100b20, 100bc0: 36 words each).

### The call

**No.** No small patch set reproduces the game's compiler. Confidence is high.

The two settings that are opcode choices, the `$ra` width and the move opcode, are patchable, and patching them adds nothing that the normalised comparison had not already shown. Every other difference is an algorithm: the front end's handling of narrow unsigned values, instruction selection for multiply-add, the loop optimiser's induction variables, the R5900 padding pass (about 5 KB of x86 in 2.4), and scheduling around FPU hazards. Each would mean moving code between builds whose internal layouts differ, which is a compiler port, not a patch.

The differences also reach the common case. 859 of the game's 3,242 functions (26%) contain a loop, and every loop function in the sample missed under 2.3 + `ra_sd` (7 of 7).

The pattern fits a mainline build from between 2.3-991202 and 3.0, the announced 2.5 of 2001-01 being the obvious candidate. That build would share the scheduler, block order and delay-slot filling of 2.3-991202 (which 3.0 kept in part); the front-end, multiply-add and R5900 padding changes that also appear in 2.3.3 and 2.4; and 3.0's `$ra` save and loop optimiser, but not 3.0's `daddu` moves, scheduling changes or branch-likely removal. 2.3.3 and 2.4 then look like a side branch, or their block-order, prologue and delay-slot changes were later reverted: the game and 3.0 have none of them, although 2.3.3 already had the front-end, multiply-add and padding changes by 2000-09. This lineage is an inference with medium confidence. It does not change the call.

### Next steps

1. **Keep looking for a 2001 build** (CodeWarrior PS2 2.5 or a 2.4 or 2.5 update), as in step 1 of "Open questions". This is the only route to matching the loop and unsigned-compare functions.
2. **If none turns up, the owner decides** whether to use 2.3-991202 + `ra_sd` for the game code anyway. It matched 32 of 50 sampled functions byte for byte. Functions with loops or narrow unsigned compares would stay `NonMatching` (functionally equivalent and checked). That is likely a third or more of the game. Any such use needs the owner's ruling on a modified compiler.
3. Write candidates for longer game functions (the sample is mostly under 60 instructions) before relying on the per-mechanism counts. The call does not depend on them.

## Allocator facts (dumps1)

Dumps of `2.3-991202-ra_sd` and `3.0b52-030722` (`tools/mwdump.py`, `tools/mwdump_profiles/README.md` for layouts) show the same simplify and select code in both builds. The replay in `tools/mwdump_read.py --sim` reproduced the colouring order and every register on `func_0032E6F0` (14 nodes), `func_00332AD0` (76) and `readPad` (153).

The builds differ in the reserved registers, which set `k`, the number of registers simplify allows:

| Build | Reserved GPRs | `k` | `ra` in the volatile list |
|---|---|---|---|
| `2.3-991202-ra_sd` | `zero at k0 k1 gp sp` | 26 | yes, last |
| `2.4-001213` | `zero at k0 k1 gp sp` | 26 | yes, last |
| `3.0b52-030722` | `zero at k0 k1 gp sp ra` | 25 | no |

**The game's compiler looks like `k` = 25.** The experiment compiled all 1,415 written game functions under GDB with `ra` marked reserved in memory at each `CodeGen` entry, changing no file, and compared mnemonics and registers with the expected objects (`worker_tools/dumps1/kexp.py`):

| Change | Functions changed | Of the 950 that already agree | Newly agree |
|---|---|---|---|
| `ra` reserved (`k` = 25) | 69 | 0 | 7 |
| `ra` only taken out of the volatile list (`k` = 26) | 1 | 0 | 0 |

The 7: `script_op_var_add_range`, `msg_glyphs_add_unit`, `attrlist_add_blend_function`, `mem_set_resource_pool`, `sprite_multitex_callback`, `func_0032E6F0`, `refarray_set`, all listed as register rows in `hard-functions.md`. Changing 69 of the 465 functions that disagree and none of the 950 that agree is hard to explain if the game's `k` were 26. It also fits `ra_sd`: both separate `ra` from the other registers, and 3.0 has both. At word level, 6 of the 7 are identical to the expected object and `mem_set_resource_pool` differs in one relocated word (relocation names not compared). The byte patch `ra_reserved` ("Patches" below) now does this in the build. log: cpatch1

In `2.3-991202-ra_sd`, `k` is computed at `0x491E30` from the reserved table at `0x508798` (32 bytes per class) and read at `0x4A4865` (scheduler), `0x4A593E` (simplify) and `0x4E7CA4`. A patch would have to reserve `$ra` when the table is filled, as `0x491DF0` does for the others.

## Patches (cpatch1 and cpatch2, 2026-11-08)

Through the first two compiler patches the game and the runtime built with `2.3-991202-ra_sd-k25-ge-hl`: 2.3-991202 with `ra_sd`, `ra_reserved`, `ge_vreg` and `hilo_nops` (`tools/mwcc_patch`). Since the third (log: cpatch2, cpatch3, cpatch4) they build with `2.3-991202-ra_sd-k25-ge-hl-df-pl`, which adds two passes ported from 2.3.3 (below, "Adopted"). Counts are exact functions from objdiff, each against the build before it, with the full build byte-identical for every adopted patch:

| Patch | On top of | Gained | Changed, still missing | Lost | Adopted |
|---|---|---:|---:|---:|---|
| `ra_reserved` (cpatch1) | `ra_sd` | 9 | 76 | 0 | yes |
| `ge_vreg` (with five compares respelled) | `ra_sd`, `ra_reserved` | 23 | 270 | 0 | yes; log: cpatch2 |
| `hilo_nops` (cpatch2) | the above | 29 | 46 | 0 | yes |

Matched functions went from 6,438 before the first patch to 6,490 (log: cpatch2).

- **`ra_reserved`** (difference 28). The register setup at `0x4A90D0` marks the reserved GPRs with 2 in the table at `0x508798`. The patch adds `$ra` (byte 31), as 3.0b52's setup does at `0x4C8C4E`. That gives `k` = 25 and leaves `$ra` out of the volatile list built at `0x4A9560`, which is the dumps1 experiment made permanent. Gained: its 7 functions, `stage_lights_set_shared` and `script_op_selected_hit`.
  - The value 2 (3.0's) also keeps `$ra` out of the scheduler's register-pressure counts (`0x4A4A22`); the dumps1 experiment used 1. Built the value-1 variant on top of all four patches: every game unit compiles to the same bytes with either value, and the objdiff report is identical (log: cpatch2). The build keeps 2.
- **`ge_vreg`** (difference 9). 2.3 lowers a branch on `x >= y` to a `bge` pseudo-instruction (0x3D0 to 0x3D6) that a later pass splits through `$at` (`0x4A1C82`). 2.3.3 emits `slt`, `sltu` or `slti` into a new virtual register and branches on that (its case at `0x496CC4`, helpers `0x489470`, `0x489290`, `0x4892E0`). The patch rewrites 2.3's case at `0x494914` the same way with 2.3's own emitters and its existing constant helper `0x487550`, whose 32-bit fallback it also changes. On test files it gives 2.3.3's registers for every `<`, `<=`, `>`, `>=` form tried, with constants and variables, signed and unsigned.
  - On that rule `$at` comes from `x > K-1`, so five functions that spelled `>=` where the game has `$at` were respelled with it (ruling in `contributing.md`): `board_cell_index` (`x > w - 1`), `refarray_set` (`array->count <= index`), `script_op_list_window_height` (`count > 3`), `actor_set_level` (`level > 9`) and `ai_crit12_score` (`v > 3`). All five stay exact. The inline `UnkGridBoard_index` keeps `w - 1 < x`.
- **`hilo_nops`** (difference 8). The hazard pass (2.3 at `0x4A75A0`, 2.3.3 around `0x4A9F90`) counts `nop` slots for each instruction from flag bits in the opcode table (2.3 at `0x50D246`, 2.3.3 at `0x54952A`, 0x2A bytes per opcode). Read at run time under GDB with two scripts in that lane's scratch (log: cpatch2):

  | Opcodes | 2.3 flags | 2.3.3 flags |
  |---|---|---|
  | `mult`, `multu`, `div`, `divu` | 0x40003 | 0x20003 |
  | `mthi`, `mtlo` | 0x40002 | 0x20002 |
  | `mfhi`, `mflo` | 0x20000 | 0x10000 |

  2.3.3 renumbered the bits and turned the rule round. 2.3 gives two slots to `mfhi`/`mflo` followed by a HI/LO write (0x20000, then 0x40000 in the next instruction, the one after it or the next block's first). 2.3.3 gives them to a HI/LO write followed by `mfhi`/`mflo` (0x20000, then 0x10000 in its numbering, at `0x4AA071`), which puts the `nop`s between `div` and `mflo` that the game has. Its other rule there (0x80000, then 0x40000) matches no opcode, so it adds nothing. The patch swaps the two masks in 2.3's four tests (`0x4A76D0`, `0x4A76E6`, `0x4A7705`, `0x4A772E`); no cave. On the test file the result is 2.3.3's code apart from `ra_sd` (log: cpatch1).
- **Writing a patch.** Windows may load the compiler at another base (it has base relocations; the first `ra_reserved` build crashed on an absolute address in its cave). Caves therefore use only relative calls and jumps, find data relative to themselves, and no patch site may hold a relocated word. The caves sit in the zero bytes after the last function (`0x4E9926` to `0x4E9A00`); the three in use end at `0x4E99B2`.

### Differences 1, 4, 5 and 21 (cpatch3, 2026-11-08)

None of the four is a small byte patch, so none was added. The opcode tables first: with `optab.py`'s name lookup fixed (the mnemonic pointer is the word 26 bytes before the flag word; the old scan took the operand format string or the next entry's name, and skipped names shorter than three bytes), the flag words of 2.3-991202 and 2.3.3-000906 differ only in the HI/LO bits that `hilo_nops` already handles and in `sqrt.s` (0x100 in 2.3, 0x10 in 2.3.3). Over whole entries, the only other change near these differences is `mtc1`'s registration dword (`0x89000000` in 2.3, `0x89004000` in 2.3.3, the fifth argument of the registration call at `0x489C73`). A trial patch of that immediate changed no output on the test files or on `camera_state_follow_saved_marker`, so it was dropped; that field feeds the object-code emitters (`0x4E5xxx`), not the scheduler.

The `nop`s come from two passes that 2.3.3 has and 2.3 lacks. 2.3.3's backend runs them between conditional-move optimisation and block optimisation (`0x435D15` to `0x435D4A`), each behind a pragma whose flag byte is `0x557BA1` plus its id in the pragma table (`padloop` 0x34, `dividefix` 0x35, `usefloatacc` 0x36). 2.3's pass sequence (`0x4340F5` to `0x434121`) has neither call and its pragma table has no such names. With `#pragma dividefix off` and `#pragma padloop off`, 2.3.3 gives 2.3's code on the test file except for one scheduling choice (below).

- **`dividefix`** (differences 5 and most of 21). The driver at `0x4A8E60` walks the blocks (list head `0x556F58`, previous block kept in `0x541228`) and calls `0x4A8D50` for each non-empty block without flag 0x4000 at `+0x2E`. That routine looks for `div.s`, `sqrt.s`, `rsqrt.s` and their pseudo-ops (2.3.3 indices 0xF2, 0x33D, 0x100, 0x351, 0x124). Before one it puts a `nop` if the previous instruction is `sync.p` (0xDE). After one, in a block whose successor has bit 0 set at `+0xC`, it adds `nop`s until more than three instructions follow it. In a block that falls through from the previous one, it adds `nop`s before it until it is at least the third instruction. The `nop` (0xBA) is made by `0x4936E0` and inserted by `0x493AA0` or `0x493AE0`. This explains `div.s; nop; ld $ra; jr $ra` in `getTime__10TimedTrackFv`, `getTime__9AnimTrackFv` and `trackball_normalize_quat` (difference 5: 2.3 has `ld $ra` in the gap after `mtc1` and nothing after the `div.s`), and `div.s` never sitting in a call's or return's delay slot (`div.s; j; nop` where 2.3 has `j; div.s`). The `nop` after `mtc1` in `camera_state_follow_saved_marker` is not reproduced by 2.3.3 (2.4 gives it, with other registers), so that row of difference 21 is still open.
- **`padloop`** (part of difference 4). `0x4A8FC0` calls `0x4A8EA0` for every loop in the loop list (`0x556FC8`, iterated by `0x4EC3A0`). For a loop of at most six instructions, counted over its blocks, it inserts `nop`s before the loop branch until there are seven; the branch's delay slot stays empty. That is the short-loop padding of the R5900 short-loop erratum. Difference 4 as `struct_diag` detects it also takes in `nop`s in long loops that neither 2.3.3 nor 2.4 gives (`board_show`: a `nop` after a `jal` and its slot inside a 30-instruction loop), so not every function it lists would gain.
- **Difference 1** (narrow unsigned compares). 2.3.3 applies the integer promotions to a `u8` or `u16` operand of a relational operator: it compares with `slt`/`slti` and re-extends a parameter first (`andi 0xFF`, `andi 0xFFFF`, or `dsll32`/`dsra32` for `s8`), where 2.3 compares the narrow value unsigned (`sltu`/`sltiu`) on the register as it is. A load (`lbu`) gets no extra extension. This is decided in the front end, before the backend's compare lowering at `0x494914`, which only reads the operand type's signedness. The first search did not find the site in its time; the second did (below) (log: cpatch3, kd1study).

**The rule (kd1study, 2026-11-09).** Probes compiled with both builds (`-O4,p`, and `-O0` to rule out the optimiser) show what 2.3-991202 does that 2.3.3 does not. For a relational (`<`, `<=`, `>`, `>=`) or equality (`==`, `!=`) operator, 2.3 skips the integer promotions when both operands already have the same integral type narrower than `int`, or when one has such a type and the other is an integer constant that fits in it. The compare then keeps that type: `u8`/`u16` give `sltu`/`sltiu`, `s8`/`s16` give `slt`/`slti`, with no re-extension of a parameter in either case. 2.3.3 always promotes both operands to `int`, which puts an extension on a parameter (`andi`, or `dsll32`/`dsra32`) and gives `slt`/`slti`. In every other case both builds already agree:

| Operands | 2.3-991202 | 2.3.3-000906 |
|---|---|---|
| `u8 < 10`, `u8 > 10` (parameter) | `sltiu a0,10` | `andi 0xFF`, `slti` |
| `u8 <= u8`, `u16 < u16` (parameters) | `sltu` | two `andi`, `slt` |
| `u8 == 10` | `xori a0,10` | `andi 0xFF`, `xori` |
| `s8 < 10` | `slti a0,10` | `dsll32`/`dsra32`, `slti` |
| `lbu` value `< 10` | `sltiu` | `slti` |
| `(int)u8 < 10`, `u8 < 300`, `u8 < -1` | `andi`, `slti` | the same |
| `u8 < s8`, `u8 < u16`, `u8 + 1 < 10` | promoted, `slt`/`slti` | the same |
| `unsigned int < 10` | `sltiu` | the same |

The explicit cast row matters twice. 2.3 only drops promotions it would add itself (a written `(int)` keeps the compare signed), so the choice is made where the relational node is built, from the operands' types before promotion; and a scratch copy of a unit with `(s32)` written on the narrow operands is an exact model of 2.3.3's tree that our compiler can build. The difference is the same at `-O0` (2.3: no `andi` before `sltiu`; 2.3.3: `andi`, `slti`), so it is in the front end's tree, not the optimiser (IRO) or code selection.

**Where.** The six relational and equality builders call `0x46C330` (2.3; ENode kind at +0, `rtype` at +0xA) to convert their two operands. After resolving enum types it tries four shortcuts before the usual arithmetic conversion at `0x46C5B0` (`call 0x4B74C0`): the same `rtype` on both sides is kept; the same size and signedness (`0x42DD70`) gives the right operand the left's type; an integer constant (kind 0x32) on either side that survives a round trip through the other operand's type (`0x459D90` twice, `0x4B3820`) is retyped to it. Each shortcut returns without promoting. 2.3.3's twin `0x46E270` has the same enum step and then calls its conversion `0x4BA5B0` directly; the shortcuts (2.3 `0x46C3EA`-`0x46C5AF`) are gone. Found by logging the callers of the unsigned-type test `0x45B560`/`0x42DD70` under GDB: 8 calls in 2.3 for `u8 a; a < 10`, 4 in 2.3.3.

**Trial patch.** `jmp 0x46C5B0; nop` over the 6 bytes at `0x46C3EA` (`8b4e0a8b470a` to `e9c101000090`, file offset `0x6B7EA` in the project's game compiler) gives 2.3.3's compares on every probe. A scratch copy (not adopted) compiles 7 of 21 known-difference-1 functions checked to the original (`snd_cmd_loaded_song_volume`, `snd_cmd_loaded_song`, `snd_cmd_song_ramp`, `snd_cmd_wait_ramp`, `actor_element_variant_id_pct`, `script_op_song_set_volume`, `script_op_song_pause_stop`) and 3 more to their padding `nop` (`script_op_cam_anim_play_table`, `script_op_jump_if_pick_count_below_max`, `script_op_exp_level_up`). Eight get closer and three get worse (`script_op_actor_clear_effects`, `script_op_list_sort_key_step`, `script_op_actor_set_next`), their C having been fitted to 2.3. Over the ten units compiled, 16 functions become equal to the original and 4 linked ones stop matching (`battle_obj_set_flags`'s `s8` parameter tested `< 0` is re-extended, `script_op_slot_jump_on_confirm`'s `u16` gets an `andi` before `!= 0xFFFF`, `script_op_actor_set_remove_side`, `script_op_jump_if_first_player_turn`). Adoption is the owner's call and needs a full scoring build with no exact function lost; details in log: kd1study. log: kd1study

**Why these are not byte patches.** `dividefix` is about 0x150 bytes of code (`0x4A8D50` to `0x4A8E9B`) and `padloop` about 0x120 (`0x4A8EA0` to `0x4A8FCB`). Each calls three or four compiler helpers and reads two globals. Porting them means finding 2.3's equivalents of those helpers, globals and opcode indices, writing about 0x270 bytes of position-independent code, and adding a call in 2.3's pass sequence. The free space after `.text` holds 0x4E bytes after the three caves in use. The code would need a new section or the space of a routine that never runs (the IR dump at `0x49D990`, for example). That is a compiler port, not a patch, and needs the owner's approval first.

**The port, tried first as an experiment.** `tools/mwcc_patch/port_passes.py` builds it. It reads 2.3.3's two routines from the user's own 2.3.3 binary and copies them into a new code section `.cpat` after `.reloc` (RVA `0x155000`, 0x400 bytes; `NumberOfSections` and `SizeOfImage` updated). Their calls are retargeted to 2.3's twins, found by byte comparison: new instruction `0x4914C0`, insert before `0x491880`, insert after `0x4918C0`, branch target `0x493B50`, loop iterator `0x4E85A0`, block list head `0x50C1B8`. Their opcode immediates are mapped to 2.3's indices, and dividefix's absolute read of the previous block becomes a stack argument. Two new position-independent drivers run them, reached by retargeting the `call 0x4A6E20` at `0x43410C` in 2.3's pass sequence. That is where 2.3.3 runs them, just before that function's twin `0x4A96D0`. padloop keeps 2.3.3's guard on the pass sequence's byte argument (`[esp+0x30]`). Without it the asm-function compiles of the full build crash. Scored the same way as the earlier patches, against the build at `c7b05c6` (log: cpatch3, cbase24):

| On top of `2.3-991202-ra_sd-k25-ge-hl` | Exact, all units | Gained | Lost | Written game functions changed, still missing (better, worse) | Full build |
|---|---:|---:|---:|---:|---|
| dividefix | 6,554 to 6,561 | 7 | 0 | 48 (28, 20) | byte-identical |
| dividefix + padloop | 6,554 to 6,565 | 11 | 0 | 82 (52, 30) | byte-identical |

Gained: `script_op_camera_set_fov`, `script_op_actor_set_speed`, `script_op_menu_cell_from_leader`, `cell_pos_from_world`, `getTime__10TimedTrackFv`, `getTime__9AnimTrackFv` and `script_op_target_turn` by dividefix, and with padloop `layer2d_unit_scroll_u`, `layer2d_unit_scroll_v`, `layer2d_scroll_clamp` and `mem_copy_to_iop`, all four with a loop (loop functions exact: 18 to 22). On the test file the result is 2.3.3's code apart from `ra_sd`, one trailing `nop` after a padded loop and one `slt`/`nop` order in another. Output hashes: dividefix `8dd9baccbb75c994c563d98018feccfe674fd1ae9370a1e4a3d9c80ea15813c0`, both `47f4e061cd009bd0d09efa2852ef5b70022feffdf9e4ca88d1da0f5656190337`. Each was run once alone before the scoring builds and exited without a window. Adopting it would mean a new section with about 0x270 bytes of 2.3.3's code, which is more than the patches approved so far, so it was the owner's call. The script needs `capstone`; it ran with the system Python, and the project venv has had it since the next patch (log: cpatch3, cpatch4).

**Adopted (cpatch4, 2026-11-08).** The owner adopted the port with both passes. The game and the runtime now build with `2.3-991202-ra_sd-k25-ge-hl-df-pl` (SHA-256 `47f4e061cd009bd0d09efa2852ef5b70022feffdf9e4ca88d1da0f5656190337`), made by `tools/download_tools.py`: `patch.py` gives `2.3-991202-ra_sd-k25-ge-hl`, then `port_passes.py` adds `dividefix` and `padloop` from the 2.3.3-000906 build that the same script installs from decomp.me (the venv now has `capstone`). The three game units with their own line in `config/cflags.txt` moved too; without that, `game_317E20`'s three loop functions stay at 97-98%. Against the build at `32769ad`: exact functions 6,919 to 6,930, the same 11 gained as measured, none lost, 63 non-exact functions better and 30 worse, and the full build byte-identical (log: cpatch3). All 11 were linked. The gate fingerprints of 27 reviewed findings moved with the new code, two equiv findings pass now, and `actor_add_cell_bonus` (99.5%, its two argument copies in the other order) got a defuse entry.

**Still a scheduler difference.** With both passes off, 2.3.3 and 2.3 still differ on `return get() * 3.0f;`: 2.3 puts the `$ra` restore in the gap between `mtc1` and `mul.s`, while 2.3.3 restores `$ra` before the `lui`/`mtc1` and leaves a `nop`. With `add.s` in place of `mul.s` both builds restore `$ra` first. The difference is in the list scheduler's priorities, not in a flag.

## Inline settings (compid3)

Every game C unit (26 files, 1,454 functions in their objdiff objects, 441 exact at `37098ac`) was built with the region flags plus one inline setting, scored with objdiff and linked (scripts in that lane's scratch, among them `inline_probe.py`). The CW runtime has no C yet, so it is not in the count. "Same objects" means every linked game object was byte-identical to the default build's. log: compid3

| Setting (added to the region flags) | Exact | Gained | Lost | Byte-identical |
|---|---|---|---|---|
| none (the default), `-inline on`, `smart`, `noauto`, `level=0` | 441 | 0 | 0 | yes (same objects) |
| `-inline level=2` to `level=8` (each tried) | 441 | 0 | 0 | yes (same objects) |
| `-inline level=1` | 413 | 0 | 28 | no (link fails) |
| `-inline auto` (and `all`) | 422 | 0 | 19 | no |
| `-inline deferred` | 438 | 0 | 3 | no (every object differs: function order) |
| `-inline auto,deferred` | 396 | 0 | 45 | no |
| `-inline off` | 385 | 0 | 56 | no (link fails) |
| `-O4,s` instead of `-O4,p` | 435 | 0 | 6 | no |
| `-O3,p` instead of `-O4,p` | 441 | 0 | 0 | yes (same objects) |

- No setting gains a function. No unit gains under any setting either, so no per-file switch has evidence.
- `level=2` to `level=8` change nothing in the current C: no function in it inlines more than two levels deep, and the default's heuristic gives the same result at those depths. The default is not a fixed level. In the model of the Alchemy life cycle (log: game2), the default, `level=2` and `level=3` give three different sets of out-of-line calls, and only `level=4` (or more) inlines the chain as the game does (`instantiateVtable__21ssExBlendFunctionAttrFv`, `instantiateVtable__19ssBlendFunctionAttrFv` exact but for names) (log: game2). log: game2
- `level=1` loses 28, two of them in `game_31DE60` itself (`scene_draw_command`, `scene_new_vertex_array`: an `igRef` destructor calling the inline `release` is already two levels deep).
- `-inline auto` loses 19 (8 in `game_340C20`, 7 in `game_3D4F40`). It brings `clip_unlock` (34.7 to 87.0) and `actor_resolve_code` (47.3 to 86.2) close by inlining `clip_tick` and `actor_find_by_owner`, the callees their rows already name; this is the inline-after-use pattern, not a flag.

**Recursion inlined once (`colornode_get_color`).** A natural source (an `inline` recursive member with an empty inline constructor on its local; log: compid3) gives the game's call shape (one inner constructor call, one recursive call, the constructor's out-of-line copy after the function) only with `-inline level=1`, with or without `auto` or `deferred`. Under 2.3, 2.4-001213 and 3.0b52 alike, `level=N` inlines the recursion N times and calls the constructor only in the innermost copy; the default inlines the recursion once and the constructor everywhere; without `inline`, only `auto` inlines it. With `level=1` the remaining difference is the multiply scheduling and the `nop`s before `mfhi` (the difference; log: game3). Since `level=1` breaks the same unit's two-level `igRef` chains and the chains need four levels, no 2.3 setting gives both: the game's compiler inlined a recursive call once without inlining into the copy (log: game2). A compiler difference.

**Byte-struct copy order.** No setting above changes the order in `colornode_set_color` and `colornode4_set_color`: 2.3 loads bytes 0..3 into `a2, a1, a0, v1`, the game bytes 3..0 into the same registers. A standalone probe (`pcopy.cpp`) gives the same under `-O1` to `-O4,p`/`,s` with every inline setting; 2.3.3-000906 matches 2.3, and 2.4-001213 and 3.0-011126 copy byte by byte through `v1`. A compiler difference.

**Recommendation.** Keep the default. Every setting that differs in output loses functions; the ones that don't (`level=2` to `level=8`, `-O3,p`) are indistinguishable from the default on today's code. `-inline level=4` is the only setting with positive evidence (the chains, and Alchemy's `alchemy_18D5C0` uses it; log: game2) and is free today: switch the game region to it when `game_340C20`'s chain functions are written and exact with it.

## What other builds show (gcevid1, 2026-11-08)

The same C compiled on three PS2 builds and five GameCube builds, compared with the game by shape: loop form, unroll factor, inline depth, store order. GameCube builds report their compiler version with `-version`: GC 1.2.5n is 2.3.3, GC 1.3 and 1.3.2 are 2.4.2, GC 2.0 to 2.6 are 2.4.7.

| Difference | 2.3-ra_sd | 2.4-001213 | 3.0-011126 | GC 1.2.5n | GC 1.3 to 2.6 |
|---|---|---|---|---|---|
| 3, base plus byte offset in a loop | no | no | **game** | no | no |
| 13, 17, recursion depths | not at one setting; `layer2d_unit_world_matrix` with depth 5, `layer2d_unit_changed` never | **game** with `inline_bottom_up on` | **game** with `inline_bottom_up on` | no | **game** at `inline_max_size(256)` |
| 16, unrolling | no unroller | by 2; by 8 with `opt_unroll_count 8` | **game** by default | other limits | other limits |
| 7, inline `cvt.w.s` | no switch | **game** with `fast_fptosi on` | **game** with `fast_fptosi on` | PowerPC | PowerPC |
| 14, 26, 27 | no | no | no | no | no (27 can't be compared on PowerPC) |

- **The inliner.** `inline_bottom_up` and `inline_max_size` are in PS2 2.4 and 3.0, off by default, and on by default in GC 1.3 and later. PS2 2.3, 2.3.3 and GC 1.2.5n don't have them. On PS2, the size pragmas do nothing unless bottom-up is on, and the default size limit already gives the game's depths. No fixed depth gives all three of the game's functions at one setting; a size limit does.
- **The lineage.** The game's build sits between 2.4-001213 and 3.0-011126 with the bottom-up inliner on, and keeps a 2.4-like delay-slot fill alongside 3.0's loop induction. Medium confidence. A build that has bottom-up on by default, unrolls by 8 and uses base-plus-offset loops is the game's compiler or close to it, so that is the quick test for any 2.4 update or 2.5 that turns up.
- **No patch for the inliner or the unroller.** Neither is in the 2.3-991202 binary (no strings for either); adding them would be a compiler port.
- **Compare register (difference 9).** `x >= K` gives `$at` on 2.3-991202, and `$v0` on 2.3.3-000906 through 3.0b52, where `x > K-1` gives `$at`. The game has the later rule: before `bnez`, 1,038 general registers against 169 `$at`; before `beqz`, 868 `$at` against 24 general. Unlike the inliner, the rule is already in 2.3.3, so a small patch may be possible; adopting one is the owner's decision. log: levers1
- **Whole-game scores** on the 1,415 written game functions at the time, relocations masked, moves and `$ra` width normalised, with C spelled for 2.3, so biased towards it. Under 2.3 every written function with a loop misses.

| Build | Exact | Exact with a loop (of 211) |
|---|---:|---:|
| 2.3-ra_sd | 928 | 0 |
| 2.4-001213 | 717 | 5 |
| 2.4-001213, `conditional_move off` | 810 | 7 |
| 3.0-011126 | 536 | 1 |

A sweep of every pragma on 2.4 (108 names) and 3.0 (111 names) found only `conditional_move off` on 2.4 worth more than 3 exact. 3.0 has no branch-likely (the game has 1,789), and 233 of 2.3's exact functions come out only reordered on it, so it isn't a usable base. `conditional_move off` on 2.3 loses 21.

Open: which build first has bottom-up on by default (3.0.1-020123, 3.0.3-020716, 3.0b38 and 3.0b50 have the pragma strings and weren't run), and whether Alchemy's `-inline level=8` ruling is really bottom-up.

## 2.4 base (cbase24, 2026-11-08)

The question was whether 2.4-001213, patched as far as it needs, would be a better base than `2.3-991202-ra_sd-k25-ge-hl`. It is not. Every game unit was built with the region flags on each candidate, through the normal objdiff objects (C written for the current compiler, so the comparison favours it), and compared function by function with the build at `229133b`. Counts cover the 2,219 written game functions (exact ones and those behind `NON_MATCHING`); 318 of them have a loop (a branch back inside the function in the original).

| Compiler | Exact | Gained | Lost | Changed, still missing | Exact with a loop (gained, lost) |
|---|---:|---:|---:|---:|---|
| `2.3-991202-ra_sd-k25-ge-hl` (the build) | 1,517 | | | | 18 |
| 2.4 + `ra_sd` | 1,061 | 22 | 478 | 615 | 13 (6, 11) |
| 2.4 + `ra_sd`, `conditional_move off` | 1,223 | 42 | 336 | 564 | 18 (11, 11) |
| 2.4 + `ra_sd` + `ra_reserved`, `conditional_move off` | 1,226 | 43 | 334 | 558 | 18 (11, 11) |
| the same with `fast_fptosi on`, `inline_bottom_up on`, `opt_unroll_count 8` | 1,228 | 45 | 334 | 560 | 18 (11, 11) |

The pragmas were given through `-prefix`, not written into any source. No 2.4 build links byte-identical. With 2.4 + `ra_sd` alone, four units don't build because `tools/cc.py` finds a `.rodata` object with no address in the original (`game_2F5850`, `game_309F50`, `game_36DCC0`, `game_36EB00`); with `conditional_move off` they build again.

**What 2.4 needs.** `ra_sd` exists. `ra_reserved` is ported (`tools/mwcc_patch`, 2.4's table at `0x5629b8`): 3 gained and none lost against 2.4 + `ra_sd`. `ge_vreg` and `hilo_nops` aren't needed, since 2.4 already has 2.3.3's rules; no lost function shows difference 8 or 9. `conditional_move off` would need its default changed in the binary, which wasn't done because the numbers above settle the question without it. The losses on the best 2.4 build, classified by `tools/struct_diag.py`:

| Kind | Lost |
|---|---:|
| order inside blocks only | 234 |
| blocks and control flow | 37 |
| memory or load order | 18 |
| delay slot | 6 |
| extensions | 6 |
| opcodes | 10 |
| other (constants, counts, copies, frame, `nop`s, registers, re-read, known differences with order) | 21 |
| not classified | 2 |

The 234 are 2.4's list scheduler. Where 2.3 (and the game) keep a store or a register save first and the ALU work after it, 2.4 moves the chain that feeds a later use (a delay slot, a call argument) ahead of it: `trackball_press` (`li $v1, 1` before the last `sw`), `memfile_close` (`sll`/`addu` between the `sq` saves), `script_op_layer2d_attach_stage_entry`. 101 of the 234 also fill a delay slot with a different instruction (`scene_draw_command`: `paddub $a1` in the `jalr` slot where the game has `addiu $a2, 1`). This is the scheduler that "Patched build experiment" found 2.3.3 and 2.4 changed and the game did not; keeping 2.3's would mean moving 2.3's scheduler into 2.4, a compiler port.

**What 2.4 gains.** The 45 functions it gains over the build are mostly known differences that 2.4 doesn't have: difference 1 (narrow unsigned compares) in 14, 4 (short-loop padding) in 9, 21 (`nop`s after `mtc1`) in 5, 5 (epilogue `ld $ra`) in 3, and 2, 3 and 19 once each. 16 of them miss today on known differences alone (`script_op_song_set_volume`, `snd_cmd_loaded_song_volume`, `script_op_exp_jump_if_below_100`, `scene_prefix_textures`, `script_vars_free` and others). Differences 4, 5 and 21 are about `nop` slots, which in `hilo_nops` came down to opcode flag bits, so they may be patchable into 2.3 the same way; that is the next thing to check, not 2.4.

**The call.** Keep 2.3-991202 + the four patches. 2.4 loses 334 exact functions for 45, the loop functions don't move (18 exact on both), and the full build isn't byte-identical. Scripts: (`try.sh` builds the game units with another compiler and restores the configuration, `cmp.py` compares two reports over the written functions and loops, `tally.py` and `schedkind.py` classify the lost ones, `cc1.sh` compiles one file). log: cbase24

## Alchemy's inliner (inline1, inline2, 2026-11-08)

Alchemy's own units (the seven on 3.0b52 in `config/cflags.txt`; not the PS2 layer `alchemy_23DC20` to `alchemy_261EF0`, zlib or libpng) build with `-inline level=8,bottomup` and `-prefix config/alchemy_prefix.h`, which holds only `#pragma inline_max_size(240)`. The size limit has no command-line form; a prefix file is how a CodeWarrior project would have set it. `-prefix` gives objects byte-identical to the pragma written at the top of the unit, and ninja tracks the file through the depfile. log: inline2

The window, from every `INCLUDE_ASM` `instantiateVtable` written in the standard form (`jal` targets masked): `alchemy_1169E0` needs 220 or more for `igObjectRefArrayMetaField` and 232 or more for `igMemoryPoolInfo`, and loses `igExternalIndexedEntry` at 246 and five more at 247; `alchemy_1DDC30` loses a destructor copy below 220 and `igCamera` at 246; `alchemy_1027D0`, `alchemy_1911B0` and `alchemy_238790` give the same set at every value tried from 220 to 245 (`igTextureAttr` needs a limit; `igFileImagePng` is lost at 248). So N is 232 to 245; 240 is inside it. With the settings adopted every exact function stays exact and the image stays byte-identical. log: inline2

## 3.0b52's delay-slot filler (dslot2, 2026-11-09)

The filler (`0x4C7690`, per block, called through `0x4C7A30` between the `after-postallocation-scheduling` and `after-nop-fill` hooks) pulls a branch's fall-through head only when that block's predecessor list holds exactly one edge. The post-allocation branch optimiser (`0x4C6D60` and its per-block step `0x4C6B80`, run at `0x4371C1` just before the `after-prologue-epilogue` hook) clears every block's predecessor list after any change it makes and never rebuilds them, so one change anywhere in a function turns off every fall-through pull and every target move in it. No compiler difference is needed to explain the six open `lui $at` slots; details in log: dslot2.

## Differences 2 and 7 (cpatch5, 2026-11-09)

The owner approved (2026-11-09) porting 2.3.3's `usefloatacc` and 2.4's `fast_fptosi`. Since then (log: cpatch5) the game and the runtime build with `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa` (SHA-256 `8c1401ba290e94643eb64356e6cc5ac124561142366d7dfed5dcdc836214bcc5`, 1,178,112 bytes), made by `tools/download_tools.py` with `port_passes.py ... dividefix padloop usefloatacc fast_fptosi`. Both passes go into the `.cpat` section that the earlier port added; its size is unchanged (log: cpatch4).

- **`usefloatacc`** (difference 2). Both 2.3 and 2.3.3 fuse `mul.s` into a following `add.s` or `sub.s` in peephole handlers registered per opcode (2.3 at `0x4E77BE`, 2.3.3 at `0x4EB577`, registrar `0x49ED20` and `0x4A12F0`). 2.3.3 registers them only while `usefloatacc` is on (flag `0x557BD7`, id 0x36, on by default). Each opcode gets five small wrappers that pass three opcode indices to a core routine. In 2.3 all ten call one core, `0x4E55B0`, which fuses only when both operands of the `add.s` come from the same kind of instruction, so `a*b + c*d + e*f` becomes `mula.s`, `madda.s`, `madd.s`. 2.3.3 has that core (`0x4E9020`) and a second one, `0x4E92E0`, called by four of the wrappers. Those four pass `add.s` or `sub.s` as the operand kind: 2.3 fuses there only when both operands of the outer `add.s` come from an `add.s` (rare), while 2.3.3's head (to `0x4E93B0`) takes one operand from an `add.s` or `sub.s` and the other from a `mul.s` (0xB5), so `(p + q) + r*s` becomes `adda.s p, q; madd.s r, s`. From there on it is byte for byte the first core, whose 2.3 twin continues at `0x4E5660`. The port copies that 0xD0-byte head into `.cpat`, retargets its three calls (`0x4E73B0` to `0x4E3CD0`, `0x4E8920` to `0x4E5230`, `0x4E8A40` to `0x4E5340`) and the `mul.s` index (0xB5 to 0xB3), ends it with a `jmp 0x4E5660`, and points 2.3's four twin wrappers (`0x4E5870`, `0x4E5890`, `0x4E58D0`, `0x4E58F0`) at it. Both cores of 2.3.3 have one more test than 2.3's (`0x4E90D0` and `0x4E9390`: the second operand's field +0x38 against +0x46 and +0x54); the copied head brings it along, 2.3's own core keeps lacking it. On the test file (`dot3`, `fma4`, `fma2`, `fma3`) the output is 2.3.3's, and `dot3` is `vec3_dot`'s `mul.s`, `mul.s`, `adda.s`, `madd.s` (its arguments the other way round).
- **`fast_fptosi`** (difference 7). In 2.4 (`0x49EBC0`) the float-to-int case checks the pragma flag (`0x572B72`, id 0x22, off by default): when the source isn't double (`0x42F600`) and the result is a 32-bit int (kind 0xD, or class 2 of size 4), it emits `cvt.w.s` through `0x48A630` and `mfc1` through `0x48C810` instead of a call to `fptosi`. 2.3's seven conversion cases jump straight to the runtime-call path at `0x4997E2` (from `0x498E67`, `0x498E7C`, `0x499311`, `0x499320`, `0x49932A`, `0x49948E`, `0x49949D`). The port retargets those seven jumps to 0x70 bytes in `.cpat` that make the same test with 2.3's twins (`0x42DD70`, `0x485940` with `cvt.w.s` = 0x73, `0x487820`), copy each 0x22-byte result into the expression, and leave through 2.3's epilogue `0x4997D7`; otherwise they continue at `0x4997E2`. No 2.4 code is copied (the routine is written out in `port_passes.py`), so the build still needs only the 2.3 and 2.3.3 binaries. `int f(float x) { return (int)x; }` gives `cvt.w.s $f0,$f12; mfc1 v0,$f0` (the word 0x46006024 that `track_set_frame` starts with), as 2.4 with `fast_fptosi on` does.
- Each new executable was run once alone, with a timeout, before the builds, and exited without a window.

## Difference 1 (cpatch6, 2026-11-09)

The owner adopted (2026-11-09) the `promote_cmp` patch (log: kd1study). Since then (log: cpatch6) the game and the runtime build with `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pc` (SHA-256 `2d7b7dfbc355ffea4cbf91a2e7a509b56dd29306eb9f77944dd266c94da599e2`). `tools/download_tools.py` makes it in two steps: `patch.py` gives `2.3-991202-ra_sd-k25-ge-hl-pc` (`ra_sd`, `ra_reserved`, `ge_vreg`, `hilo_nops`, `promote_cmp`; SHA-256 `e08fc564fe94c2d4bc019de54c3bb87d12ea8a9012b11f85da6b2f9dcb6987a6`), then `port_passes.py` adds the same four passes. The result differs from the `-ff-fa` build in exactly the 6 patched bytes, and `-ff-fa` still builds to `8c1401ba...` (log: cpatch5).

- **Site and edit.** `0x46C3EA` (file offset `0x6B7EA`), `8b4e0a8b470a` (`mov ecx,[esi+0xa]; mov eax,[edi+0xa]`, the start of the shortcut block in the compare-operand conversion `0x46C330`) to `e9c101000090` (`jmp 0x46C5B0; nop`, the call of the usual arithmetic conversion `0x4B74C0`). Every relational and equality operator now promotes narrow operands as 2.3.3 does (the rule and table are in "Differences 1, 4, 5 and 21" above). The new executable was run once alone with a 30 s timeout: exit 0, no window; `int f(u8 a) { return a < 10; }` gives 2.3.3's `andi a0,0xFF; slti`.
- **Effect** (full build against the lane's start at `9e55658`): 18 functions became exact, `script_op_song_volume_ramp`, `script_op_song_set_volume`, `script_op_song_pause_stop`, `script_op_load_card_models`, `snd_cmd_loaded_song_volume`, `snd_cmd_loaded_song`, `snd_cmd_song_ramp`, `snd_cmd_wait_ramp`, `anim2d_inst_compare_id`, `anim2d_inst_compare_order`, `script_op_cam_anim_play_table`, `actor_element_variant_id_pct`, `actor_can_act`, `script_op_jump_unless_list_player`, `script_op_exp_jump_if_below_100`, `script_op_jump_if_pick_count_below_max`, `card_play_time_start`, `card_play_time_stop`; 86 more got closer and 31 worse. Eight linked functions stopped matching, their C written against 2.3's rule. Seven were re-fitted (log: cpatch6). The usual lever is an `int` local or parameter where the C had a narrow one that is only compared, or `if (x)` for `if (x != 0)`: a truth test is not a relational operator and keeps no promotion.
- **Not reproduced.** `script_op_actors_mask_cell_id` (exact under 2.3) has `andi 0xFFFF` twice on the script's id, once where it is built and once, hoisted out of the loop, for `cells[...].id == (u16)id`. With promotion the second conversion folds into the first. Real 2.3.3-000906 folds it too, for every spelling tried (`s32 id = (u16)(...)` with `(u16)id`, a `u16 id` local, the operands swapped, `& 0xFFFF` then `(u16)`, the field read into a `u16` local): only 2.3's narrow compare keeps both. So either another spelling exists or the game's compiler keeps 2.3's shortcut for two operands of one narrow type (step 1 of the rule, `0x46C3EA`-`0x46C403`) while promoting against constants. A variant that jumps from `0x46C404` instead (keeping step 1) would test that; it was not built.

## Difference 1 (cpatch7, 2026-11-09)

The `promote_cmp` lost `script_op_actors_mask_cell_id`, whose `cells[...].id == (u16)id` keeps a second `andi 0xFFFF` that only 2.3's same-type shortcut gives (log: cpatch6). Built three narrower forms of the patch (`tools/mwcc_patch/README.md`) and scored each with a full build of the branch (log: cpatch7).

- **The block's layout.** In `0x46C330`, after the enum step, the shortcuts are three tests in a row: the same `rtype` (`0x46C3EA`, returns), the same size (`+2`) and then the same signedness (`0x46C404`; a mismatch in signedness goes to `0x46C5B0`, a match retypes the left operand and returns), and an integer constant on the right (`0x46C443`) or the left (`0x46C4F3`). `0x46C404` is reached only from `0x46C3F2` and `0x46C443` only from `0x46C40C`.
- **The builders' third argument.** The six compare builders pass `0x46C330` a third argument that 2.3 never reads: `push 0` in the four relational builders (`0x472198`, `0x472388`, `0x472568`, `0x472758`) and `push 1` in `==` and `!=` (`0x472B3A`, `0x472D5A`).
- **`promote_cmp_ns`** (`-df-pl-ff-fa-pcns`, SHA-256 `29aef579a8095ea5afe7b5312ac18d478755fb75e6de046387263f3fe3cec959`): `jmp 0x46C5B0; nop` at `0x46C404` (file offset `0x6B804`, `8b51028b6802` to `e9a701000090`). Two operands of one type keep it; everything else is promoted.
- **`promote_cmp_nss`** (`-df-pl-ff-fa-pcnss`, `575c7a1eebeeb1d282ad5c368f6646b8acc544332ef797fe9f005a76cc2d36d4`): `jmp 0x46C5B0` and four `nop`s at `0x46C443` (file offset `0x6B843`, `803f320f85a7000000` to `e96801000090909090`). Only a compare against a constant is promoted (mixed types already were). Probes tell it from `-pcns` only on `char < signed char` (narrow here, promoted there); over the game the two reports are equal in every function.
- **`promote_cmp_rel`** (`-df-pl-ff-fa-pcrel`, `9fe4f5362f989b421aec9d702bdb579b367e54aa6617fdffa595a7eca37eba97`): `promote_cmp_ns`'s edit plus `jmp 0x4E99C0; nop` at `0x46C3EA`; the 22-byte cave at `0x4E99C0` (`.text` slack after `ge_vreg`'s routine) jumps to `0x46C5B0` when the third argument is 0 and otherwise runs the replaced bytes and returns to `0x46C3F0`. Relational operators always promote, as in 2.3.3; `==` and `!=` keep the same-type shortcut and promote the rest.

Each new executable was run once alone with a 30 s timeout (exit 0, no window). Probes (`-O4,p`):

| Source | 2.3 (`-ff-fa`) | `-pc`, 2.3.3 | `-pcns` | `-pcnss` | `-pcrel` |
|---|---|---|---|---|---|
| `u8 a < 10` | `sltiu` | `andi`, `slti` | `andi`, `slti` | `andi`, `slti` | `andi`, `slti` |
| `s8 a < 0` | `slt` | `dsll32`/`dsra32`, `slt` | the same as `-pc` | the same as `-pc` | the same as `-pc` |
| `u8 a == u8 b` | `xor`, `sltiu` | two `andi`, `xor` | `xor`, `sltiu` | `xor`, `sltiu` | `xor`, `sltiu` |
| `u16 field == (u16)x` | one `andi`, `xor` (operands `v0,v1`) | one `andi`, `xor` (operands `v1,v0`) | as 2.3 | as 2.3 | as 2.3 |
| `u8 a < u8 b` | `sltu` | two `andi`, `slt` | `sltu` | `sltu` | two `andi`, `slt` |
| `u8 a == 10` | `xori` | `andi`, `xori` | `andi`, `xori` | `andi`, `xori` | `andi`, `xori` |
| `char a < signed char b` | `slt` | two extensions, `slt` | two extensions, `slt` | `slt` | two extensions, `slt` |

Scores (full builds of the branch, `script_op_actors_mask_cell_id` guarded for `-pc`, `-pcns` and `-pcnss` and unguarded for `-pcrel`; objdiff reports compared with `rdiff.py`):

| | `-pc` (cpatch6) | `-pcns` | `-pcnss` | `-pcrel` |
|---|---|---|---|---|
| GATES | build OK only with `script_op_actors_mask_cell_id` guarded; gates 2/4, 44 WARN/HIT | build FAILED (link check) | build FAILED (link check) | build OK, gates 2/4 (behav_check, equiv_check failed), 44 WARN/HIT, matched 7679 -> 7680 |
| against main (`-ff-fa`): gained, lost, better, worse | 18, 1, 86, 31 | 13, 0, 66, 34 | 13, 0, 66, 34 | 18, 0, 80, 31 |
| against `-pc`: gained, lost, better, worse | | 1, 5, 5, 35 | 1, 5, 5, 35 | 1, 0, 3, 9 |
| `script_op_actors_mask_cell_id` | 94.76% | exact | exact | exact, unguarded |
| The 18 gains; log: cpatch6 | 18 | 13 | 13 | 18 |
| The 7 re-fits (and `script_op_obj_set_flags`); log: cpatch6 | all exact | all exact | all exact | all exact |

`-pcns` and `-pcnss` lose five of the gains, all relational compares of two operands of one narrow type that the game promotes: `script_op_jump_if_pick_count_below_max` (`u8 < u8`, both `lbu`), `script_op_cam_anim_play_table` (`<` of two `u16` table entries), `actor_can_act` (`u16 >= (u16)...`), `anim2d_inst_compare_id` and `anim2d_inst_compare_order` (`a->unk05 < b->unk05`) (log: cpatch6). With `script_op_actors_mask_cell_id` (`==` of two `u16`s, kept narrow) they place the line between the relational and the equality operators, which is what `-pcrel` does: it keeps every gain and loses nothing. The nine functions worse than under `-pc` (`stage_find_id`, `script_op_actor_move_pad_choice`, `battle_script_attack`, `script_op_jump_on_survivor`, `script_op_sound_play_if_loaded`, `script_op_element_relation`, `script_op_element_relation_reverse`, `script_op_hit_area_jump_value`, `card_sum_check`) are not exact under either compiler.

The branch is left on `-pcrel` with `script_op_actors_mask_cell_id` unguarded and the build byte-identical. Adopting it is the owner's call. The 44 WARN/HIT lines were not reviewed (as before, a follow-up lane does that for the chosen compiler; log: cpatch6).

## Loop invariants (hoist1, 2026-11-09)

In loops that contain a call, the game recomputes invariant expressions that every 2.x build moves out of the loop: the zero-extension of a `u8` loop bound in the loop test (`script_op_side_tile_effects`), a cell address built from `s8` locals after each call (`ai_enemy_attack_moves`), a table row address (`ai_crit16_value`). The game compiler, stock 2.3-991202, 2.3.3-000906 and 2.4-001213 all hoist them on small test files; 3.0-011126 does not, and 3.0b52-030722 hoists again. The game still hoists constants out of loops without calls (`image2d_init`, `layer2d_scroll_clamp`, `script_op_actors_mask_cell_id`), so the optimiser was not simply off. `#pragma opt_loop_invariants off` gives the game compiler the game's shape in those three functions. Over the 54 game units it helps functions with a call inside a loop (net -257 differing lines) and hurts those with call-free loops (+229), and it breaks 8 exact functions (log: hoist1). The game compiler, unlike stock 2.3, crashes when the pragma starts after a unit's first function; the crash comes in with the ported `dividefix`/`padloop` passes. A fix that fits the evidence is a check in 2.3's loop-invariant pass that skips loops containing a call, taken from 3.0-011126 the way `usefloatacc` was taken from 2.3.3 (log: cpatch5). That pass has not been located in either binary. `script_op_actor_set_next`'s reloaded `g_actor_set` is a source shape, not this difference: with the mask and the counter in one struct the game compiler gives the game's code. log: hoist1

## Loop invariants (cpatch8, 2026-11-09)

The owner approved (2026-11-09) porting 3.0-011126's handling of loop invariants. The difference is not a test for calls. Both compilers hoist in two places, and 3.0-011126 has switched off the first of them by accident.

- **The back end's pass** (2.3 `0x4a3de0`, 3.0 `0x4aca70`; dump label "After Loop Invariant", behind `opt_loop_invariants`, 2.3 flag `0x50d150`, 3.0 `0x57dbea`). Its per-loop callback (2.3 `0x4a3d30`, 3.0 `0x4ac9d0`) first calls an eligibility test (2.3 `0x4a3cc0`, 3.0 `0x4ac970`) that rejects any loop with an instruction flagged 8 (a call) or with more than 100 (3.0: 200) instructions. So neither compiler's back end moves anything out of a loop that contains a call. Skipping this pass in 2.3 (scratch copy, `je` at `0x433dc5` made a `jmp`) still hoists `a1` and `b1`.
- **The IR optimiser's motion** (IroLoop.c). `IRO_FindLoops` (2.3 `0x4c9900`, 3.0 `0x4dc670`) analyses each loop: kills (2.3 `0x4c9aa0`, 3.0 `0x4dc820`), invariance (2.3 `0x4c9b70`, 3.0 `0x4dc8e0`: bit 0x100 in the node's flags at `+2`), induction. `MoveInvarianceInAddressExpr` follows (2.3 `0x4cab10`, 3.0 `0x4deba0`), then expression collection, marking (2.3 inline at `0x4ca6f3`, 3.0 `0x4dcfe0`) and the motion itself ("Found loop invariant: %d", 2.3 `0x4ca9c6`, 3.0 `0x4dd7bf` in the second per-loop pass `0x4dd060`), which moves an expression only if its node still has bit 0x100. Skipping `IRO_FindLoops` in 2.3 (scratch copy, `0x43cbf1`) gives the game's `a1` and `b1`.
- **The difference.** 3.0-011126's `0x4deba0` ends with `call 0x4c3d20`, a whole-function flag recompute (`0x4c3bf0` per node: `and [node+2], 0xffefe683`), which clears bit 0x100 on every node. Invariance is not recomputed before the motion, so the motion never finds a candidate. Traced with GDB on `a1`: the `u8` bound's conversion node gets 0x100 in each of the four invariance runs (`0x4dc967`), loses it at `0x4c3bfd` called from `0x4deba0`, and reaches the motion with flags 0x2; in 2.3 it reaches the motion with 0x102 and is moved. A scratch 3.0-011126 with that call replaced by `nop`s hoists `a1` and `b1` like the 2.x builds. Kills, the call-kill set (2.3 `0x4b5ca0`, 3.0 `0x4cee80`) and the invariance tests are the same in both. 3.0b52 hoisting again fits a fix of this call.
- **The patch** (`loopinv_reset`, `tools/mwcc_patch/README.md`): 2.3's `0x4cab10` calls a 38-byte routine at `0x4e99d8` from its epilogue that clears bit 0x100 on every node of every block, the part of `0x4c3d20` that matters here. The new id is `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc` (SHA-256 `fc42f5feba38e7de675a6f080706040c042c36f0d8efe24b397356f114aebc85`; the intermediate `-pcrel-lc` is `f6b5012db1f71ea7499c2712ed8ef8cda32584dfbf52e8c0a2d7e31cc71c502b`), built by `tools/download_tools.py --only mwcps2`. It was run once alone with a 30 s timeout (exit 0, no window). No 3.0 code is copied.

Probes (`-O4,p`, game flags; the `p1.c` and `p4.c`; log: hoist1):

| Test | Game | `-pcrel` (before) | `-pcrel-lc` | 3.0-011126 |
|---|---|---|---|---|
| `u8` loop bound, call in the loop (`a1`) | masks in the test | hoists | masks in the test (`andi v0,s0,0xff; slt`) | masks in the test |
| address from `s8` locals used after a call (`b1`) | recomputes | hoists | recomputes after the `jal` | recomputes |
| the same without a call (`a2`, `b2`) | | hoist | `a2` hoists; `b2` hoists the sign extensions, the `mult` and address stay in the loop | hoist (unrolled) |
| 64-bit global, another global stored (`c1`) | reloads (a source shape) | hoists | hoists | hoists; log: hoist1 |
| constants in a call-free loop (`p4.c` `f1`) | hoists | hoists | hoists | hoists |
| global array base, division by 10 (`p4.c` `d1`, `e1`) | recomputes (`script_op_parts_count_by_element`) | hoists, walks a pointer | hoists the base, indexes from it in the loop | |

With the IR motion gone, the back end alone decides for call-free loops, and it left `b2`'s `mult` and address in the loop; that may be the kind of invariant the game leaves in some call-free loops (the open point, `script_op_parts_count_by_element`; log: hoist1), not checked further.

Score (full build of the branch from main `87c942b`, `ninja -j1`, gates once): build byte-identical after one re-fit; 17 functions became exact (`memfile_free`, `stage_clips_loading`, `camera_nodes_find`, `anim_find_value`, `msg_windows_update`, `layer2d_unit_set_alpha`, `layer2d_delete`, `layer2d_model_release_pending`, `layer2d_free_slot_below`, `layer2d_free_slot`, `effect_list_update`, `stage_lights_find_free`, `msg_field_element_table`, `anim2d_mgr_find_free`, `anim2d_mgr_update`, `script_op_actor_set_pop`, `script_op_actor_set_jump_if_any`), 170 got closer and 33 worse; matched 7939 -> 7956. One linked function stopped matching, `script_op_side_set_channels`: its `u8 mask` local was re-extended inside the loop once the IR motion stopped hoisting the extension; the game's code has no extension, so the local was an `int` (`s32 mask = op[1];`, exact on the first try). The 17 gains are unguarded; 44 gate entries moved (log: cpatch8).

## Open differences ranked (kdsurvey1, 2026-11-10)

A count of what still blocks guarded functions, and small probes of the loop patterns against the builds that predate the game. Main at `e31d0b0`; scores from the main checkout's `build/report.json`. 773 guarded functions are under 100% (673 of them game code). Each was matched to its `hard-functions.md` row and `gate_known.txt` reason and sorted by the difference the text cites. Rows often group several functions under one explanation, so "cited" is an upper bound. "Only" counts functions whose text cites nothing else, a rough lower bound for what one fix could make exact. A separate scan of the game's assembly counts the loop signatures directly. log: kdsurvey1

| Difference | Cited (bytes) | Only | Asm signature | Builds with the game's behaviour |
|---|---|---|---|---|
| 3, loop induction (now: strength reduction in loops with a call) | 158 (48,028) | 40 | 27 (12,048 B): `i * size` recomputed in a loop with a `jal` | none of the seven; `#pragma opt_strength_reduction off` gives it on `-pcrel-lc` |
| 4, `nop`s at loop ends (padloop is in; what is left) | 139 (48,940) | 16 | 22 with a `nop` after the loop branch's empty slot; 19 with `jal`, `nop`, `nop` in a loop (33) | 33: 3.0b38, 3.0b52, 3.0-011126 (not 2.3.3, 2.4); 33 and the slot `nop` are one pattern, loops only, and no build places it as the game does; log: cpatch11 |
| 1, narrow compares (remainder) | 130 (42,204) | 42 |  | not probed; most rows predate the `promote_cmp` patches; log: cpatch6, cpatch7 |
| 9, compare register (closed; rows not rechecked); log: cpatch2 | 83 (26,724) | 21 |  |  |
| invariants (31 closed; 32 open) | 70 (23,004) | 12 | | 32: 3.0-011126's back end (exact registers); `-pcrel` hoists with two registers swapped |
| 16, unrolling | 44 (18,576) | 17 | 8 (8+ stores in a row, constant stride) | 3.0b38, 3.0b52, 3.0.3, 3.0-011126 (full unroll of 8 stores, 16 halfwords by 8, as `anim2d_mgr_init`, `image2d_bank_init`); 2.4 unrolls by 2; 2.3, 2.3.3 never |
| 20, byte zero-extended to 64 bits | 37 (11,120) | 31 | | none: `script_op_image2d_fade_color`'s shape gives no `dsll32`/`dsrl32` on any build |
| 21, `nop` after `mtc1` | 27 (8,164) | 3 | | 2.4 (compid notes) |
| 6, forward branch-likely | 15 (5,284) | 3 | | not probed |
| 22, second pipeline (`mult1`) | 6 (1,852) | 2 | | 2.3.3 and every later build (`script_op_image2d_fade_color` probe); 2.3 none |

Probes (`p1.c` to `p5.c`, game flags, one compile at a time) (log: kdsurvey1):

- **Loops with a call** (`c1`, `stage_entries_apply_tint`'s shape). The game keeps `i` and forms `base + i * 4` each pass, the `sll` in the loop branch's slot. All seven builds strength-reduce it to a running byte offset (3.0b38/b52: a pointer). On `-pcrel-lc`, `#pragma opt_strength_reduction off` gives the game's code except one `nop`; on 3.0-011126 the same pragma gives the loop and the `nop`, but `beqz`, `nop` where the game (and 2.x) fills a `beql` slot, and `move` for `paddub`. The game does strength-reduce call-free loops (`anim2d_first_free_key`'s byte offset, `camera_nodes_find`), so the rule is "no strength reduction in a loop that contains a call", the same condition the back end's invariant pass tests (2.3 `0x4a3cc0`, instruction flag 8). No build we have does this. The IR's reduction is in the per-loop routine that also moves invariants: "Found reduction in strength" is referenced at 2.3 `0x4ca8e8` (motion `0x4ca9c6`), 3.0-011126 `0x4dd6cb` (motion `0x4dd7bf`, routine `0x4dd060`).
- **Measured on the game's units** (`srmeasure.py`: each unit compiled alone in objdiff's base mode with `-pcrel-lc`, with and without `#pragma opt_strength_reduction off` at the top, differing instruction lines per function against `build/expected`). Of the 27 functions with the assembly signature, the pragma brings `stage_entries_apply_colors` to 0 lines (from 10), `stage_entries_apply_tint` to 1 (from 11) and `stage_entries_request_anim` to 2 (from 16), both left over being the difference-33 `nop`, and `func_002ABCC0` to 2 (from 57, one `paddub` scheduled one slot later). Five got worse (`stage_update`, `stage_entry_create_parts`, `script_op_board_slot_add_cells`, `scene_draw_object_lists`, `actor_cell_rule_result`): the pragma also stops the reduction in their call-free loops, which the game keeps. Seventeen did not change: their loops are not counter loops over an array, or their C walks a pointer already, fitted to 2.3; a compiler rule would need those re-fitted to see a gain.
- **Call-free loops** (`b1`, `anim2d_first_free_key`). The game loads `stateCount` once before the loop and reloads `states` each pass. `-pcrel-lc` reloads both. 3.0-011126 gives the game's code with the game's registers; with `#pragma opt_loop_invariants off` it reloads, and its IR motion is dead (cpatch8), so the hoist is its back-end pass (`0x4aca70`). `-pcrel` (IR motion on) hoists it too, with the count and offset registers swapped. Difference 32.
- **The `nop` after a call block** (`c1` without strength reduction). 3.0b38, 3.0b52 and 3.0-011126 put a second `nop` after the call's delay slot, where `stage_entries_apply_tint` has it; 2.3.3, 2.4 and `-pcrel-lc` do not. 3.0b38/b52 also add `nop`s the game lacks (before `jr ra` in `d1`). Difference 33; the pass was not located.
- **Unrolling** (`a1`, `a2`). The 3.0 builds match the game's two shapes; the pass is 3.0's `IRO_LoopUnroller` (dump labels "Before/After IRO_LoopUnroller", absent from 2.3's strings). A port would be a whole IR pass, not a patch.
- **`new T`** (`p3.c`). 2.4 and every 3.0 build store the constructor's return value (`paddub a0,v0` after the call, 2.4's exact spelling); 2.3 and 2.3.3 keep the pointer in `s0`. The game's code already matches with the written-out form (`matching-log.md`), so this blocks nothing (log: game6).

The game's back end is still 2.x (`paddub` moves, branch-likely slot fills in `c1`), with 3.0 traits in the loop passes: 3.0-011126's IR motion (cpatch8), 3.0's unroller limits, the call-block `nop`, and the back-end load hoist. Strength reduction in call loops is the one loop trait no build shows.

## Load hoist (cpatch9, 2026-11-10)

The owner approved (2026-11-10) porting 3.0-011126's back-end invariant hoist (difference 32). Both compilers' back-end passes (2.3 `0x4a3de0`, 3.0 `0x4aca70`) run the same per-loop steps: the eligibility test (2.3 `0x4a3cc0`, 3.0 `0x4ac970`), a setup (`0x4a38d0`, `0x4ac5d0`), then for each instruction an invariance test (`0x4a3a10`, `0x4ac6f0`), a safety test (`0x4a3aa0`, `0x4ac770`) and the move (`0x4a3bc0`, `0x4ac870`), repeated until nothing moves.

- **The difference is in the invariance test's handling of loads** (instruction flags `0x20002`). 2.3 returns "not invariant" for any load through a pointer (flag `0x20`); for a load of a named object it asks `0x4a39a0` whether a store in the loop (flags `0x40004`) writes the same object, or, for a store through a pointer, whether the object can be aliased (`0x4314b0`). 3.0 has no pointer refusal: it calls `0x4ac690`, which tests the load against every store of the loop with a pairwise alias test (`0x4a5af0`) over alias records that a new step of the driver (`0x4a59e0`) attaches to each memory instruction (instruction `+0x10`; an instruction without one gets a worst-case record). So 3.0 hoists `bank->stateCount` out of `anim2d_first_free_key`'s loop and 2.3 does not. The other tests match: the safety test in both moves a pointer load only from the loop's header block (3.0 adds flag `0x100000` to the refusal mask), and both skip loops with a call.
- **The patch** (`load_hoist`, `tools/mwcc_patch/README.md`): 2.3 has no alias records, so the patch keeps the part of 3.0's rule that needs none. A pointer load is invariant when the loop contains no store. The invariance test's tail is rewritten in place (70 bytes at `0x4a3a58`, 4 at `0x4a3a08`, no cave). On every probe with a store in the loop, 3.0-011126 also left the pointer load in the loop (`st` below), so nothing the game shows needs the alias analysis yet. New id `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh` (SHA-256 `24aea228b766e64a13b3cd24327cd928378449633b68302054498f2c02297302`; intermediate `-pcrel-lc-bh` `118f4c5c2064feba2e4fffa7c4a0985137ee8bd7cd0cdf13c3bce2ad45337e49`), built by `tools/download_tools.py --only mwcps2`, run once alone with a 30 s timeout first (exit 0, no window). No 3.0 code is copied.
- **The size limit, tried and not adopted.** The eligibility test skips loops of more than 100 instructions in 2.3 and more than 200 in 3.0. `loop_limit200` (in `patch.py`, not in any id) raises 2.3's to 200. With it the build stayed byte-identical but `ai_weigh_criteria` fell from 74.67% to 64.28% (and its `gate_known` fingerprint changed) with nothing gained, so the game's compiler keeps 2.3's limit, or a loop that size differs for another reason.

Probes (`-O4,p`, game flags over the `p1.c`/`p4.c` and the `p1.c`/`p2.c`/`p4.c`; log: hoist1, kdsurvey1) (log: cpatch9):

| Test | Game | `-pcrel-lc` | `-pcrel-lc-bh` | 3.0-011126 |
|---|---|---|---|---|
| `anim2d_first_free_key`'s loop (`b1`): count through a pointer, no store, no call | `lw a1,0x48(a0)` before the loop; offset in `a2` | reloads the count each pass | as the game (`a1` count, `a2` offset) | as the game |
| the same loop with a call (`c1`) | | reloads | reloads (unchanged) | reloads |
| a store in the loop (`st`: `out[i] = s->rows[i].a`) | | reloads `count` and `rows` | reloads (unchanged) | reloads |
| `a1`, `b1` (calls in the loop), `a2`, `b2`, `c1`; `p4.c`; log: hoist1 |  |  | identical to `-pcrel-lc` |  |
| `p2.c` `b1` with `opt_strength_reduction off`; log: kdsurvey1 |  | reloads | hoists the count (`a1`) |  |

Every probe function other than the two `b1`s compiled to the same code as `-pcrel-lc`.

Score (full `-j1` build from main `d9ed5a44`, gates once): byte-identical, no exact function lost; 6 functions closer (`anim2d_first_free_key` 82.29% -> 95.83%, `file_queue_get_waiting` 90.68% -> 95.45%, 97.73% after its re-fit, `file_queue_find` 91.29% -> 96.57%, `anim_track_last_state` 91.43% -> 97.62%, `ai_crit21_score` 90.25% -> 94.48%, `ai_crit48_score` 87.16% -> 92.73%), 4 worse, all in `game_3BC880` and all register allocation after a hoist elsewhere in the function (`ai_crit22_score`, `ai_crit24_score`, `ai_crit27_score`, `ai_weigh_attack_criteria`, 1 to 2.5 points each); none became exact. `anim2d_first_free_key` and `file_queue_get_waiting` (after declaring `found` before `req`) now differ only by the `nop` after the loop branch (difference 4). Gates 4/4, 0 WARN/HIT.

## Open differences after cpatch9 (refit1, 2026-11-12)

Main `38c22907`, the lane's baseline objdiff report. 716 guarded game functions are under 100%. Each was matched to its `hard-functions.md` row and `gate_known.txt` reason, and the difference numbers the text cites were counted ("only" = the one number the row cites). Rows also cite differences by description without a number, so these are lower bounds. log: refit1

| Difference | Cited (bytes) | Only (bytes) |
|---|---|---|
| 4, `nop`s at loop ends (left-over: join `nop`) | 153 (51,256) | 31 (10,300); log: cpatch11 |
| 3, loop induction | 158 (50,204) | 43 (11,484) |
| 1, narrow compares | 72 (24,340) | 26 (8,548) |
| 9, compare register (closed) | 45 (12,084) | 17 (3,432) |
| 28 | 32 (10,176) | 20 (5,576) |
| 20, byte zero-extended to 64 bits | 29 (8,012) | 26 (7,220) |
| 21, `nop` after `mtc1` | 23 (6,940) | 20 (5,572) |
| 7 (closed) | 22 (6,052) | 10 (2,636) |
| 33, `nop` after a call block (join `nop`) | 10 (1,948) | 8 (1,568); log: cpatch11 |
| 16, unrolling | 9 (4,216) | 8 (3,752) |
| 2 (closed) | 6 (2,116) | 6 (2,116) |
| 32, load hoist (closed); log: cpatch9 | 2 (376) | 1 (200) |

64 rows (17,260 bytes) cite only closed differences (1, 2, 7, 9, 31, 32) and no open pattern; 39 of them score 90% or more. Rescored 12 of them (log: refit1). In 5 the cited difference no longer shows: `script_op_side_sync_menu` is exact under its guard (548 bytes; held back by an empty arm, ruling refit1), `script_op_board_new_ref` (the compare matches with `u16 count`, no cast), `track_play_cues` and `board_hex_digit_uv` (colouring only) and `script_op_actor_show` (one `andi` re-mask of a `u8` argument, a remnant of difference 1). The other 7 (`script_op_board_slots_move`, `script_op_board_slot_add_cells`, `script_op_board_slots_link`, `script_op_actors_set_owner`, `script_op_actors_show_part`, `script_op_actors_set_clip`, `script_op_msg_load_group`) differ by 37 to 83 words of structure (frame size, block order), so their rows understate what is left. Differences 3 and 4 (with 33) still block the most bytes, each about 50 KB cited. log: refit1

## Block-end nop (hazard2, 2026-11-13)

3.0.3-020716's nop-fill pass pads every block whose last instruction is a load with one `nop` (`0x4b0f00`, block-end case `0x4b11a9`-`0x4b11fe`), while inside a block a load gets one only when the next instruction reads its register and the processor flag `0x57db4f` is clear (hazard1). The game's PS2 layer never has that `nop` (89 block-end loads). `tools/mwcc_patch/patch.py`'s `blockend_nop` rewrites the block-end test in place (`0x4b11d5`-`0x4b11f5`): a load gets no `nop` when `0x57db4f` is set, and the opcode-flag `0x5000` case is kept (the same table word, read as its second byte). The exe has base relocations and Windows may load it at another address, so the patch also moves the table operand's `.reloc` entry and turns the page's padding entry into the flag operand's. Build `3.0.3-020716-bn` (SHA-256 `4e3d1f1d...`), used by the six PS2 layer lines of `config/cflags.txt`.

On a list walk and a conditional load only the block-end `nop` goes. The full build stays byte-identical, no exact function changes, `ig_ps2_packet_predicates_pass` and `func_0025F640` become exact (their only difference was this `nop`), and 11 other drafts gain 0.7 to 6.7 points (log: hazard2).

## Call-loop strength reduction (cpatch10, 2026-11-13)
The rule for difference 3 ("no strength reduction in a loop that contains a call") was ported to 2.3 and does not hold for the game (log: kdsurvey1). 2.3's IR reduction is in the per-loop routine `0x4ca200`: a first scan of the loop's expressions (`0x4ca787`) asks `0x4c84b0` whether each is a candidate and marks it (node flag `0x800`), a second (`0x4ca845`) rewrites the marked ones ("Found reduction in strength", `0x4ca8e8`); a candidate written as a shift (node type 3, operator `0x11`) is turned into a multiply there (`0x4ca8f3`). Both scans run when `0x50d14d` is clear and `0x50d153` is set. A call is an IR node of type `0xb` (the kill-set builder `0x4b6080` kills every variable for it).
Two patches, both in `tools/mwcc_patch/patch.py`, neither in a build: `sr_callskip` skips both scans for a loop with a call; `sr_callshl` refuses only a shift candidate (`i * 2^k`) in such a loop. On the probes each gives the game's `c1` (`stage_entries_apply_tint`'s shape, the same code as `#pragma opt_strength_reduction off`) and leaves `b1`, `c2` and every other function as before (log: kdsurvey1). On the whole game (objdiff against the lane's start report; the ELF no longer links, the small-data area overflows once linked functions change size):
| Patch | Exact lost | Worse | Closer |
| `sr_callskip` | 14 (`memfile_free`, `msg_windows_update`, `layer2d_delete`, `effect_list_update`, `actor_request_cancel`, `board_show_part`, `board_hide_part`, `board_set_color`, `board_set_rgb`, `board_restore_colors`, `board_set_grid_color`, `anim2d_mgr_delete`, `anim2d_mgr_update`, `script_op_actors_mask_bad_cell`) | 103 | 6 |
| `sr_callshl` | 12 | 83 | 4 (none exact) |
The game does reduce in loops that contain a call: `memfile_free` (`i * 0x30` over a global array, `strncmp` in the loop) and `msg_windows_update` (`table->items[i]`, `i * 4` from a pointer parameter, one conditional call), both exact. `msg_windows_update` and `stage_entries_apply_tint` have the same loop shape (pointer parameter, `i * 4`, a call under a test); `stage_entries_apply_tint` has more tests before the call. So the call is not what decides it, and the remaining difference-3 rows are more likely source shapes (how `i` or the index is written) than a compiler rule. Next step: compare `msg_windows_update` and `stage_entries_apply_tint` with the IR dump (`mwdump.py`) to see what stops the candidate test in the game's version, before any further patch.

## Join `nop`s in loops (cpatch11, 2026-11-13)

Difference 33 (`jal`, slot, `nop` in a loop) and the left-over of difference 4 (a `nop` after a loop branch's slot, `anim2d_first_free_key`) are one pattern: a `nop` between a delay slot and the label of a block the code falls into. Neither is padloop. Nothing was patched; no id changed.

**In the game** (over `asm/matchings/game` and `asm/nonmatchings/game`; a site is a branch or `jal`, its slot, then a branch-target label) (log: cpatch11):

| Site | In a loop, with the `nop` | In a loop, without | Outside loops, with | Outside loops, without |
|---|---|---|---|---|
| `jal` | 199 | 164 | 0 | 1,626 |
| loop branch | 323 | 522 | | |
| other branch | 102 | 1,449 | 0 | 5,533 |

The `nop` belongs to the block before the label: branches to the join target the instruction after it (5 of about 10,000 sites have the label on the `nop`). It never appears outside a loop. Inside loops no local feature separates the sites with it from those without: the distance from the label to the loop branch, whether the `jal` starts its block, what fills the `jal`'s slot, the join's first opcode and the callee (same unit or not) were each tried. 42 functions have both kinds.

**In the builds we have** (probes `q1.c`..`q7.c` in that lane's scratch, game flags, `#pragma opt_strength_reduction off`; `dis.sh` keeps the `nop`s) (log: cpatch11):

- **3.0-011126** adds the `nop` only in loops (none after `if (a) use(a);` outside a loop), but as the first instruction of the join block, so branches to the join land on it (`c1`, `k0`, `b1`: `beqz` targets the `nop`). The game's branch offsets differ by 4 from that. With `#pragma padloop off` it stays, so padloop is not its source; with `#pragma peephole off` or `scheduling off` a second one appears at the start of `b1`'s loop test block, so the `nop`s seem to be put at block starts early and mostly removed later. The pass was not found. The one new `nop`-making call sites (`push 0xba`) in 3.0 compared with 2.3 are the inline-asm parser (`0x437f2c`, `0x43805b`), the opcode table (`0x48f91d`), dividefix and padloop.
- **3.0b38-030307 and 3.0b52-030722** place it as the game does (end of the falling block), but outside loops too (`n1`, `n2`, `n3`) and before `jr ra`, which the game never has.
- **2.3.3, 2.4 and the game compiler** never emit it.

**3.0-011126's padloop** (the R3.03 "Case 2" question): the pass sequence (`0x4361bb`-`0x436265`) runs it as `0x4b0930`, behind the padloop flag `0x57db5e` (pragma id 0x35) and the same byte-argument guard (`[esp+0x38]`) as 2.3.3's (`0x4a8fc0`). Under the same flag it first rebuilds a loop tree (`0x4b06c0`, list at `0x57c7b8`), which the per-loop routine (`0x4b0820`) then walks. That routine differs from 2.3.3's `0x4a8ec0` in three ways: it skips a loop whose header block has flag `0x4000`, its limit is 7 instead of 6 (loops of up to seven instructions are padded to eight; `c4` gets two `nop`s on 3.0, one on the game compiler), and it marks the padded loop's instruction with `0x40000000` so a loop is padded once. It inserts before the loop branch, like 2.3.3. None of this gives a `nop` after a loop branch's slot. The game's padded loops match 2.3.3's limit (the four exact functions; log: cpatch4), so porting 3.0's would lose them.

Next step: an IR or instruction dump of 3.0-011126 on `k0` before and after scheduling, to find the stage that puts the join `nop` in. That needs a 3.0-011126 mwdump profile, which does not exist yet. Then test whether a variant of that rule (in loops, end of the falling block) separates the game's 199 from 164. Until something separates them, a patch would add `nop`s to about as many sites as it fixes.

## Join `nop`s are label alignment (kd33, 2026-11-15)

The join `nop` of difference 33 aligns a label to 8 bytes. In the game's assembly (over `asm/matchings/game` and `asm/nonmatchings/game`; a site is a `jal` or conditional branch, its slot, then a branch-target label, with or without a `nop` between) (log: kd33):

| Site | With the `nop` | Without, label at 0 mod 8 | Without, label at 4 mod 8 |
|---|---|---|---|
| In a loop | 624 (all labels at 0 mod 8) | 692 | 16 |
| Outside loops | 0 | 1,031 | 994 |

So inside loops the label lands on an 8-byte boundary at 1,316 of 1,332 sites: the `nop` is there exactly when the label would otherwise fall at 4 mod 8. The `jal` sites (199 with, 161 without, 3 misaligned), loop-branch sites (323, 436, 11) and other branches (102, 95, 2) follow the same rule, which is why no local feature separated the 199 from 164 (log: cpatch11). Labels reached from a plain instruction are never padded, labels after an unconditional `b` almost never (3 of 1,266), and nor are loop heads entered from outside a loop. The 16 exceptions seem to be cases where the alignment was decided before a later pass changed the count: in `stage_find_id` padloop's `nop` comes before the exit label; in `anim_find_value` the exit block's `move v0, zero` went into the loop branch's slot; in `anim2d_step_keys` the `nop` aligns the block after a call (later the copied slot of a `beql`), not the label after it. Nine of the 16 are in functions between `0x2AC000` and `0x2B5F40`. log: kd33

**The pass.** It is `p2alignl 3`, a pseudo-instruction emitted during code selection, which the layout turns into a `nop` word when the address is not a multiple of 8.

- **3.0b52-030722** (mwdump of a probe file's `c3`, flags switched to `-O4,p` in a scratch `build.ninja`): `p2alignl 3` (opcode `0x460`) is already in the `after-code-selection` stage, at the head of the loop head block and of the join block. The IR label handler `0x436230` binds the label's block (`0x4ae430`), then calls `0x4b0510`, which emits it when `[0x5a5d32]` is clear (it is set by `-O4,s`: with the Alchemy flags there is no `nop`), `[0x5a5c8b]` is set and the alignment `[0x5a5c8a]` (3, set at `0x4379c2`) is above 2, and flags the instruction `0x100`. The layout routine `0x4c6860`, run after the nop fill, turns each directive (opcodes `0x45b`-`0x460`) into `word 0`s and, when the directive is the block's first instruction, moves the block's address past them (`0x4c6951`), so branches land after the `nop`. 3.0b52 has no loop test, which is why it pads outside loops and before `jr ra`. log: kd33
- **2.3.3-000906** has the game's rule. Its label handler `0x434cf0` calls the emitter `0x4957d0` *before* binding the new block (`0x493910`), so the `p2alignl 3` (opcode `0x45e`) goes at the end of the block that falls into the label. The emitter's guards: `[0x557c4d]` clear, `[0x557bd4]` set (set at `0x43668c` when `[0x557c4d]` is clear), **the current block's loop weight (`+0x28`) at least 8**, and the alignment `[0x557ba6]` above 2 (3, set at `0x436582`). The falling block's weight is what makes it loop-only, and it explains why the exit label after a loop branch is padded (the branch's block is in the loop) while a loop head entered from outside is not. On the `q1.c`, 2.3.3 gives `c3` the game's `jal`, slot, `nop` and no `nop` in `c6` (outside a loop); `c1`'s label is already aligned in 2.3.3's schedule (log: cpatch11). The "2.3.3 never emits it" holds only for probes where the label was already aligned (log: cpatch11).
- **3.0-011126** has the same emitter with the weight test (`0x49aed0`: `[0x57dbe6]`, `[0x57db5b]`, weight `>= 8`, `[0x57db5a]`), but its label handler `0x435120` calls it after binding the block (`0x498680`), so the `nop` is the join block's first instruction and the weight read is the join block's.
- **The game compiler (2.3-991202)** has none of it: no `p2alignl`/`p2align`/`alignlabel` strings, and its opcode table (1103 entries) ends before the directive. `#pragma alignlabel` exists in 2.3.3 only.

**What a port needs.** 2.3.3's emitter is small, but 2.3 also lacks the opcode (a table entry), the layout code that turns the directive into padding words and moves label addresses, and the object writer's side of it. That is a port of the size of the first port, not a byte patch, and it needs the owner's approval (log: cpatch3). A simulation of the rule on the game compiler's output for `game_2AB7A0` (counting labels from the final code) gets `stage_start_clip`, `stage_entries_apply_tint` and `stage_entries_request_anim` right and over-predicts in six others, mostly where a branch-likely or a filled slot changed the labels after the decision; only the compiler can say where 2.3's passes put the decision. 2.3.3's layout is `0x4a97a0`, called after the "After NOP" trace (`0x435de9`): for an instruction flagged `0x100000` it switches on the opcode (`0x459`-`0x45e`, jump table `0x51d4ec`) and writes the padding. 2.3's counterpart `0x4a6ef0` (called at `0x4341aa`) sets each block's address and encodes each instruction (`0x4a6e80`) with no directive case. Next step: port the opcode entry, the emitter, the label handler's call and that layout case to 2.3 in `.cpat` (with the owner's approval), and score it the same way. log: kd33, cpatch3

## Label alignment port (cpatch12, 2026-11-15)

The owner approved (2026-11-15) porting the rule (log: kd33). Since then (log: cpatch12) the game and the runtime build with `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al` (SHA-256 `ca2da00b64c43ae1184e32d04a0b695dccd0d5c3d06571e09781f3988d6dc389`, 1,178,624 bytes), made by `tools/download_tools.py` with `port_passes.py ... dividefix padloop usefloatacc fast_fptosi alignlabel` on `2.3-991202-ra_sd-k25-ge-hl-pcrel-lc-bh`. No 2.3.3 code is copied: 2.3 has no directive opcode, and a new pseudo-instruction would pass through 2.3's scheduler and slot filler, which don't know it. The pass marks blocks instead and pads in the layout.

- **Label handler** (2.3's `0x433170`, twin of 2.3.3's `0x434cf0`): its call to the block binder `0x4916f0` (at `0x43318e`) goes to new code at `.cpat+0x400` that reads the current block (`[0x50c604]`) first, binds, and marks the label's block (a new word at `+0x30` holding the block's own address) when the falling block's loop weight (`+0x28`) is at least 8. Blocks (made only by `0x491610`) grow from 0x30 to 0x34 bytes, zero-filled. An empty falling block after `b`, `j` or `jr` (opcodes `0x39`-`0x3b`) gives no mark: 2.3.3's directive lands in that unreachable block and goes with it (3 of 1,266 labels after a `b` are padded). log: kd33
- **Layout** (2.3's `0x4a6ef0`): at `0x4a6f18`, before a marked block gets its address, new code appends a `nop` (`0xb8`, through `0x4914c0` and `0x4918c0`) to the previous block when the address is 4 mod 8, and gives it its address (`0x4a6e80`). The replaced `mov eax,[0x502178]` had a base relocation, which is turned into an absolute (skipped) entry; without that the loader shifted the call and the compiler crashed. 2.3's layout and encoder put the block's instruction flagged `0x40000000` (the delay slot) after all the others, so that instruction is first moved to the end of the list and unflagged; otherwise the `nop` lands in the slot (a miscompile on the first try, `s4` in the `q5.c`; log: cpatch11).
- **The nop fill's block-end `nop`** comes after the directive in 2.3.3: when the previous block ends with an unflagged `nop`, the address is taken before it. Without this rule `actor_part_detach` (exact) got a second `nop` before its loop test, and the full build differed in 54 bytes.
- Not reproduced: 2.3.3's `-O4,s` guard (`[0x557c4d]`; every unit built with this compiler uses `-O4,p`). A first try that also marked the label's first instruction, to keep the alignment when a later pass merges the label's block into the one before it (the branch-likely shape of the `q1.c` `c3`, where 2.3.3 pads before the copied instruction; log: cpatch11), padded inside delay slots and was dropped.
- The new code is 0x102 bytes; `.cpat` grows from 0x400 to 0x600 bytes. The executable was run once alone with a 30 s timeout before the builds and exited without a window.

Probes (the `k1.c`, the `q1.c`-`q7.c`; log: kd33, cpatch11): the `nop` appears only in loops, after a `jal` and its slot, after a loop branch's slot (`q6.c` `b1`, `anim2d_first_free_key`'s shape, now as 2.3.3) and after a plain instruction before a label that is no longer a branch target; never after `b` and never outside a loop. Labels after a branch-likely whose slot was copied from the label's head are still not padded (`q1.c` `c3`, `k1.c` `c3`). log: cpatch12

Score (full `-j2` build, every game and runtime unit recompiled, against the start at `ead9dbe0`): byte-identical, matched functions 9,107 to 9,107 (no linked function lost or changed), 141 functions better, 58 worse, 34 guarded drafts at 100% in objdiff. The 58 worse are all non-exact; most gained a `nop` where the game's label is aligned by an earlier difference. See log: cpatch12 for the drafts put in bare.

## Label alignment after branch-likely (cpatch13, 2026-11-15)

The open case (a loop label after a branch-likely whose slot copies the label's head, the `q1.c` `c3`; log: cpatch11) was not a lost mark (log: cpatch12). Traced under GDB (breakpoints on the label handler's mark at `.cpat+0x41`/`+0x59` and on the layout hook `0x4a6f18`): the label is marked, but the block falling into it is the empty block 2.3 starts after a call (`jal` ends a block). Usually block optimisation drops that block; when a branch-likely copied the label's head (2.3's slot filler `0x4a7b30`, path `0x4a7cb3`: copy through `0x491590`, flag the branch `0x4000000` so the encoder `0x4a6710` aims it 4 bytes past the label, and `inc` the opcode for the `-l` form at `0x4a7e7b`) the empty block survives to the layout. The layout hook then found no last instruction in the previous block and skipped the label (log: cpatch12). 2.3.3 emits its directive into that same empty block, so it pads. log: cpatch13

- **The fix** (`alignlabel_empty` in `port_passes.py`, with `alignlabel`): when the falling block is empty, the `nop` is appended to it (2.3's append routine `0x4917e0`) and given its address; the empty block's own address is already the label's old one, so nothing else moves. No 2.3.3 code is copied. New id `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al2` (SHA-256 `fb59e83ec8e6f74df4c5316846e2e2fd1223aa82f4f97dd9f519c4230dbf84f4`), made by `tools/download_tools.py` on `-pcrel-lc-bh` with `dividefix padloop usefloatacc fast_fptosi alignlabel alignlabel_empty`; run once alone with a 30 s timeout first (exit 0, no window). The `-al` build still comes out at `ca2da00b...`.
- **Probes** (the `k1.c`, the `q1.c`-`q7.c`, against `-al` and 2.3.3, `sq ra`/`sd ra` normalised; log: kd33, cpatch11): 17 functions change, each by one `nop`; 16 are now identical to 2.3.3 (`q1.c` `c3`, `q2.c` `k0`-`k3`, `q3.c` `m0`-`m3`, `q5.c` `s0`-`s3`, `s5`, `s6`, `q7.c` `k0`) and the 17th, `q1.c` `c1`, gains the game's `jal`, slot, `nop` (it differs from 2.3.3 only in 2.3.3's unfilled `beqz` slot). Every other probe function is unchanged: no `nop` outside loops, after `b` or in a delay slot. log: cpatch13
- **Score** (all game and runtime units recompiled, `-j2`, against the start `18548dd9`): byte-identical, matched 9,174 to 9,174 (no linked function lost or changed), 55 better, 6 worse, 22 guarded drafts at 100%. The 6 worse are non-exact drafts where an earlier difference moved the label.
- **Adopted after it:** `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3` (SHA-256 `65a80586488fbfff6e17afd1e8b183ebf7db664295b3ddbdc9c1785823c5261a`), `-al2` plus two rules:
  - `alignlabel_fill`: a falling block that ends with the nop fill's block-end `nop` gets no pad. Took the address before that `nop` and padded after it when that address was 4 mod 8, which gave `node_cluts_mark_dirty` two `nop`s where the game has one before an aligned label; with this rule it and the `actor_part_detach` case (one `nop`, label at 4 mod 8) both come out as the game's (log: cpatch12). The game's one `nop` both covers the load and aligns the label.
  - `alignlabel_slot`: the slot filler moves nothing from the head of a conditional branch's fall-through block when that block is marked (2.3.3's directive sits between them; at `0x4a7e87` the fall-through test becomes a call). It changed nothing measurable in the full build; it is kept because it was measured together with `alignlabel_fill`.
  - Score against `-al2` (full build, `-j2`): byte-identical, matched 9,182 to 9,182, 3 better, 0 worse: `node_cluts_mark_dirty` exact (a guarded draft, left guarded at the wrap-up), `script_op_cam_anim_from_actor` 92.31% -> 93.97%, `datapump_info_get_duration` 97.42% -> 98.24%.
- **Tried, not adopted:** `alignlabel_bslot` (the shape, `hit_area_build`: nested `for` loops with a global read at the inner body's head; log: gamefree8). A loop label whose falling block is the empty block after `b`/`j`/`jr` gets the mark 1 (no pad), and the slot filler takes nothing from the head of a branch target with that mark (at `0x4a7cef` the read of the target's first instruction becomes a call that returns none). Probe comes out as 2.3.3's (slot `nop`, `lui` kept in the body), and with main's `game_39B9F0` `hit_area_build` goes from 96.56% to 100% (`script_op_actors_detach_nodes` stays at 93.49%). But with `alignlabel_fill` and without `alignlabel_slot` the full build (byte-identical) had 34 functions better and 20 worse against `-al2`, `datapump_info_get_duration` from 97.42% to 86.80% and `script_op_board_slots_show_part` from 86.76% to 81.76% (`script_op_board_fill_cells` became exact). So the rule over-applies; which `b` sites 2.3.3 really affects is the next step. log: cpatch13
- Still open from the thirteen: `actor_build_remap`, `scene_create_traversals` and `sprite_reset` (closer, 99.6%), `file_queue_drop_all` (2.3 moves the call block's `paddub a0` into the `bnel` slot where the game copies it, so the loop test is now padded) (log: cpatch12).

## Second pipeline (cpatch14, 2026-12-02)

Difference 22 (`mult1`, `div1`, `mflo1`) comes from 2.3.3's `pipeline1` pass (`docs/compiler-study-kd22.md`). It is ported as `pipeline1` in `tools/mwcc_patch/port_passes.py`, written out for 2.3 from the study's description, with no 2.3.3 bytes.

- **Checks first.** 2.3's block list (head `0x50c1b8`, next at +0, first instruction +0x14), instruction (opcode +0x20, operand count +0x22, operands of 14 bytes from +0x34) and operand fields (kind, class, flags, register) are the ones the copied `dividefix` already reads. The opcodes and machine variables are the study's (`mult` `0x1ae` set at `0x43479b`, `multu` `0x1af` at `0x4347a4`, divide macro `0x3e8`). The behaviour checks were made on probes, not by reading 2.3's tables: the moved divide macro expands to `div1` and `mflo1` (class 2 register 1 is HI1/LO1), and the scheduler puts `mult1` between `div` and its `mflo` (`a / b + c * d`), so it keeps HI1/LO1 apart from HI/LO.
- **The pass.** It runs between coalescing and the peephole. The peephole call at `0x433d3c` goes to a stub at `.cpat+0x600` that calls the pass and then jumps to `0x49ed50` with the same argument, under the same optimisation test. Per block, the first three-operand `mult`/`multu` or divide macro stays on pipe 0. A later one moves (`mult1` `0x1d5`, `multu1` `0x1d6`, `div1` macro `0x3e9`; HI/LO operands from register 0 to 1) when a source comes from a pipe-1 instruction, or when neither source comes from a multiply or divide and nothing has moved in the block yet. A source's origin is its last definition earlier in the block, followed through other instructions' register uses. 2.3.3 stores each use's definition in the operand (+6) first; the port finds it with a scan of the block when it needs it, so it writes no operand field. HI/LO operands match on any register, which is what 2.3.3's links, made before any move, see. About 0x1c8 bytes of x86 (the `.cpat` section grows to 0x800 bytes).
- **Build.** `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3-p1` (SHA-256 `2f79cc02e6cadb3cc72faaef3f8e8791baad5eefabeb140ea662e89300a417b0`), `-al3`'s eight passes plus `pipeline1` on `-pcrel-lc-bh`, made by `tools/download_tools.py`. `-al3` still builds to `65a80586...`. The new executable ran alone first with a 60 s timeout: exit 0, no process left. With image relocation left on, 100 compiles of `game_31DE60.c` and 40 of the probe file gave one object.
- **Probes** (`a*b + c*d`, `script_op_obj_fit_window`'s two divides, four `o->c * c->c / 205`, `a / b + c * d`): the multiply and divide sequences come out as 2.3.3's, scheduling included, for three of the four. The fourth (`/ 205`) has 2.3.3's pipes (second product only) and differs in registers and in the place of the sign `srl` in its pipe-0 blocks. `a*b + c*d` loses 2.3's `mult`, `maddu` for `mult`, `mult1`, `addu`, as in 2.3.3 and the game.
- **Score** (all game and runtime units recompiled, `-j2`, against the start `f8da7ae0`): byte-identical, matched 9,298 to 9,298 (no linked function lost or changed), 13 better, 8 worse, none newly exact. In the worse ones the pipes are the game's except where the draft orders its products differently (`hit_grid_flood`, re-fitted: `dst` after `src`, 71.5% to 83.4%; `board_cells_rect_set_flags`, re-fitted: 45.9% to 88.4%, above the old compiler's 71.4%; `anim2d_key_msg_color` is scheduled differently but has the game's pipes). What is left in `script_op_obj_fit_window` and `colornode_get_color` is other code: registers in the first, and in the second the place of the `srl` around the two-operand `mult` (toolchain 5.11, row 22). log: cpatch14

## Constants into flagged uses (cpatch15, 2026-12-02)

The open half of difference 3 is 2.3's `sll sN, zero, k` start of a strength-reduced byte offset in a loop with a call, where the game moves zero (`docs/compiler-study-kd3.md`). 2.3's `IRO_CopyAndConstantPropagation` (`0x4c4cc0`) and the pass after it (`0x4c53b0`) skip every use whose node flags (dword at +2) have `0x4000`; 2.3.3 dropped the test, and dropping it in the game build moves 18 exact functions. Ported as `cprop_imm16` in `tools/mwcc_patch/port_passes.py`, written for 2.3.

- **Reading confirmed.** Both passes test `and eax, 0x4000; jne` (`0x4c50e9`, `0x4c5568`) right after the bit-4 test, on the variable-use node (`0x4b4250` true). The use then looks up a reaching copy in the list at `0x50c474` (variable index at +6, reaching bit at +4 in the block's set); the copy's source node is at +8, and a source of node type 1 (an operand) is copied into the use as a new ENode (`0x439ab0`, 36 bytes), with an integer constant (ENode type `0x32`) truncated to the use's type (`0x4c2d10`; value at ENode +0x14, 8 bytes). Where flag `0x4000` is set was not found: no `or` of `0x4000` into a node's flags in the IR range (`0x4b0000`-`0x4f0000`).
- **The patch.** The two `jne`s become `nop`s, and the source test (`0x4c5180` and `0x4c55dd`, 12 bytes each) jumps to a cave at `.cpat+0x800`: for a flagged use, a source that is not an integer constant in [-32768, 32767] ends the use where the skip went (`0x4c5280`, `0x4c57ad`); an unflagged use runs the replaced test. Relative jumps only; 100 compiles of `game_34A070.c` with image relocation on gave one object. The section grows to 0xA00 bytes.
- **Variants scored** (every game unit with `-DNON_MATCHING` against `-p1`, function by function): any integer constant: `texture_free_clut_handles` exact, but four exact functions move (`movie_buffers_init`: `size = 0x152F6C` and `0xC000` passed to `mem_alloc_zeroed`; `script_op_player_first_actor_level`, `script_op_menu_cursor_frames`, `script_op_ring_text`: `msg_buf_put_u16(pkt, 0xFFF0)` folds into `li a1, 0xfff0` where the game keeps `li v0, 0xfff0; andi a1, v0, 0xffff`); the same with the change in only one of the two passes, either one. Zero only: none move, but `scene_lights_update`'s `li s4, 4` start (the game's) is lost. A signed 16-bit immediate: none move, every gain kept. The game's real rule may be another one with the same split (a constant that needs one instruction) [guess].
- **Build.** `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3-p1-cp` (SHA-256 `aa20a68b1dfe19a264f56c4e9fcdbd05740d4cbc64d4ca1af56880b12d6aecd3`), `-p1`'s nine passes plus `cprop_imm16` on `-pcrel-lc-bh`, made by `tools/download_tools.py`; `-p1` still builds to `2f79cc02...`. The new executable ran alone first with a 60 s timeout and exited without a window.
- **Score** (all game and runtime units recompiled, `-j2`, against the start `2e94dc6c`): byte-identical, 22 better, 0 worse; four guarded drafts exact and linked (`texture_free_clut_handles`, `light_set_colors`, `script_op_part_counts_money`, `script_op_side_part_counts`), matched 9,300 to 9,304. Closer: `memfile_add` 99.40%, `stage_update` 96.06%, `scene_prefix_textures`, `layer2d_model_delete`, `layer2d_model_prefix_textures`, `scene_lights_update`, `shaderbuf_set_transparent` and `shaderbuf_restore_transparent` (one `addu` operand order left), `track_apply_colors` and nine more. `image2d_update`'s `sll v0, zero, 1` does not change (another shape). log: cpatch15

## Vendor evidence and the archive.org installers (deep1, cwinv1, 2026-11-10)

- **Metrowerks' release notes** (CodeWarrior PS2 R3.01, Compiler section, "in Release 3.0"): "Upgrade to 2.4.5 FrontEnd for EE and IOP compiler"; "Replaced qmove 128 bit instruction with double word (64 bit) equivalent"; "Save and restore return address with sd/ld instead of 128 bit sq/lq sequence". The game has `qmove`-style moves (`paddub`) and `sd $ra` together, so its compiler is a development build from before both changes shipped together in R3.0. R3.03's notes: "#pragma fastmath is ON by default" (difference 7) and "WB1-36042 Short loop of 6 step or less problem (Case 2)" (difference 4). Source: archive.org `cw_consoles`, `PS2/CW_PS2_Release_Notes_R3.01.txt` and `R3.03.txt` (read, not stored).
- **Internal version numbers** (PE version resources): 2.4-001213 = 2.4.0.0 Build 0017; 3.0-011126 = 2.4.5.0048; 3.0.1-020123 = 2.4.5.0051; 3.0.3-020716 = 2.4.5.0069. The game's compiler sits between 2.4.0 EB0017 and 2.4.5.0048 (a 2.4.1 to 2.4.4 build). The Japanese R3.03 installer's linker is MIPS PS2 Linker 2.4.1.0038 (2002-01-15), so a 2.4.1 line existed.
- **What the installers hold** (cwinv1, nothing run, only names and version resources read, everything deleted): `CW_PS2_R2.5.zip` holds 2.3.3-000906 and 2.4-001213 (SHA-256 identical to ours) and their IDE plugins `ccps2_mips.dll` of the same builds; `20020802_PS2_R303J.exe` holds 3.0.3-020716 and its plugin 2.4.5.0069; the PS2 hotfix zips (2003-2006) hold 3.0.1b75 and later builds. No public installer checked holds a 2.4.1 to 2.4.4 compiler; the reconstructed compiler stays.

## Carried state (carry1, warm1)

One `mwccps2` run can compile several files (`mwccps2 FLAGS -o DIR a.c b.c` writes `DIR/a.o` and `DIR/b.o`), and the game's compiler keeps state from one function to the next across them. The first call to a runtime helper that takes its arguments in `a0`/`a1` sets it; from then on, later helper calls in the run treat `a0`/`a1` as in use, which moves argument setup and the registers around it. The Duelists of the Roses decomp (`kira-502/dotr-decomp`, CC0) found it first; it was measured here (log: carry1).

Which one-function warm-up file, compiled before `game_337FF0` in the same run, sets it (the `trig.py`, rerun by warm1; base mode, the unit's build flags; log: carry1):

| Warm-up | Helper | Sets it |
|---|---|---|
| `double * double` | `dpmul` | yes |
| `double < double` | double compare | yes |
| `long long / long long` | `__divdi3` | yes |
| `long long * long long` | 64-bit multiply | yes |
| `(int)` of a `double` | `dptoli` | yes |
| `int * int` | none (`mult`) | no |
| `float * float` | none (`mul.s`) | no |
| `(unsigned int)` of a `float` | `fptoui` (argument in `$f12`) | no |
| `(float)` of an `unsigned int` | | no |
| an ordinary call with two arguments | | no |

Compilers with it: 2.3-991202 (the game's build), 2.3.3, 2.4 and 3.0-011126. Without: 3.0b38, 3.0b52, 3.0.3. Data sections and symbol tables come out the same either way; only code changes.

Over 2,604 game and runtime functions, the warm-up (`double warm(double a, double b) { return a * b; }`) changes 9 functions, all of them guarded, and no matched one (log: carry1). `texture_cut_image` and `actor_add_cell_bonus` become exact; `cam_anim_set_end`, `script_op_light_direction`, `fader_update`, `board_marker_set_mode`, `script_op_actors_save_layout` and `script_op_actors_settle` get closer; `script_op_415750_2` gets worse, so the original compiled `game_2D2310` cold. The original build seems to have compiled several files per run, some of them after a helper user.

The build reproduces it per unit (ruling alch271, carry1): a unit listed in `config/warm_files.txt` compiles after `tools/warm_up.c` in the same run, in both of `tools/cc.py`'s modes (objdiff's base objects and both of mwccgap's compiles). A unit is listed only with evidence: no matched function lost, a guarded function exact or closer. Inside one unit the state also carries from function to function, so writing an earlier helper user in C (a function that was `INCLUDE_ASM`) can change a later function of the same unit.

## Stack-slot order (kdframe1)

Found on 2026-11-18 from probes compiled with the build's own flags (eight scratch probes) and a read of 3.0b52-030722's code (capstone; addresses are virtual, image base 0x400000) (log: kdframe1). No compiler was changed. log: kdframe1

**Locals (3.0b52, routine `0x435690`).** The frame pass walks the function's locals list (head `0x5b6568`, appended at the tail by `0x476930`) once for each alignment 1, 2, 4, 8, ... 0x2000 (alignment from `0x45cb20`). In each round it gives every memory-homed object of that alignment the next slot downwards from the top of the local area (`0x4a0d30`: add the size, round up to the alignment, offset = minus the total). So the order is first by alignment, smallest first, then by list order. A frame over 0x7FFF bytes uses another order (objects over 8 bytes first). Probes:
- `int a; int b; int c;` give a, b, c from the top whatever order they are used in (first use does not count).
- `char a; int b; char c;` give a 31, c 30, b 24 (the 1-byte round comes first).
- A 12-byte float struct (`igVec3f`) is 8-aligned, so it is placed after every 4-byte object, whatever its position in the list (func_00202F60's min and max).
- The empty tag struct (`igTakeReference`) is 4-aligned here.

**List order (3.0b52).** Named locals come first in declaration order (an inner block's locals at their place). Expression temporaries follow in the order they are created: `R a(mk(), Tag()); res(); R b(mk(), Tag()); res();` gives a, b, tag1, result1, tag2, result2. The locals and temporaries of an inlined function come after all of the caller's, because they are added when the bottom-up inliner expands the call (`0x47a5c6` copies the object). In `R r(takeIn(), Tag()); g(ret().p);` with `takeIn` an inline making its own `Tag()`, the order is r, the caller's tag, the caller's return temporary, then the inline's tag. A default argument (`R(int*, Tag = Tag())`) is created at the call like an explicit one. Copy-initialisation and `const Tag&` do not change the order. An inline function returning a class by value (with a destructor) was not inlined in any probe.

**Parameters (3.0b52, `0x435870`).** A parameter that needs a home (address taken) goes on a second list (`0x584478`), prepended. That list is placed after the whole locals list, so the homes are in reverse parameter order below every local and temporary (`f(int x, int y)` taking both addresses: y 28, x 24; one `bool` after two tags: right below them).

**Spills (3.0b52, `0x5173e0`, called first by the spill rewriter `0x517580` when the colourer fails).** Spilled nodes are walked in node (vreg) order and each gets a slot from the same downward allocator, after the locals and parameter homes:
- a node tied to a variable or parameter (node+4) gets that object's home, sized by its own type (a `bool` parameter: one byte right below the tags);
- if the object is flagged 0x10 at `+0x2e` of its info, the slot is widened to the register class's type, 16 bytes, 16-aligned;
- a node with no object (a temporary) gets a new 16-byte register-sized object.

The object flag is set at `0x4bc51b` for every node that became the root of a coalesced group (`0x4bc480`, after the copy coalescer `0x4bc200`). Coalescing merges the higher vreg into the lower one, so a variable or parameter whose value is copied into a later, non-interfering vreg gets the flag. Calls `0x4bc7e0` at `0x436caa` and `0x436df5` run the coalescer over all classes, the first time on the code right after code selection. A select arm that reads a parameter (`c ? false : p`) is selected as `t = p; r = t`: `t` is coalesced into `p`, so `p` is flagged and a later spill of `p` takes a 16-byte slot at the bottom of the spill area instead of its one-byte home. Copies the optimiser removes before code generation (`int n = p;`, an inline's by-value or `const&` parameter) set nothing.

**2.3 (the game's build).** Same probes under `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3`:
- the same alignment rounds;
- the same list (named locals in declaration order, then temporaries in creation order), but placed from the other end: the last object in the list gets the highest slot (`int a, b, c` give c 28, b 24, a 20; `a`, result1, `b`, result2 give result2, result1, b, a from the top);
- parameter homes the same as 3.0b52 (y 28, x 24).

The 2.3 routine was not read. On 2026-11-18 a probe confirmed (log: kdlead1) that under 2.3 an inlined function's locals come after the caller's temporaries (an inline holding `script_op_camera_target_actor_cell`'s target vector gave the game's slots), and that 2.3 evaluates an inline call's arguments right to left.

Nothing points to a compiler difference. Each of the six target layouts studied fits these rules for some source shape; the rows in `hard-functions.md` name the shapes, and only func_00203400's was confirmed by a compile.

## Scheduling and flag colouring (kdsched1)
A study (2026-11-18); nothing adopted, no id or config changed. Addresses are in the game compiler `-al3` (the same code as 2.3-991202).
**The list scheduler.** The per-block driver `0x4a5790` keeps every unscheduled instruction in one list in code-selection order (`0x4a4f40` pushes them while walking the block backwards). Each cycle it issues up to the machine model's width, which is 1 in both models (`0x537e90` before allocation, `0x537e70` after). The selector `0x4a5600` takes only nodes with no pending predecessor and `earliest <= cycle`. Then:
- in pressure mode, the node with the smallest pressure change (`0x4a4af0`: +1 per defined register still used later, -1 per last use), ties to the first in the list;
- otherwise: a node whose deadline has passed, then the most successors it would make ready (`0x4a55d0`), then height, then (with `[0x50b1e4]` set) the lower heuristic latency, then list order.
Edge latency is the producer's latency, also for anti-dependences (`0x4a50c0`; the model word at `+4` is 0). Memory edges (`0x4a51a0`, `0x4a5290`) join only accesses of the same object, or of an unknown one.
**Pressure mode is always on before allocation.** `0x4a4ac0` returns true when any of the six register classes has `live >= threshold`, and the thresholds are 25, 32, 0, 32, 32, 0 (GDB on `snd_game_set_master_volume`): SPECIAL and COPROC2_f have 0 registers, so `0 >= 0` holds in every block. A trial build with the test made strict (`jl` to `jle` at `0x4a4ada`, scratch only) gives the latency heuristics instead. On `snd_game_set_master_volume` that puts the `paddub a3` first in every call, where the game has it first only in the last call. So the game's build has pressure mode too.
**Family A.**
- `snd_driver_song_play` is not a compiler difference. Written with the sound globals as fields of one object (`g_snd`), the post-call stores and the `lbu` get same-object order edges, and the whole function compiles to the game's instructions and registers. log: kdsched1
- The `sceSdRemote` swap (`ori a1` before `addiu a0`) is not a latency rule. `snd_cmd_voice_song_play` has no anti-dependence on `a0` and still swaps. In the game the swap is found only in the first call of a function (`snd_game_set_master_volume`, `snd_cmd_voice_song_load`, `snd_cmd_voice_song_play`, `snd_cmd_voice_set_volume`, `snd_effect_off`, `snd_set_input_volume`), while identical later calls, and `snd_stream_play` and `snd_cmd_driver_song_load`, keep `a0` first. log: kdsched1
- 2.3.3 and 2.4 give `a0, a2, a1`, 3.0b52 `a0, a1`, and 3.0-011126 hoists `li a1` above the block's first load or into the prologue. None gives the game's order.
**Family B (`li 1; movz` flags).** The conditional-move selection is `0x499c90`, entered when `[0x50d0c4]` is set and the compare is `x == 0`/`x != 0` with simple arms. It selects the compare's operand first (`0x499fa1`) and the true arm second (`0x499fdb`), then emits `movz`/`movn` at `0x49a07e`. That is why the flag is numbered after the operand's temporaries.
- A scratch build that selects the arm first (a 0xa1-byte cave at `.cpat+0x550`) makes `script_op_layer2d_clear_text` and `script_op_anim2d_start` come out as the game's. log: kdsched1
- It also changes 34 matched functions (all 56 game-compiler units compiled; a stock control run changed none), `script_op_layer2d_exists_jump` among them: there the game numbers the flag after its operands, as 2.3 does. So the rule is not the game's. log: kdsched1
- `--sim` puts the game's flag just after `v32`, among the declared locals, in both `script_op_layer2d_clear_text` and `script_op_layer2d_show`. That points to a named flag local that the game's compiler keeps, where 2.3 drops it. `bool has = ... ? true : false;` and `s32 has; has = ...;` compile like the bare ternary, and the dump of the first has no `has` register even after code selection: the front end has already put the single-use local's value into the `if`. log: kdsched1
- 2.3.3, 2.4 and 3.0-011126 give 2.3's registers; 3.0b52 drops the `movz`.
**Next.** For B, find where 2.3 propagates `local = temp` after a conditional move and which side keeps its number (the copy is `qmove r45, r44` at code selection). Test a patch that keeps the local's number against the 34 functions above. For A, compare a first call with a later one in `--stage after-code-selection`, `snd_cmd_voice_song_load`'s pair first, since only the first call swaps.
