# Building

The build rebuilds `SLUS_209.40`, the game's main executable (USA, SHA-1
`7e40ec73e5d6c3f7712c144f50c2f37a44166cce`), byte for byte, and checks it. It runs natively on
Windows; the Metrowerks compilers run without wibo or Wine once their licence DLL is replaced
with the stub that `tools/download_tools.py` installs.

## You need

- Windows (tested on Windows 10, x64). The CodeWarrior compilers and the linker are Windows
  programs run natively, and the emulator launcher is a Windows PowerShell 5.1 script.
- Python 3.12 or later (3.12 is what the tools were tested with), as `python` on the PATH.
- Git for Windows, with its `bash`: `tools/lane/*.sh`, `tools/linkcheck.sh` and the gates are
  bash scripts, and the commands in these docs use forward slashes.
- 7-Zip's `7z` on the PATH, for the debugger step of `tools/download_tools.py` (GDB comes as a
  `.7z`; `--only venv binutils objdiff mwccgap mwcps2` skips it) and for
  `tools/emu/fetch_pcsx2.py`.
- Your own copy of the game: a `.zso` or `.iso` of *Yu-Gi-Oh! Capsule Monster Coliseum*
  (USA, SLUS-20940). Nothing from the game is in this repository.
- About 400 MB of disk for the tools, the split and the build.

## First setup

From the repository root:

```
python tools/download_tools.py
python tools/extract.py "path/to/Yu-Gi-Oh! Capsule Monster Coliseum (USA).zso"
python configure.py
build/tools-shared/venv/Scripts/ninja.exe
```

1. `tools/download_tools.py` puts everything in `build/tools-shared/` (gitignored) and checks
   each archive's SHA-256: a venv with splat64 0.50.1 and ninja, binutils-mips-ps2-decompals
   v0.10, objdiff-cli 3.8.3, mwccgap (a pinned commit of `mkst/mwccgap`) and decomp.me's MWCC PS2
   builds up to 3.0.1b103, each with the licence stub. Builds after the game's link date
   (3.0.1b119 and the 2005 builds) are left out: the 2005 ones load the real FlexLM 8 DLL and open
   a licence dialog. `--cache DIR` (repeatable) reuses archives you already have.
2. `tools/extract.py` reads `SLUS_209.40` straight out of the disc image (ISO 9660, plain or
   LZ4 ZISO), writes it to `orig/` and checks its SHA-1. It writes nothing next to the image.
3. `configure.py` splits the executable with splat into `asm/` (about a minute, only when the
   split is missing or its inputs changed; `--split` forces it) and writes `build.ninja` and
   `objdiff.json`.
4. `ninja` assembles, compiles, links, checks and writes the progress report. A full build from
   a fresh split takes about 40 seconds.

A successful build ends with:

```
OK: build/SLUS_209.40 is byte-identical to the original (SHA-1 7e40ec73e5d6c3f7712c144f50c2f37a44166cce)
```

## What the build does

- **Split.** `config/main.yaml` is the splat config (`platform: ps2`, `compiler: MWCCPS2` set
  by hand). Function starts that splat cannot find by itself come from
  `config/functions_seed.txt` (`tools/find_functions.py`: jal targets, data and `lui`/`addiu` pointers into code, tail-call followers) and the VU1 microcode's entry points
  from `config/vu1_symbols.txt` (`tools/vu1_symbols.py`); both are generated from the original
  and hold addresses and names only. `config/ignored_addrs.txt` bans address ranges splat
  would otherwise read as symbols: everything below the load address `0x100000`, so the word
  `0xFFFF` and the SDK's `lui`/`addiu` pair for `0xFFFF` stay numbers instead of `D_FFFF`.
  `docs/units.md` lists the units and the evidence for each cut.
- **Names that cannot be file names.** splat runs through `tools/split.py`, which lets
  `config/symbol_addrs.txt` hold a name with a character Windows forbids in file names, such
  as a C++ template member's mangled name (`get__9igTList<3Foo>Fv = 0x00191160;
  // type:func`, MWCC's form `name__<length><template><<args>>F<params>`), without a `filename:` attribute: the function's file is named
  after its address (`func_00191160.s`, `D_XXXXXXXX.s` for data), and its `INCLUDE_ASM` line
  uses that file name. Give such a function `type:func`. spimdisasm writes the name quoted
  in every `.s` file (`glabel "..."`, `.word "..."`, `%hi("...")`), which GNU as accepts.
  `tools/cc.py` takes a unit's function names from each file's `glabel` line, so the member
  written in C is kept by dead-stripping. 3.0b38 and b52 bind a template member WEAK; that is
  fine, the unit has it. Tried on `0x191160` written as a member of a template class with an
  explicit instantiation: the build stayed byte-identical and objdiff scored it 100%.
- **Assembly units** (`asm` in the yaml: the CodeWarrior runtime, libpng, zlib, the Sony SDK
  and the game code) assemble with GNU as from `asm/`.
- **C units** (`c` in the yaml: Alchemy in 13 units, zlib, libpng and the game units being decompiled) compile from `src/` with `tools/cc.py`, which
  runs mwccgap: every `INCLUDE_ASM` line becomes the original function, assembled from
  `asm/nonmatchings/`. After the split, `tools/fix_asm.py` writes VU0 macro instructions there
  as `.word`, which mwccgap cannot assemble otherwise. mwccgap compiles the file with an `asm`
  stub of nops in place of each `INCLUDE_ASM` function, and a stub changes how MWCC schedules
  the C function after it (`debugfont_set_projection`'s float constants). `tools/cc.py` therefore copies
  every C function and every data section from mwccgap's first compile, the file as it is
  without the `INCLUDE_ASM` functions, over the spliced object: a C function compiles exactly
  as in the objdiff base, and the sections keep the source order.
- **Temporary copies and held files.** mwccgap's copies of a source (`tmpXXXX.c`, and
  `.cc_NAME_PID.c` from `inline_refs`) are written under `build/cctmp/src/...`, not next to
  the source; the compiler gets the source's folder as its first `-I`, so the file's own
  headers are found as before and the objects are the same. A virus scan can hold a
  just-written file for a moment (WinError 32, or mwccps2's "Could not load file ... (OS
  error 32)"): every file step in `tools/cc.py` and mwccgap (create, write, read, delete,
  rename) and every compile or assemble whose output says a file was held is retried for
  5 s (`RETRY_SECONDS`).
- **Repeatable compiles.** The game compiler (2.3) writes a different object, in a few units
  up to 1 run in 20, when Windows loads it at a high base, and this machine's system setting
  gives it a random base every run (`docs/toolchain.md` "Carried state and repeatability").
  `tools/cc.py` therefore starts every compile by a `2.3-991202` build through
  `tools/fixedbase.py`, which creates the process with image relocation forced off (so it
  loads at the same low base every run), captures its output and ends it with `cc.py` (a
  kill-on-close job). The compile then runs once. `CC_FIXEDBASE=off` in the environment
  starts it the usual way.
  The older safeguard stays: `stable_compile` runs a compile until one object has been
  written 3 times more than any other (`STABLE_LEAD`; at least 3 runs, at most 15, then the
  build stops) for units in `config/stable_units.txt` built by another compiler, for every
  unit with `CC_STABLE=all` (`CC_STABLE=off` for none), and for 2.3 when the launcher cannot
  start the compiler, which `cc.py: warning: could not start ...` reports. A line `cc.py:
  UNIT: mwccps2 gave 2 different objects in 5 runs; kept the one written 4 times` is that
  repeat at work, not an error.
  A unit with a static initialiser and INCLUDE_ASM functions is compiled from mwccgap's
  temporary copy, so MWCC names the initialiser's symbols after `tmpXXXX.c`; cc.py's
  `replace_sinit` renames them to the unit's file name and `drop_temp_names` removes the old,
  unused strings from `.strtab`, so the object is the same in every build (log: tools4;
  alchemy_1169E0, alchemy_1DDC30).
- **Header dependencies.** After each compile `tools/cc.py` runs the compiler again with
  `-M` and the same flags (both the 2.3 and the 3.0 builds have it) and writes the headers
  the file includes to `OBJECT.d`; the `cc` and `cc_base` rules read it (`deps = gcc`), so
  editing a header rebuilds every linked and objdiff base object that includes it. An object
  with no recorded headers (a build from before this rule) is compiled again once.
- **Compilers.** `configure.py` (`REGION_COMPILERS`) picks a default compiler build and flags by
  region, and `config/cflags.txt` gives every source file its own line, which wins: zlib and
  libpng on MWCC PS2 `3.0b38-030307` (`-O4,p -sdatathreshold 0 -str readonly`, `-lang c`);
  Alchemy on `3.0b52-030722` (`-O4,s -inline level=8,bottomup -prefix config/alchemy_prefix.h
  -flag explicit_zero_data -str readonly -lang c++ -Cpp_exceptions off -RTTI off`, with each
  unit's `-sdatathreshold`); Alchemy's PS2 layer on `3.0.3-020716-bn` (`-O4,s -sdatathreshold 1`).
  The game and the runtime were built with a build that is not public; they use the
  reconstructed compiler `2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3-p1-cp` (2.3-991202
  plus the project's patches, made by `tools/download_tools.py` with `tools/mwcc_patch/`) with
  `-O4,p -sdatathreshold 0 -lang c++ -Cpp_exceptions off`. `docs/toolchain.md` describes every
  build, flag and patch; `docs/compiler-id.md` holds the evidence. Functions that keep their
  `func_XXXXXXXX` name are `extern "C"`.
- **Function padding and alignment.** Metrowerks puts each function and each data object in its
  own section (16-aligned functions in 3.x, 4-aligned in 2.3-991202). The `main` segment has `subalign: null`, so the linker keeps every input
  section's own alignment (the assembly units are 4-aligned and laid out byte for byte).
  `tools/cc.py` also pads every function's section to 16 bytes with zeros, whatever the build, which is exactly the
  nop padding the original has before every Metrowerks function. The unit's last function
  (highest address) is padded no further than the unit's end, which `configure.py` passes
  (`--end`): the game's last function, `gfx_dma_start_gif`, ends at `0x3D8748`, where the VU1
  microcode follows unpadded.
- **Dead-stripping.** The original linker dropped every function and data object nothing
  referenced (zlib and libpng are compiled whole) and kept one copy of each out-of-line inline
  function. For files under `src/zlib/`, `src/libpng/`, `src/game/` and `src/alchemy/`,
  `tools/cc.py` keeps the functions the unit has in the original (its function files in
  `asm/nonmatchings/` and `asm/matchings/`), the data sections defining a name the original
  has (`config/symbol_addrs.txt` or a `D_XXXXXXXX`), every `.ctor` entry, and everything they
  reference except a weak function the unit does not have; it renames the rest `.dead`, which
  the linker script discards. So an out-of-line copy of an inline function that the original
  does not have here is dropped (`attrlist_add_texture_state`'s `__dt__6UnkRefFv`). A function that the
  original has but under a name the split does not know (an inline copy that survived, a
  function given a new name in C) is reported by the link as "defined in discarded section":
  give it its name in `config/symbol_addrs.txt`.
  A weak copy whose name the unit still defines through `INCLUDE_ASM` (its original first user
  is assembly) is dropped too, and its symbol made an undefined reference to the assembly
  copy. Before any weak copy is dropped, its bytes with relocated fields masked are compared
  with the original's at its name's address; a difference stops the build (log: deadcopy1).
  A template stub (an `INCLUDE_ASM` whose file is `func_XXXXXXXX.s` because the mangled name
  holds `<`) always keeps that `func_` name and gets the mangled name as a second symbol, even
  when the unit's C has its own weak copy, so game C calling `func_00106D50` links (log: ivt4).
- **Inline functions.** MWCC 2.3-991202 binds an out-of-line inline copy with ELF binding 13
  (processor-specific), which GNU ld reads as GLOBAL; `tools/cc.py` makes it WEAK, the
  Metrowerks linker's one-copy rule, before dead-stripping. A function the original defines
  `inline` after earlier functions call it (`anim2d_res_create_anim`) is emitted only where C calls it
  out of line; while that caller is still `INCLUDE_ASM`, `tools/cc.py` compiles a copy of the
  file with a reference to the function after the `INCLUDE_ASM` line (a data object it then
  drops), so the copy is emitted in the caller's place. Without it the link fails with
  "undefined reference" and a misleading "small-data section exceeds 64KB".
- **Data alignment (zlib, libpng, Alchemy).** MWCC aligns each data object's section by its
  size, but the original linker placed every `.data`, `.rodata`, `.bss` and `.vtables` object
  at least 8-aligned and every small-data object (`.sdata`, `.sbss`) at least 4-aligned. For
  files under `src/zlib/`, `src/libpng/` and `src/alchemy/`, `tools/cc.py` raises the sections'
  alignment to those minimums; code, `.init` and `.ctor` (4-byte entries, 4 apart) keep theirs.
- **Link.** GNU ld links from splat's script (`linker/main.ld`), then `objcopy -O binary` writes
  the file. The ELF header (`0x0`–`0x80`) and the section-header tail (`0x36E880`–end) are kept as
  binary blobs in the link, so the raw output is the whole executable. This is the one post-link
  step, and it is the reason the merged, unnamed load section needs no ELF rewriting: the
  output never goes through a linker-written ELF header.
- **Check.** `tools/link.py` deletes the marker `build/SLUS_209.40.ok` and the old output
  before it links, and `tools/check.py` deletes the marker again, hashes the freshly linked
  file and writes the marker only on a match. On a mismatch it prints the first differing
  offset.
- **Progress.** `tools/progress.py` runs `objdiff-cli report generate` over `objdiff.json`
  and writes the README's progress section and `progress/*.svg` from that report alone.
  Commit them after a merge when they change; resolve conflicts in them by rebuilding.
  The section ends with a readability table for the game, Alchemy and the runtime: the share
  of functions without a placeholder name (`func_`, `vfuncXX`, `script_op_<table>_<n>`) and
  with a comment just above their definition or `INCLUDE_ASM` line, and the named types and
  offset-commented fields in the part's `src/` and `include/` folders (`Unk*` and `unkXX` left).
  These read the sources as well as the report.

## C++ sections

MWCC PS2 3.0b38 with `-lang c++` (Alchemy's flags) writes these sections, each object in its
own section (tested on small classes; facts in `docs/game-engine.md` 8.2):

| Section | What | Alignment |
|---|---|---|
| `.text` | one per function, constructors and destructors included | 16 |
| `.data` | initialised objects (`.sdata` under `-sdatathreshold`) | by size, raised to 8 |
| `.rodata` | const objects, switch tables, strings (with `-str readonly`), typeinfo with RTTI on | by size, raised to 8 |
| `.bss` | uninitialised objects (`.sbss` under `-sdatathreshold`), and the 12-byte destructor-chain link of each static object | by size, raised to 8 (small data: 4) |
| `.vtables` | one per class whose key function the file defines: `__vt__<class>`, global | 16 |
| `.init` | `__sinit_<file>`, the file's static initialiser (code), local | 16 |
| `.ctor` | `.p__sinit_<file>`, one pointer to it, local | 4 |
| `.exceptix` | one 12-byte entry per function with a frame, only with exceptions on | 4 |
| `.mwcats`, `.comment` | not loaded | |

Alchemy's flags in `configure.py` (`-str readonly -Cpp_exceptions off -RTTI off`) give no
`.exceptix` and no typeinfo. The linker script discards every section it does not name.

Each of the seven Alchemy files has, in `config/main.yaml`, an empty piece
of its C unit's own section in front of each of its assembly data pieces:
`{ type: .data }`, `{ type: .rodata, linker_section_order: .data }`,
`{ type: .data, linker_section: .init }`, `{ type: .data, linker_section: .ctor }`,
`{ type: .data, linker_section: .vtables }`, `{ type: .bss, linker_section: .sbss }` and
`{ type: .bss }`. splat's `linker_section` names the input section while the piece keeps its
address order. The `.init` and `.ctor` block is cut per static initialiser
(`alchemy/<unit>_init`, `_ctor`; `init_45A440` and `ctor_45BBD4` belong to the file whose code
was dead-stripped, `init_45B6E0` and `ctor_45BBE8` onwards to the game). Checked by linking a
test class with virtual functions and a static object into `alchemy_1027D0`: its `.data`,
`.rodata`, `.bss`, `.vtables`, `.init` and `.ctor` sections each landed directly in front of
the unit's assembly piece of that section.

While a unit still has its assembly data pieces, its C object's data goes inside them
("Data placement" below); anything left in the unit's own empty slot shifts the image. When the whole unit is C, delete
the unit's assembly data pieces (`_data`, `_rodata`, `_init`, `_ctor`, `_vtables`, `_sbss`,
`_bss`) and the C object supplies them. `.sdata` and the `$gp` constant pool have no per-file
pieces yet.

## Data placement

An exact function's own data (strings, switch tables, statics, field tables, vtables, `.bss`)
links from C while the rest of its unit's data is still assembly (log: data1):
- `tools/cc.py` (`place_data`), for a unit with pieces `asm/data/<unit>_<kind>...`: every kept
  data section of such a kind gets the address that `name_data_refs` proves by comparing its
  bytes with the original through the code's relocations (and through pointers in tables, and
  by name for named objects), and is renamed `.cplace.<kind>.<VRAM>`. A kept section with no
  proved address stops the build and names the functions using it.
- `tools/link.py` passes the linker script through `tools/data_place.py`: each piece that holds
  a placed section is re-written to `build/carve/<piece>.o` with those byte ranges cut out
  (labels and relocations go to the chunks around them), and the script lists the chunks and
  the C sections in address order (`build/main.carved.ld`). A label that was inside a cut range
  becomes `PROVIDE(label = address)`, so assembly that names it still resolves.
- The C supplies those bytes; the build check proves the result. Weak template members still
  stay guarded: MWCC emits them after the file's functions.
- `$gp` float literals (log: place2): MWCC gives each literal its own `.lit4`/`.lit8` section
  and marks its load `R_MIPS_LITERAL`, where the disassembly writes `%gp_rel`. `name_data_refs`
  pairs the two (`asm_kind`), `place_data` places a literal section in any unit at the address
  proved in the program's one literal pool (the shared piece `data_46E620`), and `align_data`
  treats it as small data (4-aligned, the pool's spacing). Two C units using the same pooled
  literal both claim its address; `place_data` gives each placed literal a weak global named
  after its pool address (`D_0046E6D0`) and points its loads at it, and `data_place` keeps the
  first copy in link order, checks a later copy's bytes, and leaves it to `/DISCARD/`, so its
  loads reach the one copy by name (log: ivt4).
- Game units (log: place2): a game unit with no data pieces of its own has its data in the
  shared pieces (`asm/data/data_XXXXXX`, `bss_XXXXXX`); `place_data` places every kept data
  section of such a unit there. `data_place.py` keeps a piece's alignment on its first chunk
  (`data_43DB24` follows zlib's `inftrees.c` data, which ends unaligned).
- All-zero local initialiser templates (log: tmpl1): our 2.3 build emits them in `.data`, the
  game's put them in `.bss` (`docs/toolchain.md` 5.12). `name_data_refs` accepts an anonymous
  (`@NNN`) all-zero `.data` object without relocations at the `.bss` address the original's
  operand gives, and `place_data` makes that section a `.bss` one (`.cplace.bss.<VRAM>`), so it
  is cut out of the shared `bss_XXXXXX` piece like any placed `.bss` object.

## Numbers and pointers in data

The split decides from a word's value alone whether it is a pointer (`docs/toolchain.md` 12,
"Data words"): a number equal to a function or label address becomes `.word name`, and a pointer
to an object without a label stays a number. The bytes match either way, but the relocation is
false: the build would break once code moves, and `tools/rename.py` would rename a number.
`tools/reloc_scan.py` (after `configure.py --split`) lists both kinds:
- default: objects whose symbol words are probably numbers, ranked `certain` (more address-range
  numbers than symbols, and every value a multiple of a common step such as 0x800) or `maybe`.
  Read the words and the C users the row names; for a table of numbers add
  `D_X = 0xX; // can_reference:False` (or the attribute on the object's existing line) to
  `config/symbol_addrs.txt`.
- `--reverse`: numbers in pointer tables (and every `.ctor` piece) that land on a function, a
  label or inside an object. Give the target a label line in `config/symbol_addrs.txt`; for a
  pointer into the middle of an object use a `config/reloc_addrs.txt` line instead.
- `--outside`: symbols the split put in no section (`config/undefined_syms_auto.txt`). One past
  16 MB or below the load address is a constant: `config/ignored_addrs.txt` bans that range.

Re-split and check the OK line after each batch. A first pass (log: relocscan1) marked 45 number tables
(data_3FE1E4, data_416C18, data_43DB24; `D_00409800` held 0x358000 as `script_op_nop_417200_126`), labelled
the 13 static initialisers the game's `.ctor` entries point at and three runtime type records,
and banned 0x00FFFFFF and 0x10000000 upwards.

A label invented inside a table of numbers (one no code, C file or data word names) goes in two
steps (log: relocscan2): a `size:` on the table's real start, taken from its users, so the
analysis makes no label inside it and `can_reference:False` covers the whole table; and an
`ignore:true size:0x4` line for the invented address in `config/ignored_addrs.txt`, so a word
elsewhere with that value stays a number. Inside a string or a jump table the ban alone is enough
(data_43DB24's SDK strings, jtbl_004401E0; log: relocscan3); the labels left there without users
are structural (pads after sized jump tables, a string end, the unreferenced "sc_off" strings).
A new size can turn a number elsewhere into
`table + offset`: diff the data file before and after the split (D_003FE5A8, code stored as data,
needed `can_reference:False` once D_004027B0 had a size). Where C names byte labels inside the
table (D_0040C810's records) give no size, which would fold them away; the ban alone is enough. The VU1 microcode's labels come from `tools/vu1_symbols.py`, which writes them
`can_reference:False`.

A label `config/undefined_syms_auto.txt` also lists gets an absolute value from the link script
(`docs/toolchain.md` 12). An entry point of hand-written code (an eret target, a handler a
syscall table names) takes `type:alabel` on its line, so the split starts a hand-written function
there (D_0028B740, D_0028B780, D_0028B880, D_0028B97C). A byte label inside a table C indexes
folds through a `size:` on the table (`g_bit_masks + 0x2`). A lui/addiu pair the split matched
across two registers gets `reloc:MIPS_NONE` for both instructions and a ban (D_00200001).
A jump target inside a hand-written function (`_start`'s .bss-clearing loops, func_002791DC,
func_00279208, func_00279228) takes `type:label`, so it is a local label in sdk.s and leaves
`undefined_funcs_auto.txt`. A symbol the linker defines takes `defined:True`, which keeps it
out of `undefined_syms_auto.txt`; `tools/split.py` then assigns it in `linker/main.ld` right
after its segment's `SEG_BSS_END = .;` (crt0's `_end` at 0x50AB80, which `_start` clears
.bss up to and passes to InitHeap; still `_end` until the merge applies its rename row),
and stops the split if such a symbol is not at the end of a segment's .bss.

## Targets

| Command | What it does |
|---|---|
| `ninja` | Build, check, progress report |
| `ninja build/SLUS_209.40.ok` | Build and check only |
| `ninja progress` | Progress report (needs a passing check) |
| `python configure.py` | Write build.ninja; split first only when what the split reads changed (`tools/split_key.py`) |
| `python configure.py --split` | Split again whatever the key says |
| `bash tools/lane/ok.sh` | A lane's quick OK: `configure.py`, then the venv's ninja on `build/SLUS_209.40.ok` at `-j2` |
| `python tools/split_check.py` | Report split problems: fallthroughs, branches leaving a function, unused seeds |
| `python tools/unit_bounds.py --region game --list` | Data-reference evidence for file boundaries |
| `python tools/unit_ties.py START END` | Tests whether an Alchemy unit can be cut: literal ties and section order per cut position (`docs/units.md` "Open questions") |

## objdiff

`objdiff.json` has one unit per split unit. For a C unit the target object is the unit's
original functions assembled together (`tools/expected.py`, in `build/expected/`) and the base
object is the C file compiled on its own with `NON_MATCHING` defined, so `INCLUDE_ASM`
functions are absent and count as not matched (`build/objdiff/src/`). Assembly units have a
target and no base. Open the project folder in the objdiff GUI, or run
`build/tools-shared/objdiff-cli.exe diff -p . -u alchemy/alchemy_1027D0 <function>`.

Relocations count: `objdiff.json` sets `functionRelocDiffs` to `name_address`, so the report
and the diffs compare each relocation's target name and addend (objdiff's report ignores them
by default). The original's functions name their data `D_XXXXXXXX` (or a name from
`config/symbol_addrs.txt`) and leave it undefined; a C function's own literals, tables and
statics are defined in its object under the compiler's names (`@123`). `tools/cc.py --base`
therefore compares each such object, byte for byte and through every pointer inside it
(string tables, jump tables), with the original image at the address the original
instruction uses; where they agree it points the relocation at the original's name and
addend. A function whose code matches scores 100% only if its literals match too: a string
with one wrong character scored 99.4%.

## Decompiling a function (outline)

1. Find the unit in `src/` that holds the function's `INCLUDE_ASM` line.
2. Replace that line with the C. `ninja` must still print the OK line. Alchemy units compile
   as C++, so until a function gets its real (mangled) name, keep the `func_XXXXXXXX` symbol
   with `extern "C"`. This was tried once on `func_001D0010` (a three-instruction getter): the
   build stayed byte-identical and the report counted it as linked.
3. A function that matches alone but cannot go into the build yet stays as
   `#ifdef NON_MATCHING` C followed by `#else INCLUDE_ASM(...) #endif`; the progress report
   counts it as matched one by one, not linked. In a unit whose data is still assembly (every
   Alchemy file today) that is the rule for any function with data of its own:
   `docs/matching-notes.md` "Working in a big unit".

To turn an assembly unit into C, change its type from `asm` to `c` in `config/main.yaml` and run
`python configure.py --split`: splat writes `src/<unit>.c` with an `INCLUDE_ASM` line per
function (it never overwrites an existing C file).

## Alchemy headers

`tools/alchemy_meta.py` generates the headers in `include/alchemy/` (one per class, with the
line `/* Generated by tools/alchemy_meta.py ... Do not edit. */`), `config/alchemy_names.txt`
and `docs/alchemy-classes.md` from the original's class metadata. Lanes add what the metadata
does not have by hand, and mark every such line or block with `/* hand */` (or `hand: note`) in a comment (a
comment of its own, or inside the generated one: `/* 0x20 igObjectRefMetaField (hand:
counted reference) */`):

```
    virtual int getButtonCount() = 0; /* 0x58 */ /* hand */
    /* hand. Adds the new reference before releasing the old one (...).
       ... */
```

A plain run never writes a header with such a mark, nor a hand-written one (no "Generated
by" line, `igArkCore.h`): it keeps them, writes their generated versions to
`build/alchemy_meta/include/alchemy/` and lists them, to merge by hand. `--force` overwrites
the marked headers too. A hand edit without the mark is lost on the next run, so mark it in
the commit that makes it.

Virtual signatures carry down the class tree. A run reads the virtual declarations of the
tracked headers first: a slot whose declaration a lane changed from the generated
`void vfuncXX(); /* 0xXX placeholder, ... */` keeps that signature in its class, and every
subclass that sets the slot declares the override with the same signature
(`/* 0x58 override; signature from igAttr */`). So giving a base slot its signature is one
hand edit in the base header and a rerun; the unmarked subclass headers follow. A kept
subclass header does not: its generated version has the new lines, and
`python tools/merge_overrides.py [--dry] [--mark LANE]`, run after the generator, copies the
missing or changed override lines into the kept headers (marked `hand`, default
`hand: toolsfix6`), printing `CONFLICT` for a kept signature that differs and `OTHER` for what
it leaves. Rerun the generator afterwards; a second `--dry` should insert 0.
Copied override lines keep their `signature from` comment, so a later run still takes their
signature from the base.

## Lanes

A lane works in its own git worktree. From the worktree's root:

```
bash tools/lane/setup.sh LANE BASE
```

checks that HEAD contains the commit `BASE`, hard-links `orig/SLUS_209.40` from the main
checkout (it copies the file and says so if the link fails), copies `binutils`, `mwccgap`,
`mwcps2` and `objdiff-cli.exe` from the main checkout's `build/tools-shared/`, creates the
venv, splits, builds, and saves the objdiff report as `build/LANE/report_start.json`. It
ends with `SETUP OK`. It refuses to run in the main checkout, which needs
`tools/download_tools.py` and `tools/extract.py` first.

On its first run in a worktree, `tools/lane/reuse_build.py` starts the lane from the main
checkout's build instead of an empty one. Every file of the worktree with the same bytes as
in the main checkout gets the main checkout's mtime and every other file the current time;
then `asm/`, the split stamp, the objects and `.ninja_log`/`.ninja_deps` are copied (copies,
with their mtimes; the main checkout is only read). After `configure.py`, each build log entry
whose hash is that of the worktree's command with the main checkout's root in place of the
worktree's (the main checkout built it with the same command) gets the worktree command's
hash. Lanes build with the venv's ninja 1.13, whose log is version 7 (rapidhash). A main
checkout built with an older ninja on the PATH (1.12 writes version 6, hashed with
MurmurHash64A) would have its log deleted by ninja 1.13 and every output rebuilt, so `post`
checks the version 6 entries with MurmurHash64A and writes the log as version 7; if not one
entry checks out, or the log has another version, it leaves the log alone and the lane gets a
full build. So ninja makes the same decisions it would in the main checkout: it rebuilds what a lane
changed, what is stale or missing there, and anything built with another command (a compiler
or flag change). The split is skipped when its inputs are the same and the main checkout's
split is current. Disk per lane is the same as with a full build (about 75 MB `asm/` and
75 MB objects, besides the 97 MB of tools). A lane set up from the main checkout's head takes
about 40 to 60 s, of which the first build is about 10 s (the link and the check, which the
gates always run again). The objdiff objects (`build/objdiff/`, `build/expected/`) are
carried over when the main checkout's build log has them, that is when one of its builds
included the default target or the gates; otherwise each lane builds those (about 30 s). The
setup prints `reuse: N build log entries carried over`; a `left alone (full build)` line there
means the lane is building everything (about 2 to 5 minutes).

`bash build/LANE/gates.sh` runs `tools/lane/gates.sh LANE`:

1. deletes `build/SLUS_209.40` and its marker, builds them again and requires the OK line;
2. builds the objdiff objects and writes `build/LANE/report.json` (it does not run the
   progress target, so `README.md` and `progress/` stay untouched);
3. runs every `tools/*_check.py` that takes `--no-detail`, with that flag. Scripts without
   it, such as `split_check.py`, are reports and are skipped. It prints every `WARN` and
   `HIT` line cut to 220 columns, other unexpected lines, a count of list entries to remove
   and each gate's summary; the full output is in `build/LANE/gate_NAME.txt`. A finding
   `config/gate_known.txt` lists prints as KNOWN; its fingerprint stays the same through
   renames and folded relocations (`tools/README-gates.md`, "Known findings");
4. runs `tools/score.py build/LANE/report_start.json build/LANE/report.json`, which pairs
   functions by unit and address, lists those that got better or worse, and fails on any
   regression.

It ends with a `GATES LANE: ...` summary line and `EXIT <code>`; the build's log is
`build/LANE/gates.log`. `gates.sh LANE --baseline` saves a new `report_start.json`.

The checkers read our functions from the objdiff base objects, which compile every guarded
draft and leave out the `INCLUDE_ASM` lines of guarded functions. Under `-inline auto` that
can change what a draft inlines (`docs/toolchain.md` 5.6): `camera_node_set_points` inlines
a later callee in the base object and calls it in the linked object. `equiv_check.py`,
`behav_check.py` and `defuse_check.py` therefore take `--object PATH` (with `--unit` and
`--function`) to read the function from another object. `bash tools/lane/trycheck.sh UNIT
FUNC [DRAFT]` puts FUNC's draft in bare (its guarded region, or a try.sh block file, through
`tools/lane/bare.py`), builds the linked object `build/src/UNIT.c.o`, runs the three on it,
restores the source and rebuilds the object; data addresses come from the last link's map.
The merge runs `bash tools/linkcheck.sh` after the gates. It does this for every function in
`config/linkcheck.txt` and ends with `LINKCHECK: N checked, clean C, flagged F` and
`EXIT <code>`. For a function listed there, its lines decide, not the gates' lines on the
base object: on the base object `equiv_check.py`, `behav_check.py` and `defuse_check.py`
print it as `LINKED` (counted in their summary lines, hidden by `--no-detail`), never as
WARN, SOFT or HIT, and it never sets their exit code. Their `--object` runs, which are
`linkcheck.sh`'s own, do not read the list, so `linkcheck.sh` still exits 1 when its check
of such a function fails (and also when a checker printed LINKED there).
`python tools/linkcheck_test.py` tests both sides with a stand-in for `trycheck.sh`, and
`python tools/inline_hold_test.py` checks the compiler rule behind it.

For the OK line alone, a lane runs `nice -n 19 bash tools/lane/ok.sh`. It runs
`configure.py` and then the venv's ninja at `-j2` on `build/SLUS_209.40.ok`, and prints the
check's line, the number of units compiled and the time of each step (log `build/ok.log`).
Use the venv's ninja (`build/tools-shared/venv/Scripts/ninja.exe`), never a plain `ninja`:
an older ninja on the PATH (1.12 here) reads the venv ninja's version 7 build log as "too
new", deletes it and rebuilds everything.

`configure.py` splits only when what the split reads changed: `tools/split_key.py` hashes
the split's inputs (the yaml, the config lists, `tools/split.py`, `tools/fix_asm.py`, the
original, splat's version) and, per `src/` file, the function definitions, `INCLUDE_ASM`
calls and `INCLUDE_RODATA` calls splat finds in it, with splat's own functions. It compares
the hash with `build/split.key`, written at the last split. An edit inside a function body
keeps the key; removing or renaming an `INCLUDE_ASM` or editing `config/` changes it.
`configure.py --split` still splits every time. A split rewrites every file under `asm/`,
`assets/` and `linker/`; `configure.py` gives each file whose bytes did not change its old
mtime, and each C unit's compile, objdiff base and expected object depend on
`build/split/UNIT.stamp`, a hash of the unit's own asm (`asm/nonmatchings/UNIT`,
`asm/matchings/UNIT`, `asm/data/UNIT_*`) and of the config files `cc.py` reads
(`functions_seed.txt`, `vu1_symbols.txt`, the yaml). The stamp is
rewritten only when that hash changes, so a split rebuilds only the units whose asm changed
(before the change it rebuilt all 90; log: buildspeed1).

`config/symbol_addrs.txt` is not in that hash (tools5): every rename edits it. `cc.py` records
what each compile looks up in the symbol files (a name's address, whether `symbol_addrs.txt`
has a name, the name at an address) with the answers, in `OBJECT.syms` beside the object;
`configure.py` answers the same lookups against the current files and writes
`build/split/UNIT.syms`, on which both compiles of the unit depend, only when an answer
changed. A rename therefore rebuilds the units whose asm names the symbol and the units whose
compile looked it up: a rename inside game_33D360 compiled that unit only, every object
byte-identical to a full rebuild. A unit with no record yet (never compiled since) depends on
the whole files' hash.

The split still reads `symbol_addrs.txt`, but a rename no longer costs a split (tools6).
`split_key.py --dump` saves what the split read (`build/split.inputs.json`), and when the key
changes `configure.py` first asks `tools/split_rename.py` whether the change is only names:
every other input byte-equal, the same symbol lines in the same order with the same addresses
and attributes, new lines (anywhere in the file) only for `func_`/`D_` addresses (log: tools9)
splat had named (rename.py's added lines), and each `src/` file's functions and `INCLUDE_ASM`/`INCLUDE_RODATA` calls the old ones
with the new names. Then it replaces the names as whole tokens in `asm/` and the split's
`undefined_*_auto.txt` (and in `linker/main.ld`'s `NAME = .;` lines; log: tools9), renames the
files named after them, and writes only the files that change. Anything else (a removed line, a new address, a name that changes its quoting or its
kind of file name, a C function renamed without a symbol line) prints `not a pure rename
(...)` and splits. Defined functions that cannot be symbol names (`igFoo::bar`, `*name`) are
left out of the comparison: splat uses that set only to mark symbols of the same name defined.
<!-- rename: keep -->Three test rows (`func_002A8B30`, `layer2d_model_init`, `D_003EC720`): `configure.py` 123 s
-> 11 s, then the OK build 21 s. A virtual family of 15 rows on top (`slotfam.py --rows
vfunc30__6igAttrFb ...`<!-- rename: end -->, 25 asm files rewritten, 15 renamed): 8 s. Both times `asm/`,
`linker/`, `build/split/` and both `undefined_*_auto.txt` were byte-equal to a full split of
the same inputs. `--split` still splits. Undoing the rename of a seeded `func_` (which removes
its symbol line) goes in place too (tools7): the name goes back to `func_A` and the seed's
`func_A` line leaves `undefined_funcs_auto.txt`. <!-- rename: keep -->`func_002A8B30`<!-- rename: end -->
named and then undone gave `asm/`, `linker/`, `build/split/` and both `undefined_*_auto.txt`
byte-equal to a full split. A removed data line, or any other removed line, still splits. The
test rows and the family above are quoted between keep markers, so `rename.py --apply` leaves
them as written ("Renaming symbols", step 2).

mwccgap assembles each `INCLUDE_ASM` function with its own `as` process; `cc.py` keeps the
objects in `build/ascache/`, keyed by a hash of the assembler, its flags, `include/mwccgap.inc`
with the files it includes and the function's assembly, so a unit whose asm did not change
assembles nothing again (alchemy_1169E0 17 s to 12 s; a full rebuild at -j2 83 s to 50 s, every
object byte-identical). Deleting the folder is always safe.

Times at idle priority with `-j2` and other lanes running (buildspeed1), for an edit inside
one game unit: `configure.py --split` then ninja took 84 s and 224 s before; `ok.sh` takes
4 s and 17 s (19 s when the key changed and the split ran: 97 s). An edit to
`include/common.h` (all 90 units compile) takes about 71 s of ninja.

Shared inputs in the main checkout's `build/tools-shared/` (gitignored, regenerated from
the split):

- `m2c/<unit>/<function>.c`: m2c drafts from `python tools/m2c_drafts.py` (m2c at a
  pinned commit, installed into `m2c-src/` on first use). A function m2c could not
  handle has a one-line `<function>.txt` instead; `m2c/summary.tsv` lists the status of
  each. Drafts are a starting point: in a function without a switch, `jr $reg` was
  drafted as a call followed by a return.
- `m2c-typed/<unit>/<function>.c`: the same drafts made with the project's headers as
  m2c's context, so they read `entry->pose.t.pos.x` and `g_stage->entries` where the
  untyped ones read `arg0->unk34`, and call named functions with their prototypes.
  `python tools/m2c_context.py --check` writes the context (`build/m2c_context/context.c`
  and `fields.json`, from clang's view of every header, see "Field references from clang")
  and checks m2c's own layout of each struct against clang's; then `python
  tools/m2c_drafts.py --context --jobs 2 [--region game]` (Alchemy's 584 functions in
  150 s; m2c keeps its parse of the context in `context.c.m2c` beside it). A function the context makes m2c fail on is drafted again without it, marked
  `/* untyped: ... */` at the top and `untyped` in `summary.tsv`; `--compare [--against
  DIR]` counts, per region, raw offset accesses, named members, guessed prototypes and
  `?` types before and after. The context is not a text rewrite of the headers (pycparser
  reads C only): each named record is written from clang's record layout, its fields at
  clang's offsets and the gaps as `char unk_XX[n]`; a class's vtable pointer becomes
  `void *__vtable` and its base classes are flattened in; `igRef<T>` is `T *`, a
  function pointer `void *`, an enum `s32`; a field with no C spelling (another template,
  a bit-field) is left as unknown bytes. m2c's names and types in a typed draft are still
  not evidence of the original source: the field names are ours, from `include/`, and
  m2c picks a field by its offset.
- `python tools/fieldxref.py TYPE.FIELD|TYPE+0xOFF`: every use of a field, the C units'
  (through `fieldref.py`) and the typed drafts' of functions still in assembly, one line
  each as `unit function line read|write|address source`. A draft use counts when the
  object's type resolves to the record (or a class derived from it) through the draft's
  declarations, casts and the context's field types; `draft?` marks one whose type did
  not resolve but whose field name no other record has. `TYPE+0xOFF` also finds m2c's
  `unkOFF` for an offset no field names yet.
- `twins.tsv` from `python tools/twins.py`: functions with an identical body, exact and
  with relocation fields masked (jump targets, `%hi`/`%lo`/`%gp_rel` immediates, branches
  leaving the function). Matching one member of a group gives the others' C up to the
  symbols they use.

## Renaming symbols

Names go through `config/renames.tsv` (`old<TAB>new<TAB>kind<TAB>lane<TAB>evidence`, kind
`function`, `data`, `type` or `field`, a block per lane opened by `# LANE, DATE`); the style is in
`docs/contributing.md` "Naming". Naming lanes add rows and comments; the merge applies the rows:

1. `python tools/rename.py --list` prints each row as applied, pending or refused, with the
   reason (an invalid or already used new name, two rows for one name, an old name found
   nowhere, a game function renamed to `func_...`). A row with nothing left to do prints as
   `stale` instead (rentool1): a type row whose old and new names are both gone from the code,
   or a field row whose struct is gone (a fold took the type into another one, as an earlier fold's (log: fold4)
   `BoardView` into `Board`), and a second row for a name an earlier row already applied
   (`stage_light_get_transform`). A field row written on a type's old name follows the type row to the new
   one (`UnkFileReq.unk0C` is `FileReq.data`). The table merges as a union, so a row deleted
   on main comes back from a branch that still has it; a row whose old name is gone (no symbol,
   no word of code) and whose new name is in place counts as applied, and neither blocks nor is
   blocked by another row giving the same new name (log: tools4; the review row
   `actor_can_use_effect` -> `actor_can_use_card_effect` beside the `actor_can_use_card_effect` row; log: bigname1).
   Two live old names given one new name are still refused. `--apply` prints `stale:` lines apart from
   `refused:` ones, so the merge's `grep ^refused` shows only rows that need a fix.
   A row whose old name a change removed before the row was applied (log: fold15; a fold made `D_004FE966`
   and `D_004FE96A` fields of `g_board_marker`) is retired, not deleted, since a deleted row
   comes back through the union merge: add a last column `retired: why`. `--apply` and `--check`
   skip it without a word, `--list` prints the reason, and an unmarked copy of the same row
   (old name, new name and kind) that a merge brings back is retired with it (gatefp2).
2. `python tools/rename.py --apply [--lane L] [--skip-units U,U] [--dry-run]` replaces the old
   names as whole words in `config/` (except the generated `functions_seed.txt`,
   `sdk_names.txt`, `alchemy_names.txt` and the split's `undefined_*_auto.txt`), `src/`,
   `include/` and the active docs. A splat name without a line in `symbol_addrs.txt` gets one
   there. A `type` row rewrites the mangled forms too (<!-- rename: keep -->`__ct__8UnkStageFv` becomes
   `__ct__5StageFv`<!-- rename: end -->). Logs keep the old names; `docs/proposed-names.md` rows are marked
   "applied (rename.py)" and `docs/renamed-symbols.md` is written again. The stale
   `build/expected/` and `build/objdiff/` objects of the units whose asm named an old symbol are
   deleted. `--lane` takes a lane or a block name; `--skip-units` leaves out the rows defined
   in, or named by the C or asm of, units that open lanes are still editing.

   An example a doc quotes on purpose (a tool's old and new names, a test row) goes between
   two HTML comments, `<!-- rename: keep -->` and `<!-- rename: end -->` (tools7). `--apply`
   leaves the text between them as written, member edits included, and `--check` skips it;
   only the words `rename: keep` and `rename: end` are matched, so a C comment works the same
   in a source file, and an opening marker without an end keeps the rest of the file. This
   section's examples are kept that way.

   A `function` row whose old and new names are the same C++ member mangling with another
   member name (<!-- rename: keep -->`vfunc84__11igLongTimerFv` to `getResetTime__11igLongTimerFv`<!-- rename: end -->) is renamed in
   the source too. A virtual keeps one name across its hierarchy, so the member is renamed in
   every class that declares it below the topmost base that declares it (the family): the
   declarations in the class bodies (headers and unit-local classes), `Class::member`
   definitions and qualified calls (`Class<Args>::member` and `x->Base::member(` too; log: tools7),
   and the calls `obj->member(` / `obj.member(` / `member(`
   whose object's class is in the family or derives from its top. The object's class comes from
   `this`, a local or parameter declaration (`igRef<T>` and `igRef<T>*` too), a field of the
   enclosing class, a global (the file's own declaration first, then a header's), a cast
   `((T*)x)` or `(*(T**)(x))` or a function's return type, followed through each `->field`,
   `.field`, `[i]` and `->method(...)` of a chain (`a->f()->g(`, `(x = T::instantiateFromPool(p))->`)
   with the fields of the file's own view of a type first, then the declared return types of
   the members; inline bodies in a class body resolve against that class, and `typedef struct
   X {` bodies count as classes. A resolved class that cannot have the member (no class in its
   chain declares it) counts as unknown. The whole family is refused (and printed) when the
   rows give it several names, when one of its classes has a `member__...` symbol without a
   row, when a family class already has the new name, or when a call's object class is unknown
   and other classes declare the same member (a call inside a `#define` body stays unknown).
   A new name that a family class or a base already gives a member function is an overload
   and goes through (log: tools7; igMemoryPool's 0xC4 `alloc(size)` beside 0xC8's `alloc(size,
   align)`) when every `name` in that class body is a declaration whose parameter types
   rename.py can spell as CodeWarrior mangles them (`unsigned int size, unsigned short align`
   is `FUiUs`; built-in types, pointers, references, `const` and classes with a body; since a later change (log: tools8)
   also the typedefs of the class's header and the headers it includes, `u32` and
   `igUnsignedInt` as `Ui`, and a template's parameter as the row's instance argument, `T` as
   `P8igObject` for `igTDataList<P8igObject>`) and none of them, nor of the class's `name__...`
   symbols, has the family's signature. A field of that name, an inline body or call in the
   class body, a template type (`igRef<T>`), a `const` on a typedef'd pointer, a default
   argument or the same signature still refuses the family. A parameter with the new name
   (`vfunc7C(bool wait)` becoming `wait`) and its uses in that inline body are no member
   (log: avname5). log: tools8
   The build checks the rest: a call left out or renamed wrongly does not compile, and an
   overload that changes which member a call picks changes the linked bytes.

   `python tools/slotfam.py [--unnamed | --named] [--family SYM]` lists these families as
   rename.py sees them (from the scripts; log: tools5, avname1): the introducing class and slot
   (`vfuncXX`, or the `vfuncXX__` row that named it), every symbol with its address, and the
   calls on an object of a family class per unit (counted per family, not per slot number), or
   why rename.py would refuse the family. Unnamed families come first, ranked by symbols plus
   calls; the whole list takes about 40 s (`--no-calls` skips the count).
   `python tools/slotfam.py --rows OLD NEW --lane L --evidence TEXT >> rows.tsv` writes the rows
   for OLD's whole family, NEW being the member name (`setFlagBits`): the introducing class's
   row with the evidence and an "override of ..." row for every override.

   A template instance's members take rows in CodeWarrior's mangled form, the arguments inside
   the class length (<!-- rename: keep -->`vfunc58__35igTNonRefCountedObjectList<6igAttr>Fv` to
   `getElementMeta__35igTNonRefCountedObjectList<6igAttr>Fv`<!-- rename: end -->; log: rentool1). The instance belongs to
   its template's family (`template <class T> class igTObjectList : public igObjectList {` is a
   class body like any other), so the instances, the template body and its base are renamed
   together, and every instance needs a row. Once a family is applied, its own classes carrying
   the new name is no clash (re-applying converts old-name code merged later); a base above the
   family that has it still is.

   A `type` row whose old name carries a unit, `UnkSlot4@game_317E20`, renames that local type
   in the unit's own source only (`src/.../game_317E20.c`), for a local name two units use for
   different objects (ruling read5). It is applied once the new name is a word in that file and
   the old one is not; `--check` looks for the old name in that file only. It is refused when
   the old name is not a word in the unit, when the new name is already a word in the unit or
   in `include/` (another unit's own local type may carry it: two units' views of one object,
   as game_337FF0's `Image2DBank` and game_2B7750's `UnkBank`; log: rentool1), or when the old name is part of a C++ mangled name (the symbol files are shared
   by all units: rename such a type by hand).

   A `field` row, `BoardView.sizes<TAB>grids<TAB>field`, renames a struct field (fieldren1).
   The declarator is renamed in every definition of the type (header and unit-local views of
   that name; `BoardView.unk45@game_2BB7A0` limits the row to that unit's source), and so is
   each access `x->sizes`, `x.sizes`, `&x->sizes`, or a bare `sizes` in a member function of the
   type or a class derived from it, whose object resolves to the type the way member calls do
   (above; struct-value globals such as `extern "C" CardManager g_card_manager;` and `typedef
   struct A B;` views resolve too). A member of an anonymous struct or union, `struct { ... }
   stats;`, is typed as the nested body `Owner::stats` (renamefast1): `tmp.stats.unk140` on
   another struct's view no longer blocks the row, and a field inside a nested body of the type
   itself (`actor->fields154.x`) counts as the type's. A file only counts when it sees a
   definition of the type (its own, or one in a header it includes), and that view must declare
   the field; offset comments stay, comments are not touched. The row is refused when the new name is already a
   field of the type (or of a base), when the field is declared twice in one body (a nested
   struct: rename it by hand), when an access's object cannot be resolved and another struct the
   file sees has a field of that name (the accesses are listed), or with `--skip-units` when an
   access lies in a skipped unit. It is applied once the type's definitions declare the new name
   and not the old; `--check` lists the accesses still resolving to the old field.

   When accesses stay unresolved and clang is available (`$CLANG` or `clang++` on PATH; set
   `RENAME_NO_CLANG=1` to leave it out), `tools/fieldref.py` settles them (log: rentool1; "Field
   references from clang" below): an access clang gives to the field is renamed, one it gives
   to another field is left alone, and only one clang never saw (an `#if 0` block) still
   refuses the row. A text hit clang gives to another field refuses the row. The two (log: clangref1)
   rows (`ActorBase.cost`, `ScriptState.value`) apply this way; the first such run parses
   every unit (about 30 s, cached in `build/clangast/`).
3. `python configure.py` (a rename needs no `--split` since a later change, log: tools6: `tools/split_rename.py`
   rewrites `asm/` in place), `ninja build/SLUS_209.40.ok` (the OK line), then
   `python tools/fnindex.py`.
4. `python tools/rename.py --check` lists any applied row's old name still in those files and
   exits 1, and an applied member row's old member left in a qualified call or definition
   (<!-- rename: keep -->`x->igTDataList<igObject*>::vfunc44()`<!-- rename: end --> after slot 0x44 became `clean`; log: tools7) on a row's
   class or one derived from it. It also lists an unqualified call left with the old member
   (`obj->old(`, `obj.old(`, a bare `old(` in a member function; log: tools8) when the object's class
   resolves as the apply step types it (a field typed `igTDataList<...>*` counts as the template)
   and that class's chain holds a row's class or a base declaring the new member, but no class
   declaring the old one (such a call names another member). After merging a lane that wrote code with old names, `--apply` converts them (it is
   idempotent). Each run takes well under a minute (log: renamefast1; the names a file holds are found
   as whole tokens first, and the member and mangled-name patterns run only near a literal hit).

`tools/score.py` maps a baseline's names through the TSV, so a renamed function pairs with
itself. The fingerprints in `config/gate_known.txt` write every name the linked build places
as its address (scheme 2; `tools/README-gates.md`, "Known findings"; log: gatefp1), so renaming a
function, a callee or a global, or folding a split label into an object plus an addend, keeps
an entry KNOWN. equiv_check also compares data symbols by the address an access reaches through
a base register holding a known address (gatefp2), so a field written where the game reads a
label, or the reverse, is a `NOTE` and not a finding to list. A name the build does not place (a local static) is mapped back to its first
name through the TSV's rows; renamed without a row, or when the C itself changes, the entry
prints as WARN with a new `[fp ...]`: check the finding is the same and copy the new
fingerprint. `--tsv FILE` reads the rows from
another file (for testing the refusals).

Naming lanes start from `python tools/namepack.py UNIT [UNIT ...]`, which writes
`build/namepack/UNIT.txt` from the split: the unit's functions callees first, each with its
address, size, state, current and proposed name, callers and callees (with their units), the
globals it reads, writes or takes the address of, the strings it references, the handbook lines
that name it and the comment above it. It quotes the game's strings, so it stays under `build/`.

`python tools/namefill.py [--pass N] [--out FILE] [--sample K] [--write]` proposes rows for
functions no lane has read, from structure the code already proves, one pass at a time. Each
pass writes `build/namefill/PASS.tsv` (the TSV's columns, the tool's lane, the evidence in the
row) and `PASS.skipped.tsv` (the candidates it left out and why). Pass 1 (`slots`) gives an
Alchemy `vfuncXX__<class><sig>` the member name the other functions of the same virtual carry
(same slot, shared with a base's vtable in `tools/alchemy_meta.py`'s model), for asm-only
functions only. Pass 2 (`ops`) names a `func_` whose only reference is one entry of a table a
dispatcher indexes with `g_script_subop` `script_op_<table address>_<index>` (decimal index).
Pass 3 (`accessors`) names a C function whose whole body reads or writes one named field of a
named type `<type>_get_<field>`/`<type>_set_<field>` (a setter may store `*param`); a field
named by its kind and offset (`ref10`, `bit6`) counts as unnamed, and an Alchemy reflected field
`_name` gives `ig_<class>_get_<name>` without the Hungarian prefix (`igImage::_pClut`:
`ig_image_set_clut`). Pass 4 (`forwards`) only reports
functions that are a single tail jump to a named function. Pass 5 (`alchemy-accessors`) names
an Alchemy virtual `get<Field>`/`set<Field>` when the class that introduces the slot has a body
of `jr $ra` and one load into `$v0`/`$f0` or one store of `$a1`/`$f12` at an offset where a
reflected field of the class or a base sits (the header line names an `ig...MetaField`), with
the load or store width of the field's type and a signature that fits (no argument for a
getter). The name is the field's without its underscore and its Hungarian `b`/`p` prefix
(`_resetTime` gives `getResetTime`, `_bBlendingEnabled` `getBlendingEnabled`); every override of
the slot takes it. When the base declares the slot pure, the slot is named only if every
override is the same accessor in two classes or more. Its rows all have C++ bodies, so
rename.py's member renaming applies them. Pass 6 (`strings`) names an Alchemy `func_` or
`vfuncXX__<class>` from its own assert or error string: the strings it references (`.asciz`
under a `dlabel` in `asm/data`) name exactly one `igClass::method`, no other function
references them, and the class has no `method__...` symbol yet (else the string came inlined
from that method). A vfunc of the same class keeps its class and signature; a C-linkage `func_`
becomes `ig_class_method` in snake_case (as `ig_object_release`). Pass 7 (`nops`) names an empty
handler `script_op_nop_<table>_<index>` (ruling read18): a `script_op_<table>_<index>` or
`func_` that is one entry of a code table whose address a game function takes while it reads the
script's argument bytes and calls through a register, and whose whole asm body sets `$v0` to a
constant and returns, at most after moving `g_script_pos` forward by a constant (the row gives
the value and the bytes skipped). A handler in several entries is left out. Each pass skips the units in `SKIP_UNITS`
(hand-named by open lanes), old names that already have a row and new names in use. `--sample K`
prints K seeded random rows for the precision check (read their bodies and callers); `--write`
appends one checked pass to `config/renames.tsv` as a `# LANE, DATE` block. Then
`python tools/rename.py --apply --dry-run` must refuse none of them.

`python tools/namefill.py --report [FILE]` writes `build/namefill/placeholders.txt`: for each
game unit, the functions still under placeholder names (`func_`, `script_op_<table>_<n>`,
`vfuncXX`) with address, size and state (C, guarded, asm), after a table of the units by
placeholder bytes left. It reads the split, so run it after `configure.py --split`.

`tools/anames.py` does the same work for Alchemy (log: anames1), also after a split:

- `--survey [FILE]` sorts every Alchemy function still under `func_X` or `vfuncXX` by the
  evidence that exists for it (vtable slot, only caller, accessor, thunk, empty or constant body,
  strings, meta calls, a named twin) and writes `build/anames/survey.txt`. A template member's
  asm file is named `func_ADDR`, so the tool takes each symbol from the file's `glabel` line.
- `--names [--sample K] [--write]` proposes rows for C-linkage copies of the meta boilerplate
  whose whole body has the shape: registerClass, instantiateFromPool and the arkRegister that a
  named registerClass hands to 0x15E780. They are named `ig_<class>_<method>`
  (ruling namefill3) into `build/anames/meta-names.tsv`.
- `--comments [--dry-run] [--sample K] [UNIT ...]` puts the one-line comments (log: aread2) above the
  meta members (instantiateVtable, registerClass, arkRegister, getClassMeta, getStaticMeta,
  getMeta, instantiateFromPool, arkRegisterFields) that have no comment yet. A member gets one
  only when its body has the boilerplate shape (`BODY_CHECK`). The core classes' plain
  `getClassMeta`, the arkRegisters without a module init, and instantiateVtable with a pool keep
  no comment. `alchemy_1027D0` is skipped.
- `--report [FILE]` writes the named share of functions and the commented share of source heads,
  per unit and per class, to `build/anames/report.txt`.
- `--field-types [--dry-run] [--sample K] [UNIT ...]` (log: anames2) rewrites the field-list
  comment above each arkRegisterFields so that it gives every new field's value type in order:
  `` `_norm` (igVec3f), `_offset` (float) ``, with an object reference named by the class its
  `_metaObject` is set to (`igLongList reference`). The type comes from the factories table: a
  member `igXMetaField::instantiateFromPool` is its own class, and a C-linkage factory is the one
  meta-field class whose `_Meta` its C body reads. It replaces only a comment in exactly the
  `--comments` wording, leaves a comment with more in it alone, and skips a function when a
  factory's class is not known. It skips `alchemy_1027D0` and the PS2 layer units.
- `--element-meta` (log: anames2) writes `build/anames/element-meta.tsv`: a `getElementMeta` row
  for each function of the two list slot-0x58 virtuals (igObjectList's and
  igNonRefCountedObjectList's) whose whole body returns its element class's `_Meta`. The rows
  wait for `tools/rename.py` to accept new names with `<...>` (template instances).

## Unit pages

`docs/units/` holds one page per game unit and CodeWarrior runtime file, and an index
(`docs/units/README.md`) that groups the units by subsystem and lists a few places to start
reading. Each page gives the unit's opening comment, its range and counts, the functions other
units call and the data tables that list its functions, its types and globals with their
comments, every function in address order with the comment above it and its callers and callees,
and links to the handbook sections that name the unit or its functions. The pages are generated
from the names and comments in `src/`, `include/game/` and the split, and hold no game strings or
data bytes:

```
python configure.py --split      # if asm/ is missing or stale
python tools/unitdoc.py
```

Rerun it after a merge that changes names or comments, as with `tools/fnindex.py`, and commit
`docs/units/` with the change. It is deterministic and takes a few seconds; pages of units that
are gone are deleted. `--alchemy` adds the Alchemy units (about 3 MB more, mostly uncommented
library functions; not committed by default), and `--out DIR` writes somewhere else.

## Open work from the hand-offs

`docs/open-work.md` lists what the hand-offs (`handoff/*.md`) and the rulings that say "waits for"
or "a later lane" proposed or left open and the tree has not taken up: symbol renames, field
names, then the open targets by unit, most bytes first, and a count of what is closed. A proposal
is closed when its old name is gone from `src/`, `include/` and `config/symbol_addrs.txt` (the page
says what it became) or when the type declares the field; a target is closed when it is renamed or
matched (objdiff 100% with no `INCLUDE_ASM` line left). Proposal lines the tool cannot read are
quoted with their source. After a merge that adds hand-offs or renames, regenerate it and commit it
with the merge:

```
python tools/openwork.py         # reads build/report.json, else the newest build/*/report.json
```

It takes a few seconds. `--report FILE` names the objdiff report and `--tsv FILE` writes every
extracted entry with its state, closed ones included, for checking the extraction by hand.

## Picking functions that can be exact

Some targets show an open known compiler difference (matching-notes "Known compiler
differences") in their assembly alone, so no C can make them exact. `tools/kindscan.py` finds
those before anyone drafts:

```
python tools/kindscan.py                # asm and guarded game functions that show one: "UNIT NAME STATE 16:1 ..."
python tools/kindscan.py NAME...        # these functions, exact ones too
python tools/kindscan.py --report       # also writes build/kindscan.tsv (every function)
python tools/kindscan.py --measure      # hits per difference on exact functions and on hard-kinds rows
python tools/kindscan.py --selftest     # the list's named functions hit; no exact function hits a strict rule
python tools/pick.py [-n 25] [--all]    # smallest asm-only functions with no row and no log mention
python tools/hardkind.py --scan         # rows the rules leave `unknown` take the scan's difference
```

It covers 12, 15, 16, 19, 20, 22, 25, 33b and 34; each rule is in the script's docstring. A
strict rule fires on none of the 2128 exact functions. `pick.py` leaves out the functions a strict
rule hits (`--all` lists them, tagged `skip 16:1`). Rule 19 is advisory, because the build's
compiler leaves the same dead copy in `script_resolve_ref`: `pick.py` keeps those functions and
tags them `maybe 19:N`. Run `--selftest` after changing a rule.

## Prose check

`tools/proselint.py` reads the comments of `src/` and `include/` and the Markdown of `docs/` and
reports lines that break the writing rules for readers. zlib and libpng keep their upstream
comments and are skipped, as are the logs (`docs/matching-log.md`, `docs/hard-functions-done.md`,
`docs/renamed-symbols.md`, `docs/function-index.md`) and the generated `docs/units/`:

```
python tools/proselint.py                  # everything (all checks but bold-lead)
python tools/proselint.py src/game/game_3D3290.c docs/game-engine.md
python tools/proselint.py --list           # the checks and their measured precision
python tools/proselint.py --count          # hits per check
python tools/proselint.py --check restates-name,stale-name
```

Each hit prints as `FILE:LINE: id: text`, and the exit code is 1 when there is one. The checks
that find most in this tree:

- `restates-name`: a function comment that only repeats the function's name.
- `stale-name`: a function, data or type name that `docs/renamed-symbols.md` has replaced. A
  unit-scoped type row, a type some source still defines and a sentence that gives the old name
  on purpose ("was ...") are not reported; `docs/proposed-names.md` and the rulings keep old names
  and are not read for it.
- `bold-lead`: a list whose every item opens with a short bold label. Lists of code terms and
  lists led by bold sentences are not reported. It runs only with `--check bold-lead` or `--all`:
  most of the lists it finds are reference lists keyed by topic (build stages, compiler versions),
  where the label is a judgement call, so use it on what you wrote.

The others look for the common signs in Wikipedia's "Signs of AI writing" that apply to technical
prose: `empty-todo`, `name-the` (titles of the form "Foo, the bar"), `not-x` (a heading built on a
contrast with "not", or the shape "not just X but Y"), `canned-heading`, `tagline`, `self-ref`
(text about the page itself), `filler`, `serves-as`, `intensifier` and `triad`. Code spans and
short quotations are skipped, and the plain contrast of technical text ("advances the pointer,
not the offset") is not reported. Rewrite a hit in plain, specific words (comments only in
sources; the build stays byte-identical), or leave it when the wording is right.

## Standards lint

`tools/standards_lint.py` checks the parts of the standards in `docs/contributing.md` that a
pattern can find. Each hit prints as `REFUSE` or `COUNT`, its rule, the file and line, the text and
the fix. It reads `src/` and `include/` (zlib and libpng only for S16), the Markdown docs for S14,
`config/symbol_addrs.txt` and `build/main.map` for S12, and `config/renames.tsv` for S13:

```
python tools/standards_lint.py --selftest
python tools/standards_lint.py --diff main --no-detail   # only the lines this branch adds
python tools/standards_lint.py --files src/game/game_2B7750.c
python tools/standards_lint.py --count                   # debt counts as JSON (the README's table)
```

`--diff` is the gate: a lane's `build/LANE/gates.sh` and `tools/lane/ok.sh` run it against the
lane's base, and a merge runs `--diff <merge base> --no-detail`. With no option it reads the whole
tree, where the refused constructs that came before the standards are listed too; `--count` keeps
them as debt. An exception the rulings accept is a line of `docs/standards-exceptions.tsv` (rule,
file, symbol, the text it allows, the ruling, the reason). In docs a lane ID is allowed only as a
log anchor: after `log:`, in a bracket of lane IDs and dates, alone in a table cell, in a heading,
and anywhere in the two logs (`docs/matching-log.md`, `docs/hard-functions-done.md`).

## Merging the docs

Most lanes add or edit rows in the same long docs, and git's line merge stops whenever two
branches touch neighbouring rows. `tools/docmerge.py` merges one Markdown doc from its base and
two sides by row instead of by line. A table row or bullet is known by its first backticked word,
so a row that moved, was renamed or was edited on one side is still the same row. When both sides
edited a row, the edits merge word by word, and only a row whose edits overlap becomes a conflict.
A row one side removed and the other left alone goes. A row one side changed and the other
removed is a conflict. Headings and prose lines merge as git merges them.

`.gitattributes` names the six shared docs with `merge=docrows`. Git uses the driver only in a
checkout where it is set up, once, in that repository's own config:

```
git config merge.docrows.driver "python tools/docmerge.py %O %A %B"
```

Without that line git merges those docs as text, as before. After a merge, check each doc against
its parents (each path may also be `REV:PATH`):

```
python tools/docmerge.py --check BASE OURS THEIRS MERGED
python tools/docmerge.py --check $(git merge-base HEAD^1 HEAD^2):docs/hard-functions.md HEAD^1:docs/hard-functions.md HEAD^2:docs/hard-functions.md docs/hard-functions.md
python tools/docmerge.py --selftest
```

The check lists rows a side changed or added that the merge lost, rows that are there twice,
base lines a side removed or rewrote that are still in the merge, and lines in no parent that no
clean merge of the parents makes. `python tools/docmerge.py BASE OURS THEIRS -o OUT` runs the
merge by hand.

## Struct views of one object

Each game unit was matched on its own and declared its own partial "view" of the structs it
touched, so one object can have a dozen names (`g_board` is `BoardView`, `Board`,
`UnkStageTable`, `UnkBoard373` and more). `python tools/viewclust.py` parses every
struct/union/class in `src/game/` and `include/game/` (fields, offsets from the `/* 0x.. */`
comments or computed from the types, size) and joins the views that describe one object. It
writes `build/viewclust/clusters.md`, which is gitignored: per cluster the views, the globals it
is reached through, the header that already holds one view, a proposed name (the best existing
name that is not `Unk*` or `*View`), the evidence for each join, the offsets where views give
one field different names, and the union of the fields by offset with layout conflicts marked
`!`. `--type UNIT:NAME` prints one parsed view.

The evidence, from the most to the least reliable:
- one global declared with different types in two units (`extern Board *g_board`), or a cast
  of its address (`(T *)&D_x`). Types declared for two or more globals and at most 8 bytes are
  value types (`Flags8`) and are left out; `static` globals stay in their unit;
- a note in the comment above a definition, `game_XXXXXX's Name` or `view of Name`, unless it
  names a part (`from 0x0C`, `points to`);
- pointer fields at one offset of two views already joined (`cells` at 0x30 joins every
  `BoardCell`), and embedded structs of the same size;
- a function's parameter or return value declared with a different type in two units, or a
  call that passes a global as it is. These join only when the layouts agree (no field
  overlapping a field of another offset or width, an array of scalars only at its element
  width) and not through a shared base: a parameter declared with three or more types, a
  type tied to more than two others of which two are larger (game_2AFC10's `XformFloats`, the
  pose helpers' `Pose`), mangled engine functions and classes derived from an engine class
  are listed as hints at the end instead. Two types that three or more functions tie together
  join anyway (`StageEntry` and game_337FF0's `UnkActor2`); with fewer, a view under a quarter
  of the other's extent is taken for a prefix and left out (game_33D360's 0xC-byte `Image2DBankBase`
  against the image bank).

Same names in two units join nothing; they are listed apart as a weak hint. Links refused for
a layout conflict are listed too: most are a helper taking a sub-object or a view whose padding
is wrong.

## Field references from clang

`tools/fieldref.py` finds a field's uses through clang's front end, so the object's type is the
compiler's own: typedefs and view typedefs, pointers, arrays, nested and template types, member
functions' implicit `this`. clang 18 (`$CLANG`, else `clang++` on PATH) is only a reading tool;
the build never runs it. `tools/clangast.py` parses each unit (`-fsyntax-only -Xclang
-ast-dump=json`, `-DNON_MATCHING`, `tools/clang_shim.h` by `-include`; the settings are in
`docs/toolchain.md`, "Parsing CodeWarrior code with clang") and caches what the tools need in
`build/clangast/`, keyed by the source, the shim and every header. A first run over all units
takes about 30 s; `python tools/clangast.py` prints each unit's remaining clang errors.

    python tools/fieldref.py CamNode.distance            # declaration and uses, with the function
    python tools/fieldref.py --rename Type.old new        # span edits, declaration included; --apply writes
    python tools/fieldref.py --path CamNode.pose=cur.pose CamNode.saved=saved.pose --out FILE
    python tools/fieldref.py --compare                    # rename.py's field_edits() on renames.tsv's field rows
    python tools/fieldref.py --layout [UNIT ...]          # offset and size comments against clang

- `Type@unit.field` (or `Type.field@unit`) is that unit's own view only. `Outer::Inner` names a
  nested record and `Outer::member` an anonymous struct declared with a member name; an
  anonymous struct or union without one belongs to its parent.
- `--path` rewrites `x->pose` to `x->cur.pose` only where clang types `x` as the record, for a
  fold that nests fields into a member struct. It leaves the declarations to the fold.
- Only the code the compiler sees counts: an `#if 0` block or a comment is not renamed (`rename.py`
  renames by text there). Every edit is checked against the text at its span; a field name made
  by token pasting is refused.
- `--compare` (clangref1): 41 of the 43 field rows give the same spans; for the other two
  `rename.py` refuses on accesses it cannot type (`Card_row(...)->cost` is CardForm's,
  `key.value` MsgGroupInfo's), which clang resolves. Since a later change (log: rentool1) rename.py asks clang about
  those accesses itself: 48 of 48 rows agree (32 with the same spans, 16 whose struct a fold
  removed), `ActorBase.cost` 27 spans and `ScriptState.value` 1.
- `--layout` checks a `/* 0xNN */` comment against the field it starts and a record's
  `(0xNN bytes ...)` comment against its size. Bit-fields are left out (clang gives the byte of
  the first bit), and polymorphic classes are listed last: clang puts the vtable pointer first.

## Declarations that disagree

Most game units declare the functions and globals they use in their own `extern "C"` blocks,
and C linkage keeps the types out of the symbol name, so a unit can declare a function `void`
where it returns `s32`, or a global `u8` where it is `s8[]`, and the build still links.
`tools/protocheck.py` collects every C-linkage declaration (prototypes, `extern` declarations at
file and block scope, definitions) in the game and CW units and the headers they include,
through clang's AST with `tools/clangast.py`'s command line (cache in `build/protocheck/`; a
first run takes 0.5 to 2.5 minutes, later ones a few seconds), resolves each unit's typedefs and
reports:

    python tools/protocheck.py --out build/protocheck.txt       # every unit
    python tools/protocheck.py --sym cam_pose_copy g_pads        # only these symbols

- `MISMATCHES`: a symbol whose declarations differ, each spelling with its locations, ranked
  `[0]` object size, float against int, or array against scalar; `[1]` `void` against a value
  return, or a float against an int parameter; `[2]` parameter count; `[3]` scalar width or
  sign; `[4]` other return types; `[5]` pointer targets and object types; `[6]` spellings of
  one type (`long` and `int`). `=def` marks the declarations that agree with a C definition (a
  guarded draft's too, so read it). For a function with no C definition, `ret: used N/M`
  counts the `jal`s in `asm/` after which the caller reads `$v0` or `$f0` before writing it (a
  `jr $ra` that passes it on counts): 0 of many is a `void` function, most of many returns a
  value.
- `REPEATS`: symbols declared in three or more units and in no header, with the header that
  already declares the most symbols of the defining unit (or defines a type in the signature).
  These are the candidates for shared headers.
- `extern "C" T x;` without braces is a declaration, not a definition (C++ rule); clang marks
  no storage class on it, so the tool reads the linkage block's braces.

A wrong return type is byte-identical to fix when every caller in that unit ignores the value.
A parameter whose type changes width or sign can change the caller's code, so it needs a build.
The EE ABI passes float arguments in `$f12`.. whatever their position among the integer ones, so
a prototype with the float in the wrong place links and runs (game_2BB7A0's `cam_set_distance`);
fixing it reorders the arguments at every call.

Three options change or check the tree (each parses every unit, then exits):

    python tools/protocheck.py --fix-returns [--dry-run] [--skip UNIT ...]
    python tools/protocheck.py --hoist NAME ... [--header include/game/x.h] [--add-include]
                               [--no-include UNIT ...] [--skip UNIT ...] [--dry-run]
    python tools/protocheck.py --widths [--out FILE]

- `--fix-returns` gives a unit's one-line prototype its C definition's return type where every
  use of the name in that unit (comments and strings aside) is a call statement whose value is
  dropped (ruling protocheck1). It keeps the line's other text and line ending, and leaves a
  prototype alone when the definition is an `s32 ()` placeholder, when the definition's return
  type names a type the unit doesn't know, or when a use reads the value or takes the address
  (`keep` lines say which).
- `--hoist` writes the definition's signature (its own text, one line) into the suggested header
  (the REPEATS column) or `--header`, at the end of its last `extern "C"` block, and deletes the
  file-scope copies that agree with it in units that already include the header, directly or
  through another header. With `--add-include` it adds `#include` after a unit's last include
  where it is missing (`--no-include` units are left as they are; a header can bring types that
  clash with a unit's own, so build it). A copy that disagrees stays and is listed; if a unit that
  includes the header has one, the name is not moved (C++ refuses two `extern "C"` declarations
  with different types). `--add-include` also leaves out a unit that declares any name of the
  header, or of the names being hoisted, differently (`no include in UNIT` lines), and keeps that
  unit's copies. A name that `--header` already declares is not added again: its agreeing copies
  are deleted and the header included, so a header written by hand (include/game/flags.h) can be
  filled from the units this way. A unit that got a name through a header that no longer
  declares it (a moved declaration) is not found: build, and include the new header there.
- `--widths` lists globals with no C definition where a declared scalar or array type agrees with
  none of the asm's `%lo`/`%gp_rel` loads and stores of the symbol (width; sign for `lb`/`lh`
  against `lbu`/`lhu`; `lwc1`/`swc1` for `float`; offset 0 for a scalar, a multiple of the element
  for an array). Accesses through a register the address was put in first are not seen.

## Troubleshooting

- `orig/SLUS_209.40 is missing`: run `tools/extract.py` on your disc image.
- `tools are missing`: run `tools/download_tools.py`.
- A `FAIL:` line from the check names the first differing offset and its address. Compare the
  two files with `build/tools-shared/binutils/mips-ps2-decompals-objdump` or objdiff.
- splat's log is `build/split.log`.
